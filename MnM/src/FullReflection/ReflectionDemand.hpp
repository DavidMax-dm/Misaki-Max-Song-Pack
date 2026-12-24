#pragma once
#include <cstddef>
namespace reflection_demand {
template<class T> T& field(void* object, size_t offset){return *reinterpret_cast<T*>(static_cast<char*>(object)+offset);}
// Current submission epoch only. Unknown records conservatively retain reflection.
inline thread_local int vetoCategory=-1, vetoKind=-1, vetoShader=-1;
inline thread_local bool reflectionEpochReady=false;
inline thread_local bool reflectionMainSeen=false;
inline thread_local bool reflectionReceiverPossible=true;
inline bool knownNoPlanarReceiver(void* mesh) {
    if(!mesh || field<void*>(mesh,0x100))return false;
    auto* material=field<void*>(mesh,0x10);
    if(!material)return false;
    switch(field<unsigned>(material,8)) {
    case 1: case 2: case 3: case 4: case 5: case 7: case 8:
    case 9: case 0xa: case 0xb: case 0x16: case 0x17:return true;
    default:return false;
    }
}
inline void observeReflectionDemand(int category,void* object) {
    // Shadow/reflection/refraction/SSS queues cannot consume their own planar result.
    if(category>=4 && category<=19)return;
    reflectionMainSeen=true;
    if(reflectionReceiverPossible)return;
    vetoCategory=category;vetoKind=object?static_cast<int>(field<unsigned>(object,0)):-1;vetoShader=-1;
    if(!object){reflectionReceiverPossible=true;return;}
    const auto kind=field<unsigned>(object,0);
    auto* mesh=field<void*>(object,0x48);
    if(kind==0 && mesh && field<void*>(mesh,0x10))vetoShader=static_cast<int>(field<unsigned>(field<void*>(mesh,0x10),8));
    if(kind==0){reflectionReceiverPossible=!knownNoPlanarReceiver(mesh);return;}
    if(kind==3 && mesh){
        const auto count=field<unsigned>(mesh,0);
        if(count>0 && count<=40){
            for(unsigned i=0;i<count;++i)if(!knownNoPlanarReceiver(field<void*>(mesh,8+i*sizeof(void*)))){
                reflectionReceiverPossible=true;break;
            }
            return;
        }
    }
    reflectionReceiverPossible=true;
}

}
