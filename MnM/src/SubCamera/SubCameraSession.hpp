#pragma once
#include <cstdint>
#include <cstddef>

namespace sub_camera_session {
// PV978 pause corrections reached 22.53 ms. Keep the previous high-water
// mark so repeated steps backwards cannot disguise a longer seek.
inline bool clock_correction(std::int64_t previous, std::int64_t now) {
    return now > 0 && previous > now && previous - now <= 50'000'000;
}
inline bool hold_frame(bool valid, std::int64_t presented, std::int64_t current) {
    return valid && current >= 0 && (presented == current || clock_correction(presented, current));
}
// Native PV clock in nanoseconds (pv_game+0x2D348). Controller pointers can
// alternate during community pause; pointer identity is deliberately ignored.
struct Timeline {
    int pv{-1};
    std::int64_t time{};
    bool observed{};
    bool observe(int next_pv, std::int64_t next_time) {
        if (observed && pv > 0 && next_pv == pv && clock_correction(time, next_time))
            return false;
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
