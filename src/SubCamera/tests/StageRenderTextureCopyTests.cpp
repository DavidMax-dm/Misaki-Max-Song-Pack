#include "../src/StageRenderTextureCopy.hpp"
#include <array>
#include <cstdlib>
#include <iostream>

template<class T, std::size_t N>
void put(std::array<std::byte, N>& dst, std::size_t offset, T value) {
    std::memcpy(dst.data() + offset, &value, sizeof(value));
}
void require(bool condition) {
    if (!condition) { std::cerr << "Stage copy filter FAIL\n"; std::exit(1); }
}
int main() {
    using stage_render_texture_copy::targets_registered_texture;
    std::array<std::byte, 0x1600> render{};
    std::array<std::byte, 0x40> state{};
    const void* state_ptr = state.data();
    constexpr std::uintptr_t texture = 0x12345678, desired = 0x87654321;
    std::uintptr_t fbo = desired, other_fbo = desired + 1;
    auto test = [&] { return targets_registered_texture(render.data(), &state_ptr, texture); };
    require(!targets_registered_texture(nullptr, &state_ptr, texture));
    require(!targets_registered_texture(render.data(), nullptr, texture));
    require(!targets_registered_texture(render.data(), &state_ptr, 0));
    require(!test());
    put(state, 0x30, desired);
    for (std::size_t slot : {std::size_t(0), std::size_t(7), std::size_t(14)}) {
        render.fill(std::byte{});
        put(render, 0x11B0 + slot * 8, texture);
        require(!test()); // Uninitialized framebuffer must not be suppressed.
        put(render, 0x1230 + slot * 0x40 + 0x38, &other_fbo);
        require(!test()); // Other bound framebuffer remains native.
        put(render, 0x1230 + slot * 0x40 + 0x38, &fbo);
        const auto before = render;
        require(test());
        require(render == before); // Lookup never unregisters or mutates targets.
        require(!targets_registered_texture(render.data(), &state_ptr, texture + 1));
        put(state, 0x30, desired + 2);
        require(!test());
        put(state, 0x30, desired);
        put(render, 0x11B0 + slot * 8, std::uintptr_t{});
        require(!test()); // Stale FBO alone cannot suppress an unregistered texture.
    }
    render.fill(std::byte{});
    put(render, 0x11B0, texture);
    put(render, 0x1230 + 0x38, &other_fbo);
    put(render, 0x11B0 + 14 * 8, texture);
    put(render, 0x1230 + 14 * 0x40 + 0x38, &fbo);
    require(test()); // Search all matching registrations, not only the first.
    state_ptr = nullptr;
    require(!test());
    std::cout << "Stage copy filter: PASS (target isolation, slot bounds, stale registration, read-only lookup)\n";
}
