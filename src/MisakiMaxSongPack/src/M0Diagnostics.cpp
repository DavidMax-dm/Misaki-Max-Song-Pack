#include "M0Diagnostics.hpp"

#include <cstdarg>
#include <atomic>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <mutex>

namespace m0_diagnostics {
namespace {

std::mutex g_mutex;
std::filesystem::path g_path;
bool g_initialized = false;
std::atomic<std::uint64_t> g_frame{};

} // namespace

void initialize(HMODULE module) {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_initialized)
        return;

    wchar_t module_path[32768]{};
    const DWORD length = module
        ? GetModuleFileNameW(module, module_path, _countof(module_path)) : 0;
    g_path = (length && length < _countof(module_path)
        ? std::filesystem::path(module_path).parent_path()
        : std::filesystem::current_path()) / L"MisakiMax_M0.log";
    std::ofstream stream(g_path, std::ios::trunc | std::ios::binary);
    if (stream)
        stream << "[M0.1_SELECTION_TRACE]\r\n";
    g_initialized = true;
}

void next_frame() {
    g_frame.fetch_add(1, std::memory_order_relaxed);
}

std::uint64_t frame() {
    return g_frame.load(std::memory_order_relaxed);
}

void log(const char* format, ...) {
    if (!format)
        return;
    char line[2048]{};
    va_list args;
    va_start(args, format);
    vsnprintf_s(line, sizeof(line), _TRUNCATE, format, args);
    va_end(args);

    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_path.empty())
        return;
    std::ofstream stream(g_path, std::ios::app | std::ios::binary);
    if (stream)
        stream << line << "\r\n";
}

} // namespace m0_diagnostics
