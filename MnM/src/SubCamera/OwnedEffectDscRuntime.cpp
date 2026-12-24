#include "OwnedEffectDscRuntime.hpp"
#include "OwnedEffectDsc.hpp"
#include <detours.h>
#include <filesystem>
#include <fstream>
#include <memory>
#include <mutex>
#include <string>

namespace owned_effect_dsc {
namespace {
using Prepare = bool(__fastcall*)(std::uintptr_t,std::uintptr_t);
using Reset = void(__fastcall*)(std::uintptr_t);
using Finish = void(__fastcall*)(std::uintptr_t,std::uint8_t,std::uint8_t);
Prepare original_prepare{};
Reset original_reset{};
Finish original_finish{};
std::filesystem::path mod_root;
std::vector<int> excluded_pvs;
struct Session { std::shared_ptr<const Plan> plan; std::uintptr_t controller{},owner{}; };
std::mutex mutex;
Session session;
bool installed{};
LifetimeObserver lifetime{};

std::filesystem::path root(HMODULE module) {
    wchar_t path[32768]{};
    auto length=GetModuleFileNameW(module,path,static_cast<DWORD>(std::size(path)));
    if(!length || length>=std::size(path))return {};
    auto dir=std::filesystem::path(path).parent_path();
    for(int i=0;i<4 && !dir.empty();++i,dir=dir.parent_path())
        if(std::filesystem::is_regular_file(dir/L"mod.toml")
            || std::filesystem::is_regular_file(dir/L"rom"/L"sub_camera_db.txt"))return dir;
    return {};
}

template<class T> bool read(std::uintptr_t address,T& value) {
    SIZE_T size{};
    return address && ReadProcessMemory(GetCurrentProcess(),reinterpret_cast<const void*>(address),&value,sizeof(value),&size) && size==sizeof(value);
}
void clear_owner(std::uintptr_t owner) {
    std::lock_guard<std::mutex> lock(mutex);
    if(session.owner==owner) session={};
}
bool __fastcall prepare(std::uintptr_t controller,std::uintptr_t owner) {
    {std::lock_guard<std::mutex> lock(mutex);session={};}
    const bool result=original_prepare(controller,owner);
    if(result && owner && lifetime) lifetime(owner,true);
    std::int32_t pv=-1;
    if(!result || !read(owner+0x10,pv) || pv<=0
        || std::find(excluded_pvs.begin(),excluded_pvs.end(),pv)!=excluded_pvs.end())return result;
    try {
        const auto path=path_for(mod_root,pv);
        const auto size=std::filesystem::file_size(path);
        if(size<8 || size>16*1024*1024 || size%4)return result;
        std::vector<std::int32_t> words(size/4);std::ifstream file(path,std::ios::binary);
        if(!file.read(reinterpret_cast<char*>(words.data()),size))return result;
        auto plan=std::make_shared<Plan>(parse(pv,words));
        std::lock_guard<std::mutex> lock(mutex);session={std::move(plan),controller,owner};
    }catch(...) {} // Fail closed; never touch the native script buffer.
    return result;
}
void __fastcall reset(std::uintptr_t owner) {
    if(owner && lifetime) lifetime(owner,false);
    clear_owner(owner);original_reset(owner);
}
void __fastcall finish(std::uintptr_t owner,std::uint8_t fail,std::uint8_t retry) {
    if(owner && lifetime) lifetime(owner,false);
    clear_owner(owner);original_finish(owner,fail,retry);
}
}
bool install(std::uint8_t* executable,HMODULE module,const std::vector<int>& pvs,
    LifetimeObserver observer) {
    lifetime=observer;
    if(installed)return true;
    if(!executable)return false;
    mod_root=root(module);if(mod_root.empty())return false;
    excluded_pvs=pvs;
    // PE version is validated by the renderer before this function is called.
    // Verify the new prepare boundary's original complete prologue. Existing
    // reset/finish hooks may be Detours-chained by other mods, so leave their
    // redirection handling to Detours (finish itself is a native E9 thunk).
    constexpr unsigned char signature[]{0x40,0x53,0x48,0x83,0xEC,0x20,0x48,0x89,0x91,0x78,0xBF,0x02,0x00};
    if(std::memcmp(executable+0x002548C0,signature,sizeof(signature)))return false;
    original_prepare=reinterpret_cast<Prepare>(executable+0x002548C0);
    original_reset=reinterpret_cast<Reset>(executable+0x00240B30);
    original_finish=reinterpret_cast<Finish>(executable+0x00244230);
    LONG result=DetourTransactionBegin();
    if(result!=NO_ERROR)return false;
    result=DetourUpdateThread(GetCurrentThread());
    if(result==NO_ERROR)result=DetourAttach(reinterpret_cast<PVOID*>(&original_prepare),prepare);
    if(result==NO_ERROR)result=DetourAttach(reinterpret_cast<PVOID*>(&original_reset),reset);
    if(result==NO_ERROR)result=DetourAttach(reinterpret_cast<PVOID*>(&original_finish),finish);
    if(result!=NO_ERROR){DetourTransactionAbort();return false;}
    installed=DetourTransactionCommit()==NO_ERROR;
    return installed;
}
bool enabled(int pv) {
    Session current;
    {std::lock_guard<std::mutex> lock(mutex);current=session;}
    if(!installed || !current.plan || current.plan->pv!=pv)return false;
    std::uintptr_t owner{};
    std::int32_t owner_pv=-1;
    std::uint8_t playing{};
    // Safe snapshot rather than dereferencing a controller after unload. Reset
    // and finish hooks invalidate the session before native lifetime changes.
    if(!read(current.controller+0x2BF78,owner) || owner!=current.owner
        || !read(owner+0x10,owner_pv) || owner_pv!=pv
        || !read(current.controller+8,playing) || !playing)return false;
    std::int64_t time{};
    if(!read(owner+0x2D348,time))return false;
    return enabled_at(*current.plan,time);
}
}
