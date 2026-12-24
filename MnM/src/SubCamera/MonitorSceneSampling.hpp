#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace character_monitor {
// FUN_1404D5090 writes Scene.g_view at render_data+0x6BC;
// shader reflection places g_view at Scene+0x3A0, hence Scene starts at
// render_data+0x31C. g_framebuffer_size is Scene+0x360 => +0x67C.
// These are CPU constant-buffer floats, not resource/refcount handles.
class ScopedSceneSamplingSize {
    std::byte* data_{};
    std::array<float, 4> saved_{};
    void mark_scene_dirty() const {
        std::uint32_t flags{};
        std::memcpy(&flags, data_, sizeof(flags));
        flags |= 0x02; // RENDER_DATA_SCENE_UPDATE; keep all other dirty bits.
        std::memcpy(data_, &flags, sizeof(flags));
    }
public:
    static constexpr std::size_t kFramebufferSizeOffset = 0x67C;
    ScopedSceneSamplingSize(void* data, std::uint32_t width, std::uint32_t height)
        : data_(static_cast<std::byte*>(data)) {
        if (!data_ || !width || !height) { data_ = nullptr; return; }
        std::memcpy(saved_.data(), data_ + kFramebufferSizeOffset, sizeof(saved_));
        const std::array<float, 4> size{
            1.0f / width, 1.0f / height, 1.0f / width, 1.0f / height};
        std::memcpy(data_ + kFramebufferSizeOffset, size.data(), sizeof(size));
        mark_scene_dirty();
    }
    ~ScopedSceneSamplingSize() {
        if (!data_) return;
        std::memcpy(data_ + kFramebufferSizeOffset, saved_.data(), sizeof(saved_));
        mark_scene_dirty();
    }
    ScopedSceneSamplingSize(const ScopedSceneSamplingSize&) = delete;
    ScopedSceneSamplingSize& operator=(const ScopedSceneSamplingSize&) = delete;
};
}
