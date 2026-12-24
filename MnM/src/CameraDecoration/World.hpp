#pragma once
#include <cstring>
namespace decoration_world {
inline void* translated(void* src,float* copy,float dy,bool alreadyApplied){
 if(!src||alreadyApplied||dy==0)return src;
 std::memcpy(copy,src,16*sizeof(float));
 copy[7]+=dy;
 return copy;
}
inline float* enter(float* stack,unsigned top,float dy,float& saved){
 if(top>=64||!dy)return nullptr;
 float* y=stack+16*top+7;
 saved=*y;*y+=dy;return y;
}
inline void leave(float* y,float saved){if(y)*y=saved;}
}
