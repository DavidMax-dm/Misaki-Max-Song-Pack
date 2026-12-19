#include "../src/MonitorDatabase.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    std::ifstream input(argv[1]);
    if (!input) return 3;
    const auto cameras = monitor_db::parse(input);
    auto require = [](bool condition) {
        if (!condition) throw std::runtime_error("PV964 validation failed");
    };
    require(cameras.size() == 1);
    const auto& c = cameras.front();
    require(c.pv == 964 && c.ordinary_root1 && !c.static_camera);
    require(c.enabled && c.db_activation && monitor_db::enabled(&c, false));
    require(!c.orthographic && !c.character_uv && c.background.empty());
    require(c.width == 1536 && c.height == 768 && c.set_id == 7072);
    require(c.set_name == "STGPV70227" && c.texture_slot == 0);
    require(c.texture_id == 1005665 && c.texture_name == "F_SEKAI_STGPV70227_RENDER");
    require(c.bindings.size() == 2);
    for (int i = 0; i < 2; ++i) {
        const auto& b = c.bindings[i];
        const auto suffix = i == 0 ? "02" : "03";
        require(b.object_id == i + 1);
        require(b.object_name == std::string("STGPV70227_N_") + suffix);
        require(b.mesh_name == std::string("stage_model_N_") + suffix);
        require(b.tiling_x == 1 && b.tiling_y == 1 && b.offset_x == 0 && b.offset_y == 0);
    }
    std::cout << "PV964 native MonitorDatabase parser: PASS (2 bindings)\n";
}
