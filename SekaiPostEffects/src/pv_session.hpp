#pragma once
#include <atomic>
#include <cstdint>
// Native lifecycle notifications only: no clock polling, deadlines or menu scans.
class SekaiPvSession {
    std::atomic<std::uintptr_t> owner_{};
    std::atomic<int> pv_{-1};
    std::atomic<bool> ending_{false}, playbackLoaded_{false};
public:
    bool loaded(std::uintptr_t owner, std::uintptr_t controller, int pv, bool enabled) {
        if (!owner || controller != owner + 0xc8) return false;
        ending_.store(false,std::memory_order_release);
        pv_.store(-1, std::memory_order_release);
        owner_.store(owner, std::memory_order_release);
        playbackLoaded_.store(enabled && pv>0,std::memory_order_release);
        pv_.store(enabled && pv > 0 ? pv : -1, std::memory_order_release);
        return true;
    }
    bool finished(std::uintptr_t owner) {
        if (!owner || owner_.load(std::memory_order_acquire) != owner) return false;
        ending_.store(false,std::memory_order_release);
        pv_.store(-1, std::memory_order_release);
        return true;
    }
    bool ending(int pv) const {return ending_.load(std::memory_order_acquire)&&allows(pv);}
    bool begin_ending(std::uintptr_t owner){
        if(!owner||owner_.load(std::memory_order_acquire)!=owner||pv_.load()<=0)return false;
        ending_.store(true,std::memory_order_release);return true;
    }
    bool restartable(std::uintptr_t owner) const {return owns(owner)&&playbackLoaded_.load(std::memory_order_acquire);}
    bool owns(std::uintptr_t owner) const {return owner && owner_.load(std::memory_order_acquire)==owner;}
    bool allows(int pv) const { return pv > 0 && pv_.load(std::memory_order_acquire) == pv; }
};
