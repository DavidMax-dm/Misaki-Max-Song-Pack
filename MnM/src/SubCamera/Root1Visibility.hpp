#pragma once
#include <cmath>

namespace root1_visibility {
// C580 branches to a main-view-only box test on result 2 (45C889/45C93B).
// A sphere intersecting the private view must survive that branch.
inline int merge(int native, float x, float y, float depth, float radius,
    float horizontal, float vertical, float near_clip, float far_clip) {
    if ((native != 0 && native != 2) || !std::isfinite(depth)
        || depth + radius < near_clip || depth - radius > far_clip)
        return native;
    const auto intersects = [&](float distance, float slope) {
        return std::abs(distance) <= depth * slope + radius * std::hypot(1.f, slope);
    };
    return intersects(x, horizontal) && intersects(y, vertical) ? 1 : native;
}
}
