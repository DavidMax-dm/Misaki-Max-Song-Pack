#pragma once
#include <cstdint>

// FUN_140460EE0 obtains the global native SSS object through 1405BDA20.
// If object+1 is zero it replaces the authored material ambient.w with 1,
// cancelling the SSS sample. Binding a private final via 1405BE630 alone
// does not enable this material path. This byte owns no resource reference.
class ScopedSssMaterialEnable {
    std::uint8_t* flag_{};
    std::uint8_t saved_{};
public:
    ScopedSssMaterialEnable(void* native_sss, bool private_final_ready) {
        if (!native_sss || !private_final_ready) return;
        flag_ = static_cast<std::uint8_t*>(native_sss) + 1;
        saved_ = *flag_;
        *flag_ = 1;
    }
    ~ScopedSssMaterialEnable() { if (flag_) *flag_ = saved_; }
    ScopedSssMaterialEnable(const ScopedSssMaterialEnable&) = delete;
    ScopedSssMaterialEnable& operator=(const ScopedSssMaterialEnable&) = delete;
};
