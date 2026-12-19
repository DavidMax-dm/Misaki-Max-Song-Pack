#pragma once
#include <cstdint>
#include <cstddef>

namespace sub_camera_session {
// Native PV clock in nanoseconds (pv_game+0x2D348). Controller pointers can
// alternate during community pause; pointer identity is deliberately ignored.
struct Timeline {
    int pv{-1};
    std::int64_t time{};
    bool observed{};
    bool observe(int next_pv, std::int64_t next_time) {
        const bool changed = !observed || next_pv != pv
            || (next_pv > 0 && next_time < time);
        observed = true; pv = next_pv; time = next_time;
        return changed;
    }
};
inline bool registered(std::uintptr_t texture, const std::uintptr_t* slots,
    std::size_t count) {
    if (!texture || !slots) return false;
    for (std::size_t i=0; i<count; ++i)
        if (slots[i]==texture) return true;
    return false;
}
inline bool owns_alias(std::uintptr_t current_backend, std::uintptr_t private_backend) {
    return private_backend && current_backend==private_backend;
}
}
