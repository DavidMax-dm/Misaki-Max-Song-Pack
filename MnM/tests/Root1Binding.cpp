#include "../src/SubCamera/Root1ToneMap.hpp"
#include <cstdio>
using namespace root1_color;
static const void* back;
static const void* frame;
static bool ok;
static void __fastcall inspect(void* transfer, void*, std::int64_t, std::int64_t,
    int w,int h,const void* source,const void*,const void* sprite,const void*,
    float,int rw,int rh,float sx,float sy,const float*,const float*,const float*,
    int,const float*,int,float,const float*,float,float,float,const void*,const void*,const void*,bool,bool,bool) {
    ok = source==frame && sprite && (back ? sprite==back : read<std::uintptr_t>(sprite,0)==0)
        && w==rw && h==rh && sx==1 && sy==1 && read<float>(transfer,0x4e0)==1;
}
int main(){
    Parameters p{};
    std::array<std::byte,0x500> transfer{};
    float scale=1.5f;
    std::memcpy(transfer.data()+0x4e0,&scale,4);
    std::uintptr_t a=1,b=2,c=3;
    frame=&c;
    for(auto v: std::array<const void*,5>{&a,nullptr,&b,&b,nullptr}){
        back=v; ok=false;
        draw(inspect,transfer.data(),nullptr,v==&a?1920:1280,v==&a?1080:720,frame,p,v);
        if(!ok||read<float>(transfer.data(),0x4e0)!=scale)return 1;
    }
    puts("PASS Root1 AET_BACK transition, empty binding, repeated frame and transfer scale restoration");
}
