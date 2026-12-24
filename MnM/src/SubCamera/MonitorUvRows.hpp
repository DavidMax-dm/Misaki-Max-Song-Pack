#pragma once
#include <array>
#include <algorithm>

namespace monitor_uv_rows {
// Batch.g_texcoord_transforms is two pairs of float4 rows. Native1A4CB0
// copies the row-major material matrix unchanged; only its first two rows
// are used for one UV set (4622B1..4622C0 /462320..46232F).
inline bool replace(std::array<float, 16>& rows,
    const std::array<float, 16>& matrix, int uv_set) {
    if (uv_set < 0 || uv_set > 1) return false;
    std::copy_n(matrix.begin(), 8, rows.begin() + uv_set * 8);
    return true;
}
}
