#include "../src/MonitorDatabase.hpp"
#include "../src/CharacterMonitorMath.hpp"
#include <cassert>
#include <fstream>
#include <sstream>
#include <cstdio>

void rejects(const std::string& text) {
    std::istringstream input(text);
    bool rejected{};
    try { (void)monitor_db::parse(input); }
    catch (const std::runtime_error&) { rejected = true; }
    assert(rejected);
}
std::string changed(std::string input, const std::string& old, const std::string& replacement) {
    const auto position = input.find(old); assert(position != std::string::npos);
    input.replace(position, old.size(), replacement); return input;
}
int main(int argc, char** argv) {
    assert(argc == 2 || argc == 3);
    int expected_pv = 70224;
    if (argc == 3) {
        const std::string id(argv[2]);
        const auto parsed = std::from_chars(id.data(), id.data() + id.size(), expected_pv);
        assert(parsed.ec == std::errc{} && parsed.ptr == id.data() + id.size());
    }
    std::ifstream file(argv[1]); assert(file);
    const std::string source((std::istreambuf_iterator<char>(file)), {});
    assert(source.find('#') == std::string::npos);
    std::istringstream input(source);
    const auto database = monitor_db::parse(input);
    assert(database.size() == 1);
    const auto& camera = database[0];
    assert(camera.pv == expected_pv && camera.set_id == 7062);
    assert(camera.width == 3072 && camera.height == 1536 && camera.count == 5);
    assert(camera.orthographic && camera.texture_id == 1005490 && camera.texture_slot == 0);
    assert(camera.enabled && camera.db_activation && camera.static_camera);
    assert(camera.eye_x == 0 && camera.interest_z == -1 && camera.up_y == 1);
    assert(camera.fov_degrees == 36 && camera.roll_degrees == 0);
    assert(monitor_db::enabled(&camera, false) && monitor_db::enabled(&camera, true));
    auto disabled = camera; disabled.enabled = false;
    assert(!monitor_db::enabled(&disabled, true) && !monitor_db::enabled(&disabled, false));
    auto dsc = camera; dsc.db_activation = false;
    assert(!monitor_db::enabled(&dsc, false) && monitor_db::enabled(&dsc, true));
    assert(!monitor_db::enabled(nullptr, false) && monitor_db::enabled(nullptr, true));
    assert(camera.background == "rom/script_effect/pv_70224/tex_moni_anime_01.png");
    assert(camera.bindings.size() == 12 && camera.character_uv);
    constexpr int expected[]{0, 2, 4, 1, 3, 0};
    for (int i = 0; i < 12; ++i) {
        const auto& b = camera.bindings[i];
        assert(b.object_id == i / 6);
        if (expected_pv == 70224) assert(b.character == expected[i % 6]);
        assert(b.character == camera.bindings[i % 6].character);
        assert(b.offset_x == 0 && b.tiling_x == 1);
        const auto uv = character_monitor::character_uv_transform(b.character, camera.count,
            b.tiling_x, b.tiling_y, b.offset_x, b.offset_y);
        for (float u : {0.0f, 0.15f, 0.25f, 0.75f, 0.85f, 1.0f}) {
            assert(std::abs((uv[0]*u + uv[3]) - (u+b.character)/5.0f) < 0.00001f);
            assert(uv[5] == 1 && uv[7] == 0);
        }
    }
    // P3 absent does not move P4/P5 into P3's region: placement uses IDs, not
    // compacted submitted-list indices; the full projection width stays 10.
    for (int id : {0, 1, 3, 4}) {
        assert(character_monitor::horizontal_offset(2, id, 5) == 2.0f*(id-2));
        const auto p = character_monitor::projection(10, 2, .1f, 100);
        assert(std::abs(p[0] - .2f) < .000001f);
    }
    rejects(""); rejects(source + "sub_camera_db.version=1\n");
    rejects(changed(source, "character_count=5", "character_count=7"));
    rejects(changed(source, "object_set_id=7062", "object_set_id=-1"));
    rejects(changed(source, "monitor.0.character=" + std::to_string(camera.bindings[0].character),
        "monitor.0.character=5"));
    rejects(changed(source, "monitor.0.camera=0", "monitor.0.camera=1"));
    rejects(changed(source, "bound_x=2", "bound_x=nan"));
    rejects(changed(source, "bound_x=2", "bound_x=0"));
    rejects(changed(source, "width=3072", "width=10000000"));
    rejects(changed(source, "width=3072", "width=3072junk"));
    rejects(changed(source, "rom/script_effect/pv_70224", "rom/../outside"));
    rejects(changed(source, "monitor.1.mesh_name=sub_monitor_01", "monitor.1.mesh_name=main_monitor_01"));
    rejects(changed(source, "character_slot_policy=fixed", "character_slot_policy=compact"));
    rejects(changed(source, "activation=db", "activation=bad"));
    rejects(changed(source, "uv_space=character", "uv_space=bad"));
    std::istringstream atlas_uv(changed(source, "uv_space=character", "uv_space=atlas"));
    assert(!monitor_db::parse(atlas_uv)[0].character_uv);
    rejects(changed(source, "static_camera.interest.z=-1", "static_camera.interest.z=0"));
    rejects(changed(source, "static_camera.up.y=1", "static_camera.up.y=0"));
    rejects(changed(source, "static_camera.fov_degrees=36", "static_camera.fov_degrees=180"));
    rejects(changed(source, "static_camera.eye.x=0", "static_camera.eye.x=nan"));
    std::istringstream old_mode(changed(changed(source, "activation=db", "activation=dsc"),
        "static_camera.enabled=1", "static_camera.enabled=0"));
    const auto old_camera = monitor_db::parse(old_mode)[0];
    assert(!old_camera.db_activation && !old_camera.static_camera);
    std::string legacy_source = source;
    std::istringstream legacy_lines(source);
    legacy_source.clear();
    for (std::string line; std::getline(legacy_lines, line);)
        if (line.find(".static_camera.") == std::string::npos
            && line.find(".activation=") == std::string::npos
            && line.find(".enabled=") == std::string::npos) legacy_source += line + "\n";
    std::istringstream legacy(legacy_source);
    const auto legacy_camera = monitor_db::parse(legacy)[0];
    assert(legacy_camera.enabled && !legacy_camera.static_camera && !legacy_camera.db_activation);
    std::istringstream perspective(changed(source, "orthographic=1", "orthographic=0"));
    assert(!monitor_db::parse(perspective)[0].orthographic);
    std::puts("MonitorDatabase: PASS (12 bindings, 72 UV samples, fixed slots, static camera basis, DB/DSC activation, legacy defaults, rejection)");
}
