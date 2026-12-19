#include "../src/Root1ToneMap.hpp"
#include <cstdio>
#include <cstdlib>

using namespace root1_color;
static void require(bool value) { if (!value) std::abort(); }
template<class T, std::size_t N> void put(std::array<std::byte, N>& b, int off, T value) {
    std::memcpy(b.data() + off, &value, sizeof value);
}
static int calls;
static std::uintptr_t source = 123;
static void __fastcall capture(void* t, void* ctx, std::int64_t a3, std::int64_t a4,
    int w, int h, const void* src, const void* bloom, const void* back, const void* light,
    float quality, int ow, int oh, float s, float v, const float* exposure,
    const float* scale, const float* offset, int fade_method, const float* fade,
    int method, float gamma, const float* flare_position, float flare_scale,
    float flare, float shaft, const void* contour, const void* contour_depth,
    const void* depth, bool npr, bool option, bool mask) {
    ++calls;
    require(read<float>(t, 0x4E0) == 1 && ctx == reinterpret_cast<void*>(456));
    require(a3 == 0 && a4 == 0 && w == 1920 && h == 1080 && ow == w && oh == h);
    require(src == &source && quality == 1 && s == 1 && v == 1);
    for (auto p : {bloom, back, light, contour, contour_depth, depth})
        require(read<std::uintptr_t>(p, 0) == 0);
    require(exposure[0] == 0.5f && exposure[1] == 0.03125f
        && exposure[2] == 0.25f && exposure[3] == 0.5f);
    require(scale[0] == 1 && scale[1] == 2 && scale[2] == 3);
    require(offset[0] == 0.1f && fade_method == 0 && fade[3] == 0);
    require(method == 0 && gamma == 1 && flare_position[0] == 0);
    require(flare_scale == 50 && flare == 0 && shaft == 0 && !npr && !option && !mask);
}
int main() {
    std::array<std::byte, 0x1948> render{};
    std::array<std::byte, 0xA00> transfer{};
    put(render, 0x16F0, 1);
    put(render, 0x18C8, 2.0f); put(render, 0x18CC, 0.5f);
    put(render, 0x18D0, 1); put(render, 0x18D4, 1.0f);
    put(transfer, 0x9F8, 0.5f); put(transfer, 0x4E0, 1.5f);
    for (int i = 0; i < 3; ++i) {
        put(render, 0x1730 + i * 4, float(i + 1));
        put(render, 0x1748 + i * 4, float(i + 1) * 0.1f);
    }
    Parameters p{};
    require(parameters(render.data(), transfer.data(), p));
    auto before = transfer;
    draw(capture, transfer.data(), reinterpret_cast<void*>(456), 1920, 1080, &source, p);
    require(calls == 1 && transfer == before);
    // Independent native RDC baseline: g_tone_scale=1, g_tone_offset=0.
    // 1404A4789 passes [RBP-60] as arg17; 1404A477D passes [RBP-70] as arg18.
    for (int i = 0; i < 3; ++i) {
        put(render, 0x1730 + i * 4, 1.0f);
        put(render, 0x1748 + i * 4, 0.0f);
    }
    require(parameters(render.data(), transfer.data(), p));
    for (int i = 0; i < 3; ++i) require(p.scale[i] == 1 && p.offset[i] == 0);
    put(render, 0x16F0, -1); require(!parameters(render.data(), transfer.data(), p));
    put(render, 0x16F0, 2); require(!parameters(render.data(), transfer.data(), p));
    put(render, 0x16F0, 1);
    put(transfer, 0x9F8, 0.0f);
    require(parameters(render.data(), transfer.data(), p) && p.exposure[0] == 0.1f);
    put(transfer, 0x9F8, 2.0f);
    require(parameters(render.data(), transfer.data(), p) && p.exposure[0] == 1.0f);
    put(render, 0x18C8, std::nanf(""));
    require(!parameters(render.data(), transfer.data(), p));
    std::puts("Root1 color: native argument forwarding, offsets, scale restoration and bounds PASS");
}
