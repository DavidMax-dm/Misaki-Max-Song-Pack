#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace stage_render_texture_copy {
template<class T> inline T read(const void* data, std::size_t offset) {
    T value{};
    std::memcpy(&value, static_cast<const std::byte*>(data) + offset, sizeof(value));
    return value;
}

// 4A6554..4A663E binds native target render+1230+i*40 for slots[i].
// 4DB120 -> 2BFC60 copies target's mip-0 handle into (*ctx)+30.
// Read only: never temporarily unregister a texture or mutate an FBO/backend.
inline bool targets_registered_texture(const void* render, const void* ctx,
    std::uintptr_t texture) {
    if (!render || !ctx || !texture) return false;
    const auto* state = read<const void*>(ctx, 0);
    if (!state) return false;
    const auto desired = read<std::uintptr_t>(state, 0x30);
    if (!desired) return false;
    for (std::size_t i = 0; i < 15; ++i) {
        if (read<std::uintptr_t>(render, 0x11B0 + i * 8) != texture) continue;
        const auto* mip_handles = read<const void*>(render, 0x1230 + i * 0x40 + 0x38);
        if (mip_handles && read<std::uintptr_t>(mip_handles, 0) == desired)
            return true;
    }
    return false;
}
}
