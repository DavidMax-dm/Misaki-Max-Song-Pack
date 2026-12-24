#include "../src/EyeTextureSwap/EyeTextureSwap.cpp"
#include <iostream>
namespace { int forwarded = 0;
void __fastcall forward(std::uint32_t, const void*, const void*, float,
    const void*, const void*, const void*) { ++forwarded; }
}
int main() {
    using namespace eye_texture_swap;
    // Exercise the integrated module without installing any native game hooks.
    initialized = false;
    on_pv_state(961, 0, true);
    if (activePv != -1) return 1;
    initialized = true;
    timelines.emplace(961, eye::Timeline::parse(
        {0x15122517, 1, 0, 182, 0, 1, 100000, 182, 1, 0}));
    on_pv_state(961, 999990000LL, true);
    if (activePv != 961 || swapEnabled) return 2;
    on_pv_state(961, 1000000000LL, true);
    if (!swapEnabled) return 3;
    on_pv_state(961, 0, true);
    if (swapEnabled) return 4;
    originalSubmit = forward;
    performer = 5;
    rules[{961,5}] = {};
    // Disabled timeline must forward the untouched call without native reads.
    submit(0,nullptr,nullptr,1.f,nullptr,nullptr,nullptr);
    if (forwarded != 1) return 5;
    on_pv_state(961, 0, false);
    if (activePv != -1 || !swapEnabled) return 6;
    on_pv_state(962, 0, true);
    if (activePv != 962 || !swapEnabled) return 7;
    // The first active draw after a stale controller cannot read game memory.
    rules[{962,5}] = {};
    lastCtrl = GetTickCount64() - 501;
    submit(0,nullptr,nullptr,1.f,nullptr,nullptr,nullptr);
    if (forwarded != 2) return 8;
    std::cout << "PASS: integrated PV state, ns/tick conversion, rewind, inactive/default and native forwarding\n";
}
