#pragma once
#include <atomic>
#include <cstdint>

namespace fog_depth_height_fix {
constexpr bool fog_pv_allowed(std::int32_t pv) { return pv == 942 || pv == 70211; }

// Native pv_game owns its primary DSC controller at +0xc8 in the supported EXE.
// Supplemental/performer controllers must not change the session's fog state.
class FogPvSession {
    std::atomic<std::uintptr_t> owner_{};
    std::atomic<std::int32_t> active_pv_{-1};
public:
    void loaded(std::uintptr_t owner, std::uintptr_t controller,
        std::int32_t pv, bool playing) {
        if (!owner || controller != owner + 0xc8) return;
        active_pv_.store(-1, std::memory_order_release);
        owner_.store(owner, std::memory_order_release);
        active_pv_.store(playing && fog_pv_allowed(pv) ? pv : -1,
            std::memory_order_release);
    }
    void finished(std::uintptr_t owner) {
        if (owner && owner_.load(std::memory_order_acquire) == owner)
            active_pv_.store(-1, std::memory_order_release);
    }
    void dsc_state(std::uintptr_t owner, std::uintptr_t controller, bool playing) {
        if (!playing && controller == owner + 0xc8) finished(owner);
    }
    void native_frame(std::uintptr_t owner, std::uintptr_t controller,
        std::int32_t pv, bool playing, bool running, bool ending) {
        if (!owner || controller != owner + 0xc8
            || owner_.load(std::memory_order_acquire) != owner) return;
        const auto desired = playing && running && !ending && fog_pv_allowed(pv) ? pv : -1;
        if (active_pv_.load(std::memory_order_acquire) != desired)
            active_pv_.store(desired, std::memory_order_release);
    }
    std::int32_t active_pv() const {
        return active_pv_.load(std::memory_order_acquire);
    }
};
}
