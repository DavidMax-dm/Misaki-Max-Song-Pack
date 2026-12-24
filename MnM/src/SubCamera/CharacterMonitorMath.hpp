#pragma once
#include <array>
#include <cstddef>

namespace character_monitor {
inline std::array<float, 16> uv_transform(float tiling_x, float tiling_y,
    float offset_x, float offset_y) {
    std::array<float, 16> matrix{};
    matrix[0] = tiling_x; matrix[3] = offset_x;
    matrix[5] = tiling_y; matrix[7] = offset_y;
    matrix[10] = matrix[15] = 1;
    return matrix;
}
inline std::array<float, 16> character_uv_transform(int character, int count,
    float tiling_x, float tiling_y, float offset_x, float offset_y) {
    return uv_transform(tiling_x / count, tiling_y,
        (character + offset_x) / count, offset_y);
}
inline float horizontal_offset(float bound_x, std::size_t index,
    std::size_t count) {
    return bound_x * (static_cast<float>(index)
        - 0.5f * static_cast<float>(count - 1));
}
// MM+ native camera matrix orientation, right-handed view, reverse-Z [0,1].
inline std::array<float, 16> projection(float width, float height,
    float near_clip, float far_clip) {
    std::array<float, 16> p{};
    p[0] = 2.0f / width;
    p[5] = 2.0f / height;
    p[10] = 1.0f / (far_clip - near_clip);
    p[11] = far_clip / (far_clip - near_clip);
    p[15] = 1.0f;
    return p;
}
}
