#pragma once

#include <array>
#include <cmath>
#include <cstddef>
#include <cstring>

namespace material_reflection {

constexpr std::size_t kCameraSize = 0x1b4;
constexpr std::size_t kViewRows = 0x34;
constexpr std::size_t kProjectionRows = 0x64;
constexpr std::size_t kProjectionViewRows = 0xa4;

inline bool validMatrix(const void* camera, std::size_t offset, std::size_t rows) {
    const auto* bytes = static_cast<const std::byte*>(camera);
    for (std::size_t row = 0; row < rows; ++row) {
        std::array<float, 4> values{};
        std::memcpy(values.data(), bytes + offset + row * sizeof values, sizeof values);
        bool nonzero = false;
        for (float value : values) {
            if (!std::isfinite(value)) return false;
            nonzero = nonzero || value != 0;
        }
        if (!nonzero) return false;
    }
    return true;
}

inline bool validProjectionView(const void* camera) {
    return validMatrix(camera, kProjectionViewRows, 4);
}

// Keep geometry in its authored world space for normal maps, lighting and
// shadow coordinates. V * R projects the same reflected points as the
// native simple_reflect shader using P * V * R.
inline bool buildCamera(const void* source, std::array<float, 4> plane, void* destination) {
    if (!source || !destination || !validMatrix(source, kViewRows, 3) ||
        !validMatrix(source, kProjectionRows, 4)) return false;
    const float length = std::hypot(plane[0], plane[1], plane[2]);
    if (!std::isfinite(length) || length < 1.e-6f) return false;
    for (float& value : plane) {
        value /= length;
        if (!std::isfinite(value)) return false;
    }

    auto* output = static_cast<std::byte*>(destination);
    const auto* input = static_cast<const std::byte*>(source);
    std::memcpy(output, input, kCameraSize);

    for (std::size_t offset : {0u, 12u, 24u}) {
        std::array<float, 3> vector{};
        std::memcpy(vector.data(), input + offset, sizeof vector);
        const float distance = vector[0] * plane[0] + vector[1] * plane[1] +
                               vector[2] * plane[2] + (offset == 24 ? 0.0f : plane[3]);
        for (std::size_t i = 0; i < vector.size(); ++i) {
            vector[i] -= 2 * distance * plane[i];
            if (!std::isfinite(vector[i])) return false;
        }
        std::memcpy(output + offset, vector.data(), sizeof vector);
    }

    float view[3][4]{};
    std::memcpy(view, input + kViewRows, sizeof view);
    for (auto& row : view) {
        const float dot = row[0] * plane[0] + row[1] * plane[1] + row[2] * plane[2];
        for (std::size_t i = 0; i < 4; ++i) row[i] -= 2 * dot * plane[i];
    }
    std::memcpy(output + kViewRows, view, sizeof view);
    return validMatrix(output, kViewRows, 3);
}

} // namespace material_reflection
