#include "../src/HrcUvAnimation/HrcUvAnimation.cpp"
#include "../src/EyeTextureSwap/EyeTextureSwap.cpp"
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using hrcuv::TextureState;
TextureState* state;
int calls=0, evaluations=0, destroyed=0;
unsigned expectedCount=0;
bool throwInNative=false;
int markerPatterns,markerMaterial,markerMatrices,markerExtra,markerReserved;
void require(bool v,const char* message){if(!v)throw std::runtime_error(message);}
void* __fastcall ctor(void* p){return p;}
void __fastcall destroy(void*,void*){++destroyed;}
void __fastcall evaluate(void* p,float frame){
    ++evaluations;std::uint32_t id=77;float matrix[16]{};matrix[0]=frame;
    std::memcpy(static_cast<char*>(p)+0x28,&id,4);
    std::memcpy(static_cast<char*>(p)+0x300,matrix,sizeof(matrix));
}
void* __fastcall lookup(std::uint32_t id){return id==77?&markerMaterial:nullptr;}
void __fastcall set(std::uint32_t n,const hrcuv::Packet* packets){state->count=n;std::copy_n(packets,n,state->packets);}
void __fastcall native_submit(std::uint32_t uid,void* patterns,void* material,float alpha,void* matrices,void* extra,void* reserved){
    ++calls;
    require(patterns==&markerPatterns && material==&markerMaterial && matrices==&markerMatrices
        && extra==&markerExtra && reserved==&markerReserved && alpha==.75f,"seven-argument ABI forwarding");
    require(state->count==expectedCount,"UV state visible during native submit");
    if(expectedCount==24)require(state->packets[0].texid==77 && state->packets[0].matrix[0]==12.f,"native curve packet");
    if(throwInNative)throw std::runtime_error("expected native exception");
}
void __fastcall eye_next(std::uint32_t uid,const void* patterns,const void* material,float alpha,const void* matrices,const void* extra,const void* reserved){
    hrcuv::hooked_submit(uid,const_cast<void*>(patterns),const_cast<void*>(material),alpha,
        const_cast<void*>(matrices),const_cast<void*>(extra),const_cast<void*>(reserved));
}
void call_chain(std::uint32_t uid=123){
    eye_texture_swap::submit(uid,&markerPatterns,&markerMaterial,.75f,&markerMatrices,&markerExtra,&markerReserved);
}
void __fastcall display(void*,void*){call_chain();}
std::uint64_t __fastcall count(void*,hrcuv::Slice*,const std::uint32_t*){return 2;}
void __fastcall load_uv(void*,void*,hrcuv::Slice*){}
void __fastcall load_scene(void*,void*){}
void __fastcall reset_scene(void* scene){require(!hrcuv::scenes.count(scene),"registry removed before native reset");}
}
int main(){try{
    alignas(16) std::array<std::byte,0xc00> scene{};
    alignas(16) std::array<std::byte,hrcuv::hrc_size> hrc{};
    alignas(16) std::array<std::byte,0x4c8+sizeof(TextureState)> manager{};
    void* managerPointer=manager.data();
    hrcuv::base=reinterpret_cast<std::uintptr_t>(&managerPointer)-0x1148650;
    state=reinterpret_cast<TextureState*>(manager.data()+0x4c8);
    state->count=7;state->packets[23].texid=987;const auto before=*state;
    std::uint32_t uid=123;void* matrices=&markerMatrices;float frame=12.f;
    std::memcpy(hrc.data()+0xd0,&uid,sizeof(uid));std::memcpy(hrc.data()+0x70,&matrices,sizeof(matrices));
    std::memcpy(scene.data()+0xb8,&frame,sizeof(frame));
    hrcuv::uv_ctor=ctor;hrcuv::uv_destroy=destroy;hrcuv::uv_get=evaluate;
    hrcuv::texture_lookup=lookup;hrcuv::set_transforms=set;hrcuv::skin_submit=native_submit;
    hrcuv::hrc_disp=display;eye_texture_swap::originalSubmit=eye_next;
    auto group=std::make_shared<hrcuv::Group>();
    for(int i=0;i<26;++i)group->transforms.push_back(std::make_unique<hrcuv::NativeUv>());
    hrcuv::scenes[scene.data()][hrc.data()]=group;
    expectedCount=24;
    hrcuv::hooked_disp(hrc.data(),scene.data());
    require(calls==1 && evaluations==26,"Eye wrapper forwards HRC context and caps packets at 24");
    require(!std::memcmp(state,&before,sizeof(before)),"all UV slots restored after draw");
    require(!hrcuv::context.group,"display context restored");
    expectedCount=7;call_chain();require(calls==2 && evaluations==26,"unrelated draw bypasses UV");
    {
        hrcuv::ContextScope<hrcuv::Context> active(hrcuv::context,{scene.data(),hrc.data(),group});
        call_chain(124);require(evaluations==26,"wrong object bypasses curves");
        frame=std::numeric_limits<float>::quiet_NaN();std::memcpy(scene.data()+0xb8,&frame,4);
        call_chain();require(evaluations==26,"invalid frame bypasses curves");
    }
    frame=12.f;std::memcpy(scene.data()+0xb8,&frame,4);
    expectedCount=24;throwInNative=true;
    try{hrcuv::hooked_disp(hrc.data(),scene.data());require(false,"expected exception");}
    catch(const std::runtime_error& e){require(std::string(e.what())=="expected native exception","unexpected test error");}
    throwInNative=false;
    require(!std::memcmp(state,&before,sizeof(before)) && !hrcuv::context.group,"exception restores UV and HRC context");
    auto begin=reinterpret_cast<std::uintptr_t>(hrc.data()),end=begin+hrcuv::hrc_size;
    std::memcpy(scene.data()+0xb98,&begin,sizeof(begin));std::memcpy(scene.data()+0xba0,&end,sizeof(end));
    std::array<std::byte,0x30> file{};
    hrcuv::scene_load=load_scene;hrcuv::scene_reset=reset_scene;
    hrcuv::read_count=count;hrcuv::uv_load=load_uv;
    hrcuv::hooked_load(scene.data(),file.data());
    require(hrcuv::scenes.at(scene.data()).at(hrc.data())->transforms.size()==2,"scene reload replaces tracks");
    hrcuv::hooked_reset(scene.data());require(hrcuv::scenes.empty(),"scene reset removes tracks");
    group.reset();require(destroyed==28,"all native curve objects destroyed exactly once");
    std::cout<<"PASS: Eye-to-HRC chain, seven arguments, curve evaluation, 24 packet limit, bypass, exceptions, scene reload/reset and native curve lifetime\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
