#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstring>

namespace root1_sss {
struct Position { float x, y, z; };
struct Anchor { Position position{}; bool visible{}; };
struct Parameters { float inverse_scale; std::array<float, 4> strength; };
inline bool finite(Position p) {
    return std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(p.z);
}
inline float distance(Position a, Position b) {
    const float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return std::sqrt((y * y + x * x) + z * z);
}
// Native MM+ 1405BDF60 / 1405BE010..BE25A. Only P1/P2 anchors are
// considered by the native algorithm. Replace its global camera accessors
// with the already evaluated private cam_data; never write the global camera.
inline bool calculate(Position eye, Position interest, float fov_degrees,
    const std::array<Anchor, 2>& anchors, Parameters& out) {
    if (!finite(eye) || !finite(interest) || !std::isfinite(fov_degrees)
        || fov_degrees <= 0 || fov_degrees >= 180) return false;
    std::array<Position, 2> positions{interest, interest};
    std::array<float, 2> distances{999999.0f, 999999.0f};
    for (std::size_t i = 0; i < anchors.size(); ++i) {
        if (!anchors[i].visible || !finite(anchors[i].position)) continue;
        positions[i] = anchors[i].position;
        distances[i] = distance(eye, positions[i]);
    }
    const Position closest = positions[distances[0] <= distances[1] ? 0 : 1];
    if (distance(interest, closest) > 1.25f) interest = closest;
    const float camera_distance = std::max(distance(eye, interest), 0.25f);
    const float fov_scale = std::max(
        std::tan(fov_degrees * 0.008726646192371845f) * 5.0f, 0.25f);
    const float inverse_scale = 1.0f / std::clamp(fov_scale * camera_distance, 0.25f, 100.0f);
    if (!std::isfinite(inverse_scale)) return false;
    float strength = 0.6f;
    if (static_cast<double>(inverse_scale) < 0.145)
        strength = std::max(inverse_scale - 0.02f, 0.0f) * 4.8f;
    out = {inverse_scale, {strength, 0, 0, 0}};
    return true;
}

using SetBatchFn = void (__fastcall*)(void*, const void*);
// Borrow only helper's 20 bytes of CPU scalar parameters. Its shader/buffer
// references remain untouched. Native filter uploads coefficients into the
// command stream immediately; restore before native main recording resumes.
class ScopedParameters {
    std::byte* helper_{};
    std::array<std::byte, 20> saved_{};
    void* ctx_{};
    SetBatchFn set_batch_{};
public:
    ScopedParameters(void* helper, const Parameters* parameters,
        void* ctx, SetBatchFn set_batch) : ctx_(ctx), set_batch_(set_batch) {
        if (!helper || !parameters) return;
        helper_ = static_cast<std::byte*>(helper);
        std::memcpy(saved_.data(), helper_ + 0x60, saved_.size());
        std::memcpy(helper_ + 0x60, &parameters->inverse_scale, sizeof(float));
        std::memcpy(helper_ + 0x64, parameters->strength.data(), 4 * sizeof(float));
    }
    void restore() {
        if (!helper_) return;
        std::memcpy(helper_ + 0x60, saved_.data(), saved_.size());
        if (set_batch_) set_batch_(ctx_, helper_ + 0x64);
        helper_ = nullptr;
    }
    ~ScopedParameters() { restore(); }
    ScopedParameters(const ScopedParameters&) = delete;
    ScopedParameters& operator=(const ScopedParameters&) = delete;
};
}
