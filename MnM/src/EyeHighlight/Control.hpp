#pragma once
#include <array>
#include <algorithm>
#include <cstdint>
#include <string_view>
#include <vector>
namespace eye_highlight {
constexpr int opcode = 187;
constexpr int default_tenths = 10;
struct Key { std::int32_t tick; int slot; int tenths; };
inline bool valid(int slot,int value){return slot>=-1 && slot<6 && value>=0 && value<=10000;}
inline bool eye_material(std::string_view name){return name.find("EYEBALL")!=name.npos;}
inline std::array<int,6> at(const std::vector<Key>& keys,std::int32_t tick,bool playing){
    std::array<int,6> out;out.fill(default_tenths);
    if(!playing)return out;
    for(auto& k:keys){if(k.tick>tick)break;if(!valid(k.slot,k.tenths))continue;
        if(k.slot==-1)out.fill(k.tenths);else out[k.slot]=k.tenths;}
    return out;
}
// A shared material can only be controlled when all observed owners agree.
inline int resolve(unsigned owners,const std::array<int,6>& values){
    int value=-1;
    for(int i=0;i<6;++i)if(owners&(1u<<i)){
        if(value<0)value=values[i];else if(value!=values[i])return default_tenths;
    }
    return value<0?default_tenths:value;
}
}
