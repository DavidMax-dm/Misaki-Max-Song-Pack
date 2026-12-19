#include "../src/Root1SssParameters.hpp"
#include <cstdio>
#include <cstdlib>
#include <limits>

using namespace root1_sss;
static void require(bool b) { if (!b) std::abort(); }
static bool near(float a, float b) { return std::abs(a - b) < 0.000002f; }
static int restored;
static std::array<float, 4> restored_strength;
static void __fastcall restore_batch(void* ctx, const void* values) {
    require(ctx == reinterpret_cast<void*>(123));
    ++restored;
    std::memcpy(restored_strength.data(), values, sizeof(restored_strength));
}
static void return_early(std::array<std::byte, 0x78>& helper, const Parameters& p) {
    ScopedParameters scope(helper.data(), &p, reinterpret_cast<void*>(123), restore_batch);
    return;
}
int main() {
    const std::array<Anchor, 2> none{};
    Parameters close{}, far{}, unchanged{}, upper{}, lower{};
    require(calculate({0,0,2}, {}, 36, none, close));
    require(calculate({0,0,19}, {}, 36, none, far));
    const float expected = 1 / (std::tan(36 * 0.008726646192371845f) * 5 * 19);
    require(near(far.inverse_scale, expected));
    require(near(far.strength[0], (expected - .02f) * 4.8f));
    require(near(close.strength[0], .6f));
    require(far.strength[0] < close.strength[0]);
    // Recalculating a distant main view cannot affect the fixed Root1 view.
    require(calculate({0,0,2}, {}, 36, none, unchanged));
    require(unchanged.inverse_scale == close.inverse_scale && unchanged.strength == close.strength);
    require(calculate({}, {}, 1, none, upper));
    require(upper.inverse_scale == 4 && near(upper.strength[0], .6f));
    require(calculate({0,0,100000}, {}, 179, none, lower));
    require(lower.inverse_scale == .01f && lower.strength[0] == 0);
    std::array<Anchor, 2> actors{{{{0,0,1},true},{{0,0,18},true}}};
    Parameters anchored{};
    require(calculate({0,0,19}, {}, 36, actors, anchored));
    require(near(anchored.inverse_scale, 1 / (std::tan(36 * 0.008726646192371845f) * 5)));
    actors[1].visible = false;
    require(calculate({0,0,19}, {}, 36, actors, anchored));
    require(anchored.inverse_scale == far.inverse_scale); // anchor within 1.25: retain interest
    require(!calculate({}, {}, 0, none, unchanged));
    require(!calculate({}, {}, 180, none, unchanged));
    require(!calculate({std::numeric_limits<float>::quiet_NaN(),0,0}, {}, 36, none, unchanged));
    std::array<std::byte, 0x78> helper;
    helper.fill(std::byte{0xA5});
    const Parameters original{.075f, {.23f, .12f, .34f, .56f}};
    std::memcpy(helper.data()+0x60, &original.inverse_scale, 4);
    std::memcpy(helper.data()+0x64, original.strength.data(), 16);
    const auto before = helper;
    {
        ScopedParameters scope(helper.data(), &close, reinterpret_cast<void*>(123), restore_batch);
        float radius{};std::memcpy(&radius, helper.data()+0x60, 4);
        require(radius == close.inverse_scale);
        require(std::memcmp(helper.data()+0x64, close.strength.data(), 16) == 0);
        require(std::memcmp(helper.data(), before.data(), 0x60) == 0);
        require(std::memcmp(helper.data()+0x74, before.data()+0x74, 4) == 0);
        scope.restore();scope.restore();
        require(restored == 1 && helper == before);
    }
    require(restored == 1 && restored_strength == original.strength);
    return_early(helper, close);
    require(restored == 2 && helper == before);
    { ScopedParameters unavailable(helper.data(), nullptr, nullptr, nullptr); }
    { ScopedParameters null_helper(nullptr, &close, nullptr, nullptr); }
    require(helper == before && restored == 2);
    std::puts("Independent SSS: distance/FOV/anchors, isolation, scalar ownership and restoration PASS");
}
