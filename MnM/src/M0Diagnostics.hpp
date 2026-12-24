#pragma once

#include <Windows.h>
#include <cstdint>

namespace m0_diagnostics {

inline constexpr bool kEnabled = false;
inline void initialize(HMODULE) noexcept {}
template <typename... Args>
inline void log(const char*, Args&&...) noexcept {}
inline void next_frame() noexcept {}
inline constexpr std::uint64_t frame() noexcept { return 0; }

} // namespace m0_diagnostics
