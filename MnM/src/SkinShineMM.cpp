#include "SkinShineMM.hpp"

#include <Windows.h>
#include <detours.h>

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>

namespace skin_shine_mm {
namespace {

constexpr std::uintptr_t kMaterialSetupCall = 0x462a2b;
constexpr std::uintptr_t kMaterialSetup = 0x460ee0;
constexpr unsigned kSkinMaterial = 4;
constexpr std::ptrdiff_t kSpecularCoefficients = 0xa3c; // Batch cb2[36]
constexpr std::ptrdiff_t kSpecularOffset = 0xa4c;       // Batch cb2[37]

using MaterialSetup = void(*)(void*, void*, unsigned char, unsigned char);
MaterialSetup g_material_setup{};
std::atomic<float> g_strength{1.f};

void apply_skin_shine(void* context, void* mesh, unsigned char authored,
    unsigned char option) {
    g_material_setup(context, mesh, authored, option);
    const float strength = g_strength.load(std::memory_order_relaxed);
    if (strength == 1.f)
        return;
    const auto* material = *reinterpret_cast<const char* const*>(
        static_cast<const char*>(mesh) + 0x10);
    if (!material || *reinterpret_cast<const unsigned*>(material + 8) != kSkinMaterial)
        return;

    // Native setup writes a fresh Batch block before the draw uploads it.
    auto* data = *reinterpret_cast<char**>(static_cast<char*>(context) + 0x10);
    auto* coefficients = reinterpret_cast<float*>(data + kSpecularCoefficients);
    auto* offset = reinterpret_cast<float*>(data + kSpecularOffset);
    for (int channel = 0; channel < 3; ++channel) {
        coefficients[channel] *= strength;
        offset[channel] *= strength;
    }
    *reinterpret_cast<unsigned*>(data) |= 4;
}

} // namespace

void set_strength(float strength) {
    g_strength.store(strength, std::memory_order_relaxed);
}

void install() {
    const auto base = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    auto* call = reinterpret_cast<unsigned char*>(base + kMaterialSetupCall);
    constexpr unsigned char signature[]{0xe8, 0xb0, 0xe4, 0xff, 0xff, 0x83, 0xbb};
    if (std::memcmp(call, signature, sizeof signature) != 0)
        return;

    DWORD allocation_size{};
    auto* thunk = static_cast<unsigned char*>(
        DetourAllocateRegionWithinJumpBounds(call, &allocation_size));
    if (!thunk)
        return;
    const auto displacement = reinterpret_cast<std::intptr_t>(thunk) -
        reinterpret_cast<std::intptr_t>(call + 5);

    // Keep the shared entry intact so FullReflection's material detour can
    // still run. The local thunk preserves the four native arguments.
    constexpr unsigned char jump[]{0xff, 0x25, 0, 0, 0, 0};
    const auto hook = reinterpret_cast<std::uintptr_t>(&apply_skin_shine);
    constexpr auto thunk_size = sizeof jump + sizeof hook;
    DWORD protection{};
    if (displacement < std::numeric_limits<std::int32_t>::min()
        || displacement > std::numeric_limits<std::int32_t>::max()
        || !VirtualProtect(thunk, thunk_size, PAGE_READWRITE, &protection)) {
        VirtualFree(thunk, 0, MEM_RELEASE);
        return;
    }
    std::memcpy(thunk, jump, sizeof jump);
    std::memcpy(thunk + sizeof jump, &hook, sizeof hook);

    DWORD old_code_protection{};
    if (!VirtualProtect(thunk, thunk_size, PAGE_EXECUTE_READ, &protection)
        || !FlushInstructionCache(GetCurrentProcess(), thunk, thunk_size)
        || !VirtualProtect(call, 5, PAGE_EXECUTE_READWRITE, &old_code_protection)) {
        VirtualFree(thunk, 0, MEM_RELEASE);
        return;
    }

    g_material_setup = reinterpret_cast<MaterialSetup>(base + kMaterialSetup);
    const auto relative = static_cast<std::int32_t>(displacement);
    std::memcpy(call + 1, &relative, sizeof relative);
    VirtualProtect(call, 5, old_code_protection, &protection);
    FlushInstructionCache(GetCurrentProcess(), call, 5);
}

} // namespace skin_shine_mm
