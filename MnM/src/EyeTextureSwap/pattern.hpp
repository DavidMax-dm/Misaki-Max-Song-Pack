#pragma once
#include <cstdint>
#include <algorithm>
#include <vector>
namespace eye {
struct Pair {uint32_t source,destination;};
struct PatternVector {const Pair *begin,*end,*capacity;};
// MM+ stores the object-set texture array index in bits 20..31.
// Native draw compares texture patterns against the database ID in bits 0..19.
inline uint32_t material_texture_id(uint32_t packed){return packed==UINT32_MAX?UINT32_MAX:(packed&0xFFFFF);}
inline bool merge(std::vector<Pair>& pairs,Pair p) {
    auto it=std::find_if(pairs.begin(),pairs.end(),[&](Pair q){return q.source==p.source;});
    if(it!=pairs.end()){it->destination=p.destination;return true;}
    if(pairs.size()>=24)return false;pairs.push_back(p);return true;
}
}
