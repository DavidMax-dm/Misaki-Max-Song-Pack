#include "../src/MonitorUvRows.hpp"
#include "../src/CharacterMonitorMath.hpp"
#include <cmath>
#include <cstdlib>
#include <iostream>

void require(bool ok) {
    if (!ok) { std::cerr << "Monitor UV rows FAIL\n"; std::exit(1); }
}
bool close(float a, float b) { return std::fabs(a-b) < 0.000001f; }
int main() {
    const std::array<float, 16> initial{1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16};
    for (int character = 0; character < 5; ++character) {
        const auto matrix = character_monitor::character_uv_transform(
            character, 5, 1, 1, 0, 0);
        for (int uv = 0; uv < 2; ++uv) {
            auto rows = initial;
            require(monitor_uv_rows::replace(rows, matrix, uv));
            const int start = uv * 8;
            // Actual shader dp3 rows applied to (u,v,1): select exactly one
            // fifth of the atlas, including both ends of every character slot.
            require(close(rows[start], .2f));
            require(close(rows[start+3], character*.2f));
            require(close(rows[start]+rows[start+3], (character+1)*.2f));
            require(rows[start+5] == 1 && rows[start+7] == 0);
            for (int i = 0; i < 8; ++i)
                require(rows[(1-uv)*8+i] == initial[(1-uv)*8+i]);
        }
    }
    const auto transformed = character_monitor::uv_transform(-2, 3, .25f, -.5f);
    auto rows = initial;
    require(monitor_uv_rows::replace(rows, transformed, 0));
    require(rows[0] == -2 && rows[3] == .25f && rows[5] == 3 && rows[7] == -.5f);
    const auto unchanged = rows;
    require(!monitor_uv_rows::replace(rows, transformed, -1));
    require(!monitor_uv_rows::replace(rows, transformed, 2));
    require(rows == unchanged);
    std::cout << "Monitor UV rows: PASS (five character crops, both UV sets, other-set preservation, tiling/offset, bounds)\n";
}
