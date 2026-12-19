#include "../src/OwnedEffectDscRuntime.cpp"
#include <array>
#include <cstdlib>
#include <iostream>
using namespace owned_effect_dsc;
static void check(bool v){if(!v)std::abort();}
static bool __fastcall prepared(std::uintptr_t c,std::uintptr_t o){
    std::memcpy(reinterpret_cast<void*>(c+0x2BF78),&o,8);
    *reinterpret_cast<unsigned char*>(c+8)=1;return true;
}
static void __fastcall reset_stub(std::uintptr_t){}
static void __fastcall finish_stub(std::uintptr_t,unsigned char,unsigned char){}
int main(){
    auto root=std::filesystem::temp_directory_path()/"SubCameraOwnedRuntimeTest";
    std::filesystem::create_directories(root/"rom"/"script_effect");
    const auto path=root/"rom"/"script_effect"/"pv_970_effect.dsc";
    auto save=[&](int value){std::vector<int> w{0x15122517,1,10,170,value,1,20,170,0,0};std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(w.data()),w.size()*4);};
    save(1);mod_root=root;excluded_pvs={971};installed=true;original_prepare=prepared;original_reset=reset_stub;original_finish=finish_stub;
    std::vector<unsigned char> cb(0x2BF80),ob(0x2D360);
    auto c=reinterpret_cast<std::uintptr_t>(cb.data()),o=reinterpret_cast<std::uintptr_t>(ob.data());
    *reinterpret_cast<int*>(o+0x10)=970;
    auto time=[&](long long t){std::memcpy(reinterpret_cast<void*>(o+0x2D348),&t,8);};
    check(prepare(c,o));time(0);check(!enabled(970));time(100000);check(enabled(970));
    time(200000);check(!enabled(970));time(150000);check(enabled(970)); // seek reconstruct
    reset(o);check(!enabled(970));check(prepare(c,o));check(enabled(970));
    finish(o,0,1);check(!enabled(970));save(0);check(prepare(c,o));check(!enabled(970)); // reload restart
    save(1);
    for(int pv:{949,953}) {
        std::filesystem::copy_file(path,root/"rom"/"script_effect"/("pv_"+std::to_string(pv)+"_effect.dsc"),std::filesystem::copy_options::overwrite_existing);
        *reinterpret_cast<int*>(o+0x10)=pv;time(100000);check(prepare(c,o));check(enabled(pv));
        time(200000);check(!enabled(pv));time(150000);check(enabled(pv));
        finish(o,0,0);check(!enabled(pv));
    }
    *reinterpret_cast<int*>(o+0x10)=971;check(prepare(c,o));check(!enabled(970)&&!enabled(971));
    *reinterpret_cast<int*>(o+0x10)=970;std::filesystem::remove(path);check(prepare(c,o));check(!enabled(970));
    std::cout<<"Owned DSC lifecycle/load/restart/seek/reset/finish/missing/PV isolation PASS\n";
}
