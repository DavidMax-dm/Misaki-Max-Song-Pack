#pragma once

#include <Windows.h>

#include <string>

namespace debug_log {

inline constexpr bool kEnabled = false;
inline void init(HMODULE, const wchar_t*) noexcept {}
inline constexpr bool enabled() noexcept { return false; }
inline void line(const std::wstring&) noexcept {}
inline void line_utf8(const char*) noexcept {}
inline void set_enabled(bool) noexcept {}
inline std::wstring current_directory() { return {}; }

} // namespace debug_log
