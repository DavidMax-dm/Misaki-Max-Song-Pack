#include "../EyeHighlight/EyeHighlight.hpp"
#include "EyeTextureSwap.hpp"
#include <windows.h>
#include <detours.h>
#include <dxgi.h>
#include "config.hpp"
#include "pattern.hpp"
#include "eye_timeline.hpp"
#include "texture_io.hpp"
#include <atomic>
#include <unordered_map>
#include <set>
#include <fstream>
#include <array>
#include <cstring>

namespace eye_texture_swap {
namespace {
uintptr_t base;


eye::Rules rules;
struct Asset {uint32_t id=0;bool attempted=false;void** nativeArray=nullptr;};
std::map<std::filesystem::path,Asset> assets;
std::atomic<int> activePv{-1};
std::atomic<ULONGLONG> lastCtrl{0};
thread_local int performer=-1;
using Disp=void(__fastcall*)(void*,int32_t);
using Submit=void(__fastcall*)(uint32_t,const void*,const void*,float,const void*,const void*,const void*);
Disp originalDisp;Submit originalSubmit;
std::map<int,eye::Timeline> timelines;
bool swapEnabled=true;
template<class T> T native(uintptr_t rva){return reinterpret_cast<T>(base+rva);}
bool read(uintptr_t p,void* out,size_t size){SIZE_T done=0;return p && ReadProcessMemory(GetCurrentProcess(),reinterpret_cast<void*>(p),out,size,&done) && done==size;}
template<class T> bool read(uintptr_t p,T& out){return read(p,&out,sizeof out);}
void log(const std::string&){}
std::string path_utf8(const std::filesystem::path& path){auto u=path.u8string();return {reinterpret_cast<const char*>(u.data()),u.size()};}
void __fastcall disp(void* equip,int32_t slot){struct Scope {int previous;Scope(int slot):previous(performer){performer=slot;}~Scope(){performer=previous;}} scope(slot);originalDisp(equip,slot);}
struct NameEntry {uint32_t id,padding;uintptr_t begin,end;};
static_assert(sizeof(NameEntry)==24);
std::unordered_map<uint32_t,int> names;
uintptr_t nameBegin=0,nameEnd=0;
int cachedPv=-1;
struct ObjectCache {uintptr_t header;std::vector<eye::Pair> sources;ULONGLONG checked=0;};
std::unordered_map<uint32_t,ObjectCache> objects;
std::set<std::pair<int,uint32_t>> reported;
void refresh_names(int pv){
    std::array<uintptr_t,3> range{};if(!read(base+0xCC01170,range))return;
    if(pv==cachedPv && range[0]==nameBegin && range[1]==nameEnd)return;
    names.clear();objects.clear();cachedPv=pv;nameBegin=range[0];nameEnd=range[1];
    if(range[1]<range[0] || (range[1]-range[0])%24 || (range[1]-range[0])/24>1000000)return;
    std::vector<NameEntry> entries((range[1]-range[0])/24);
    if(!entries.empty() && !read(range[0],entries.data(),entries.size()*24))return;
    for(auto entry:entries){if(entry.end<entry.begin || entry.end-entry.begin>4096)continue;std::string name(entry.end-entry.begin,'\0');if(!name.empty() && read(entry.begin,name.data(),name.size())){int side=eye::side(name);if(side>=0)names.emplace(entry.id,side);}}
    log("PV "+std::to_string(pv)+": eye texture names="+std::to_string(names.size()));
}
const std::vector<eye::Pair>& source_textures(uint32_t obj){
    // Use the exact object_info_cache lookup used by native DispManager submission.
    // get_object_header has additional readiness gates and may yield no object.
    struct NativeCache {uintptr_t set;int32_t index,padding;} lookup{};
    static_assert(sizeof(NativeCache)==16);
    uintptr_t header=0;
    if(native<bool(__fastcall*)(NativeCache*,uint32_t)>(0x469D60)(&lookup,obj))header=reinterpret_cast<uintptr_t>(native<void*(__fastcall*)(NativeCache*)>(0x469CA0)(&lookup));
    auto now=GetTickCount64();auto it=objects.find(obj);
    if(it!=objects.end() && it->second.header==header && (!it->second.sources.empty() || now-it->second.checked<1000))return it->second.sources;
    bool first=it==objects.end();ObjectCache cache{header,{},now};int count=0;uintptr_t materials=0;std::string candidates;
    // MMPlusModsShared/object.hpp: obj +28 count, +30 array; material stride 4B0.
    if(read(header+0x28,count) && read(header+0x30,materials) && count>0 && count<=4096){
        std::vector<unsigned char> data(size_t(count)*0x4B0);
        if(read(materials,data.data(),data.size()))for(int m=0;m<count;++m)for(int t=0;t<8;++t){uint32_t id=0,shader=0;size_t at=size_t(m)*0x4B0+0x14+size_t(t)*0x78;std::memcpy(&id,data.data()+at+4,4);std::memcpy(&shader,data.data()+at+8,4);uint32_t packedId=id;id=eye::material_texture_id(id);auto name=names.find(id);if(first && id!=0xFFFFFFFF && candidates.size()<1800){char materialName[65]{};std::memcpy(materialName,data.data()+size_t(m)*0x4B0+0x430,64);candidates+=" ["+std::string(materialName)+" packed="+std::to_string(packedId)+" id="+std::to_string(id)+" type="+std::to_string(shader&15)+" eye="+std::to_string(name==names.end()?-1:name->second)+"]";}if((shader&15)==1 && name!=names.end() && std::none_of(cache.sources.begin(),cache.sources.end(),[&](eye::Pair p){return p.source==id;}))cache.sources.push_back({id,uint32_t(name->second)});}
    }
    if(first)log("Object scan: slot="+std::to_string(performer)+" obj="+std::to_string(obj)+" header="+std::to_string(header)+" materials="+std::to_string(count)+" eyes="+std::to_string(cache.sources.size())+candidates);
    return objects.insert_or_assign(obj,std::move(cache)).first->second.sources;
}
void __fastcall submit(uint32_t obj,const void* patterns,const void* texdata,float alpha,const void* mats,const void* bones,const void* matrix){

    auto rule=rules.find({activePv.load(),performer});
    if(rule==rules.end() || performer<0 || !swapEnabled || GetTickCount64()-lastCtrl.load()>500){originalSubmit(obj,patterns,texdata,alpha,mats,bones,matrix);return;}
    try {
        int pv=activePv.load();refresh_names(pv);
        uint32_t destinations[2]={0,0};auto left=assets.find(rule->second.left),right=assets.find(rule->second.right);
        if(left!=assets.end())destinations[0]=left->second.id;if(right!=assets.end())destinations[1]=right->second.id;
        std::vector<eye::Pair> pairs;eye::PatternVector old{};
        if(patterns){if(!read(reinterpret_cast<uintptr_t>(patterns),old))throw std::runtime_error("Unreadable native patterns");auto b=reinterpret_cast<uintptr_t>(old.begin),e=reinterpret_cast<uintptr_t>(old.end);if(e<b || (e-b)%8 || (e-b)/8>24)throw std::runtime_error("Native pattern limit");pairs.resize((e-b)/8);if(!pairs.empty() && !read(b,pairs.data(),pairs.size()*8))throw std::runtime_error("Unreadable pattern entries");}
        bool changed=false;for(auto source:source_textures(obj)){auto dest=destinations[source.destination];if(dest && eye::merge(pairs,{source.source,dest}))changed=true;}
        if(changed){eye::PatternVector local{pairs.data(),pairs.data()+pairs.size(),pairs.data()+pairs.size()};if(reported.emplace(pv,obj).second)log("Replacement submitted: PV="+std::to_string(pv)+" slot="+std::to_string(performer)+" obj="+std::to_string(obj));originalSubmit(obj,&local,texdata,alpha,mats,bones,matrix);return;}
    }catch(const std::exception& e){static bool once=false;if(!once){log(e.what());once=true;}}
    originalSubmit(obj,patterns,texdata,alpha,mats,bones,matrix);
}
bool supported(){auto dos=reinterpret_cast<IMAGE_DOS_HEADER*>(base);if(dos->e_magic!=IMAGE_DOS_SIGNATURE)return false;auto nt=reinterpret_cast<IMAGE_NT_HEADERS64*>(base+dos->e_lfanew);return nt->Signature==IMAGE_NT_SIGNATURE && nt->FileHeader.TimeDateStamp==0x635B31AB && nt->OptionalHeader.SizeOfImage==0x23E73000;}
void upload(const std::filesystem::path& path,Asset& asset){
    asset.attempted=true;
    try{auto image=ft::import_image(path);ft::Bytes set(16);ft::put<uint32_t>(set,0,0x03505854);ft::put<uint32_t>(set,4,1);ft::put<uint32_t>(set,8,0x01010101);ft::put<uint32_t>(set,12,16);set.insert(set.end(),image.txp.begin(),image.txp.end());
        static uint32_t next=0xE0100000;auto get=native<void*(__fastcall*)(uint32_t)>(0x5F0CB0);uint32_t id=next++;while(get(id)){if(next>=0xE0200000)throw std::runtime_error("Texture ID pool exhausted");id=next++;}
        native<void(__fastcall*)(const void*,size_t,void***,uint32_t*)>(0x5F0B60)(set.data(),set.size(),&asset.nativeArray,&id);
        uint32_t actual=0;if(!asset.nativeArray || !asset.nativeArray[0] || !read(reinterpret_cast<uintptr_t>(asset.nativeArray[0])+4,actual) || actual!=id)throw std::runtime_error("Native texture upload failed");asset.id=id;log("Texture ready: "+path_utf8(path));
    }catch(const std::exception& e){log("Texture failed: "+path_utf8(path)+": "+e.what());}
}
bool initialized=false,hooksInstalled=false;
bool entry(uintptr_t rva,std::initializer_list<unsigned char> bytes){
    std::array<unsigned char,16> actual{};if(!read(base+rva,actual.data(),actual.size()))return false;
    // Detours / MinHook may already have redirected a verified native entry.
    if(actual[0]==0xE9 || (actual[0]==0xFF && actual[1]==0x25))return true;
    return std::equal(bytes.begin(),bytes.end(),actual.begin());
}
}
void initialize(){
    if(initialized)return;base=reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    if(!supported()){log("Unsupported executable; no hooks installed.");return;}
    try{wchar_t exe[32768];GetModuleFileNameW(nullptr,exe,32768);auto roots=eye::data_roots(std::filesystem::path(exe).parent_path());rules=eye::read_rules(roots);
        for(auto& rule:rules){int pv=rule.first.first;if(timelines.count(pv))continue;
            for(auto& root:roots){auto file=root/"rom"/"script_pv"/("pv_"+std::to_string(pv)+"_eyeswap.dsc");
                if(!std::filesystem::exists(file))continue;
                try{timelines.emplace(pv,eye::Timeline::load(file));log("Eye timeline PV "+std::to_string(pv)+": "+path_utf8(file));}
                catch(const std::exception& e){log("Eye timeline rejected: "+path_utf8(file)+": "+e.what());}
                break;
            }
        }
        for(auto& item:rules){if(!item.second.left.empty())assets.emplace(item.second.left,Asset{});if(!item.second.right.empty())assets.emplace(item.second.right,Asset{});}log("EyeTextureSwap 0.3.0 rules="+std::to_string(rules.size()));initialized=true;}catch(const std::exception& e){log(e.what());}
}
void post_initialize(){
    if(!initialized || hooksInstalled)return;
    // A legacy standalone DLL owns these hooks when still configured.
    if(GetModuleHandleW(L"EyeTextureSwap.dll")){
        OutputDebugStringW(L"[Misaki&MaxSongPack] Integrated EyeTextureSwap skipped: standalone DLL is loaded. Remove it from config.toml to use the integrated module.\n");
        return;
    }
    if(!entry(0x4E0D40,{0x48,0x89,0x5C,0x24,0x18,0x55,0x56,0x57}) || !entry(0x58F810,{0x48,0x8B,0xC4,0x48,0x89,0x70,0x18})){initialized=false;log("Native entry signature mismatch; no hooks installed.");return;}
    originalDisp=native<Disp>(0x4E0D40);originalSubmit=native<Submit>(0x58F810);
    LONG error=DetourTransactionBegin();if(error==NO_ERROR)error=DetourUpdateThread(GetCurrentThread());
    if(error==NO_ERROR)error=DetourAttach(reinterpret_cast<PVOID*>(&originalDisp),disp);
    if(error==NO_ERROR)error=DetourAttach(reinterpret_cast<PVOID*>(&originalSubmit),submit);
    if(error!=NO_ERROR){DetourTransactionAbort();initialized=false;log("Hook transaction failed: "+std::to_string(error));return;}error=DetourTransactionCommit();hooksInstalled=error==NO_ERROR;if(error!=NO_ERROR)initialized=false;log("Hook transaction result="+std::to_string(error));
}
void on_frame(){
    if(!hooksInstalled)return;auto pv=activePv.load();if(GetTickCount64()-lastCtrl.load()>500)return;
    for(auto& rule:rules)if(rule.first.first==pv)for(auto path:{rule.second.left,rule.second.right}){auto asset=assets.find(path);if(asset!=assets.end() && !asset->second.attempted)upload(path,asset->second);}
}

void on_pv_state(int pv, std::int64_t song_time_ns, bool playing) {
    if (!initialized) return;
    activePv = playing ? pv : -1;
    lastCtrl = GetTickCount64();
    auto timeline = timelines.find(activePv.load());
    swapEnabled = timeline == timelines.end() ? true
        : timeline->second.enabled_at(song_time_ns / 10000, song_time_ns >= 0);
}
} // namespace eye_texture_swap
