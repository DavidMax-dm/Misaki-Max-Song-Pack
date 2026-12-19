#include "../src/MonitorBackground.hpp"
#include "../src/CharacterMonitorMath.hpp"
#include <cassert>
#include <cstdio>
int main(int argc, char** argv) {
    using namespace character_monitor;
    BackgroundImage image{2,2,{255,0,0,255, 0,255,0,255, 0,0,255,255, 255,255,255,255}};
    assert(bake_background(image,2,2,1,1,0,0) == image.rgba);
    assert(bake_background(image,2,2,1,1,1,-1) == image.rgba);
    const auto shift = bake_background(image,2,2,1,1,.5f,0);
    assert(shift[0]==0 && shift[1]==255 && shift[4]==255 && shift[5]==0);
    assert(bake_background({},2,2,1,1,0,0).empty());
    for (int count = 1; count <= 6; ++count)
        for (int id = 0; id < count; ++id) {
            const auto uv = character_uv_transform(id,count,1,1,0,0);
            assert(std::abs(uv[3] - float(id)/count) < 1e-6f);
            assert(std::abs(uv[0] - 1.0f/count) < 1e-6f);
            const auto crop = character_uv_transform(id,count,.5f,1,.25f,0);
            assert(std::abs(crop[3] - (id+.25f)/count) < 1e-6f);
        }
    if (argc == 2) {
        BackgroundImage decoded;
        assert(SUCCEEDED(read_background(std::filesystem::u8path(argv[1]),decoded)));
        assert(decoded.width && decoded.height && !decoded.rgba.empty());
        std::printf("WIC background: %ux%u RGBA\n",decoded.width,decoded.height);
    }
    std::puts("MonitorBackground: PASS (RGBA, repeat, offset, bilinear, 1..6 slots, local crop)");
}
