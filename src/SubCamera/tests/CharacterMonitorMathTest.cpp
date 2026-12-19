#include "../src/CharacterMonitorMath.hpp"
#include <cassert>
#include <cmath>
#include <cstdio>

int main() {
    const auto close = [](float a, float b) { return std::fabs(a - b) < 1e-5f; };
    assert(character_monitor::horizontal_offset(2, 0, 1) == 0);
    for (std::size_t n = 1; n <= 6; ++n) {
        float sum = 0;
        for (std::size_t i = 0; i < n; ++i) {
            const float x = character_monitor::horizontal_offset(2, i, n);
            sum += x;
            if (i) assert(close(x - character_monitor::horizontal_offset(2, i-1, n), 2));
        }
        assert(close(sum, 0));
        for (float near_clip : {0.01f, 0.1f, 1.0f}) {
            const auto p = character_monitor::projection(2.0f*n, 2, near_clip, 6000);
            assert(close(p[0] * n, 1));
            assert(close(p[5], 1));
            assert(close(-near_clip*p[10] + p[11], 1));
            assert(close(-6000*p[10] + p[11], 0));
            assert(p[14] == 0 && p[15] == 1);
        }
    }
    std::puts("CharacterMonitorMath: PASS (1..6 characters, centering, spacing, ortho bounds, reverse-Z clip endpoints)");
}
