#pragma once
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <vector>

namespace mgf_main_dsc {
constexpr std::size_t kBufferBytes = 0x2BF20; // self+0x0C .. self+0x2BF2C(cursor)
// Native modern FT command lengths, IDs0..106. Unlike MGF, native104 is
// STAGE_LIGHT(3). The sole extension accepted by this special reader is170(1).
constexpr int kLengths[] = {
    0,1,4,2,2,2,7,4,2,6,2,1,6,2,1,1,
    3,2,3,5,5,4,4,5,2,0,2,4,2,2,1,21,
    0,3,2,5,1,1,7,1,1,2,1,2,1,2,3,3,
    1,2,2,3,6,6,1,1,2,3,1,2,2,4,4,1,
    2,1,2,1,1,3,3,2,2,1,9,3,2,4,2,3,
    2,24,1,2,1,3,1,3,4,1,2,6,3,2,3,3,
    4,1,1,3,3,4,1,3,3,8,2
};
static_assert(sizeof(kLengths)/sizeof(*kLengths)==107);
struct Event { std::int32_t next_word{}, tick{}; bool enabled{}; };
struct Plan {
    int pv{};
    std::vector<std::int32_t> original, clean;
    std::vector<Event> events;
    std::size_t commands{};
    bool enabled_at(std::int32_t cursor) const {
        if (cursor < 1 || static_cast<std::size_t>(cursor) >= clean.size()) return false;
        bool state = false;
        for (const auto& event : events) {
            if (event.next_word > cursor) break;
            state = event.enabled;
        }
        return state;
    }
};
inline Plan make_plan(int pv, const std::vector<std::int32_t>& words) {
    if (words.empty() || words.size()*4 > kBufferBytes
        || (words[0]!=0x14050921 && words[0]!=0x15122517))
        throw std::runtime_error("Unsupported main DSC header/size");
    Plan plan; plan.pv=pv; plan.original=words; plan.clean.push_back(words[0]);
    int tick=0; bool ended=false;
    for (std::size_t pos=1;pos<words.size();) {
        const int opcode=words[pos];
        const int count=opcode==170 ? 1 : (opcode>=0 && opcode<107 ? kLengths[opcode] : -1);
        if (count<0 || pos+count+1>words.size()) throw std::runtime_error("Invalid main DSC command");
        // Branch-dependent commands need a dedicated state-machine model.
        // Do not silently flatten branches; this first version supports the
        // supplied linear PV70706 script (which has no opcode65).
        if (opcode==65) throw std::runtime_error("Main DSC branch mode unsupported");
        if (opcode==1) tick=words[pos+1];
        if (opcode==170) {
            if (ended) throw std::runtime_error("170 after END");
            plan.events.push_back({static_cast<std::int32_t>(plan.clean.size()),tick,words[pos+1]!=0});
        } else {
            plan.clean.insert(plan.clean.end(),words.begin()+pos,words.begin()+pos+count+1);
        }
        if(opcode==0) ended=true;
        pos+=count+1;++plan.commands;
    }
    if (!ended) throw std::runtime_error("Main DSC missing END");
    return plan;
}
// All validation precedes the write; unknown buffers are never mutated.
inline bool apply(const Plan& plan, void* buffer, std::size_t capacity) {
    if(!buffer || plan.original.size()*4>capacity) return false;
    const auto original_bytes=plan.original.size()*4, clean_bytes=plan.clean.size()*4;
    if(std::memcmp(buffer,plan.original.data(),original_bytes)!=0) {
        if(std::memcmp(buffer,plan.clean.data(),clean_bytes)!=0) return false;
        const auto* tail=static_cast<const unsigned char*>(buffer)+clean_bytes;
        for(std::size_t i=0;i<original_bytes-clean_bytes;++i) if(tail[i]) return false;
        return true; // already sanitized, e.g. a reused/restarted controller
    }
    std::memcpy(buffer,plan.clean.data(),clean_bytes);
    std::memset(static_cast<unsigned char*>(buffer)+clean_bytes,0,original_bytes-clean_bytes);
    return true;
}
}
