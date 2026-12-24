#pragma once
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace root1_color {
// MM+ 1404A4220 -> 14049DD40, checked against the native x64 stack.
// Resource arguments point to native backend references, not texture objects.
using DrawFn = void (__fastcall*)(void*, void*, std::int64_t, std::int64_t,
    std::int32_t, std::int32_t, const void*, const void*, const void*, const void*,
    float, std::int32_t, std::int32_t, float, float, const float*, const float*,
    const float*, std::int32_t, const float*, std::int32_t, float, const float*,
    float, float, float, const void*, const void*, const void*, bool, bool, bool);

template<class T> T read(const void* p, std::size_t offset) {
    T result;
    std::memcpy(&result, static_cast<const std::byte*>(p) + offset, sizeof result);
    return result;
}

struct Parameters {
    std::array<float, 4> exposure;
    std::array<float, 3> scale;
    std::array<float, 3> offset;
    std::int32_t method;
    float gamma;
};

inline bool parameters(const void* render, const void* transfer, Parameters& p) {
    // Native tone_trans_index addresses two vec3 entries in 1404A4220.
    const auto index = read<std::int32_t>(render, 0x16F0);
    if (index < 0 || index > 1) return false;
    float gain = read<float>(transfer, 0x9F8);
    if (!std::isfinite(gain)) return false;
    // Same lower/upper selection as 1404A4592..1404A45B3.
    if (gain < 0.1f) gain = 0.1f;
    if (gain > 1.0f) gain = 1.0f;
    const float exposure = read<float>(render, 0x18C8) * read<float>(render, 0x18CC);
    p.exposure = {exposure * gain, 0.0625f * gain, exposure * 0.5f * gain,
        float(read<std::int32_t>(render, 0x18D0)) * gain};
    for (int i = 0; i < 3; ++i) {
        // 1404A4648..466D -> [RBP-60] -> arg17 = scale.
        // 1404A461E..4643 -> [RBP-70] -> arg18 = offset.
        p.scale[i] = read<float>(render, 0x1724 + index * 12 + i * 4);
        p.offset[i] = read<float>(render, 0x173C + index * 12 + i * 4);
    }
    p.method = read<std::int32_t>(render, 0x18C4);
    p.gamma = read<float>(render, 0x18D4);
    if (p.method < 0 || p.method > 2 || !std::isfinite(p.gamma)) return false;
    for (float x : p.exposure) if (!std::isfinite(x)) return false;
    for (float x : p.scale) if (!std::isfinite(x)) return false;
    for (float x : p.offset) if (!std::isfinite(x)) return false;
    return true;
}

inline void draw(DrawFn fn, void* transfer, void* ctx, int width, int height,
    const void* source, const Parameters& p, const void* aet_back) {
    const std::uintptr_t empty{};
    constexpr float no_fade[4]{};
    constexpr float flare_position[2]{};
    // The helper records viewport/UV values immediately. Our targets already
    // have their final dimensions; do not apply main SSAA scale a second time.
    auto* scale = static_cast<std::byte*>(transfer) + 0x4E0;
    const float saved_scale = read<float>(transfer, 0x4E0);
    constexpr float one = 1.0f;
    std::memcpy(scale, &one, sizeof one);
    // Native argument 9 selects the pre-sprite tone-map variant and binds t6.
    fn(transfer, ctx, 0, 0, width, height, source, &empty, aet_back ? aet_back : &empty, &empty,
        1.0f, width, height, 1.0f, 1.0f, p.exposure.data(), p.scale.data(),
        p.offset.data(), 0, no_fade, p.method, p.gamma, flare_position,
        50.0f, 0.0f, 0.0f, &empty, &empty, &empty, false, false, false);
    std::memcpy(scale, &saved_scale, sizeof saved_scale);
}
} // namespace root1_color
