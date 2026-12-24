#pragma once
#include <charconv>
#include <cmath>
#include <cstdint>
#include <istream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

namespace monitor_db {
struct Binding {
    int object_id{}, character{}, set_id{}, texture_slot{};
    std::uint32_t texture_id{};
    bool character_uv{};
    std::string object_name, mesh_name;
    float tiling_x{1}, tiling_y{1}, offset_x{}, offset_y{};
};
struct Camera {
    int pv{}, width{1536}, height{768}, count{5}, set_id{}, texture_slot{};
    std::uint32_t texture_id{};
    bool ordinary_root1{}, orthographic{true}, character_uv{};
    bool enabled{true}, db_activation{}, static_camera{}, characters_only{};
    float eye_x{}, eye_y{}, eye_z{};
    float interest_x{}, interest_y{}, interest_z{-1};
    float up_x{}, up_y{1}, up_z{}, fov_degrees{36}, roll_degrees{};
    float bound_x{2}, bound_y{2}, offset_y{}, offset_z{5};
    float near_clip{}; // Zero selects the private default.
    std::string set_name, texture_name, background;
    float bg_tiling_x{1}, bg_tiling_y{1}, bg_offset_x{}, bg_offset_y{};
    std::vector<Binding> bindings;
};
inline constexpr float default_near_clip = 0.01f;
inline float select_near(const Camera* camera, float far_clip) {
    if (!std::isfinite(far_clip) || far_clip <= 0) return 0;
    if (camera && camera->near_clip > 0 && camera->near_clip < far_clip)
        return camera->near_clip;
    return default_near_clip < far_clip ? default_near_clip : far_clip * 0.5f;
}
inline bool enabled(const Camera* camera, bool dsc_enabled) {
    return camera ? camera->enabled && (camera->db_activation || dsc_enabled) : dsc_enabled;
}
inline std::string trim(std::string text) {
    const auto start = text.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return {};
    return text.substr(start, text.find_last_not_of(" \t\r\n") - start + 1);
}
// Loaded once outside render/producer hooks. Bad input fails as one unit.
inline std::vector<Camera> parse(std::istream& input) {
    std::map<std::string, std::string> values;
    // A repeated object_set_id introduces another block with local indices.
    std::map<std::string,unsigned> groups;
    std::string line;
    std::size_t lines{};
    while (std::getline(input, line)) {
        if (++lines > 16384 || line.size() > 2048) throw std::runtime_error("DB too large");
        line = trim(line);
        if (line.empty() || line.front() == '#') continue;
        const auto separator = line.find('=');
        if (separator == std::string::npos) throw std::runtime_error("missing =");
        auto key = trim(line.substr(0, separator));
        const auto marker = key.find(".monitor.");
        if (marker != std::string::npos && key.starts_with("pv_")) {
            const auto prefix = key.substr(0,marker);
            auto& group = groups[prefix];
            if (key.ends_with(".monitor.object_set_id")) ++group;
            if (group > 1) key.insert(marker, "#" + std::to_string(group));
        }
        if (key.empty() || !values.emplace(key, trim(line.substr(separator + 1))).second)
            throw std::runtime_error("duplicate/empty key");
    }
    auto text = [&](const std::string& key) -> std::string {
        const auto found = values.find(key);
        if (found == values.end() || found->second.empty()) throw std::runtime_error("missing " + key);
        return found->second;
    };
    auto integer = [&](const std::string& key, int low, int high) {
        const auto value = text(key);
        int result{};
        const auto parsed = std::from_chars(value.data(), value.data() + value.size(), result);
        if (parsed.ec != std::errc{} || parsed.ptr != value.data() + value.size()
            || result < low || result > high) throw std::runtime_error("invalid integer " + key);
        return result;
    };
    auto number = [&](const std::string& key) {
        const auto value = text(key);
        float result{};
        const auto parsed = std::from_chars(value.data(), value.data() + value.size(), result);
        if (parsed.ec != std::errc{} || parsed.ptr != value.data() + value.size()
            || !std::isfinite(result) || std::abs(result) > 10000)
            throw std::runtime_error("invalid float " + key);
        return result;
    };
    if (integer("sub_camera_db.version", 1, 1) != 1) throw std::runtime_error("DB version");
    std::vector<Camera> output;
    const std::string suffix = ".sub_camera.length";
    for (const auto& [key, value] : values) {
        if (key.rfind("pv_", 0) != 0 || !key.ends_with(suffix)) continue;
        if (output.size() >= 128) throw std::runtime_error("too many PVs");
        const auto prefix = key.substr(0, key.size() - suffix.size());
        const auto id = prefix.substr(3);
        Camera c;
        const auto parsed = std::from_chars(id.data(), id.data() + id.size(), c.pv);
        if (parsed.ec != std::errc{} || parsed.ptr != id.data() + id.size() || c.pv < 0)
            throw std::runtime_error("invalid PV");
        integer(key, 1, 1); // V2 supports one atlas camera per PV, not multiple targets.
        const auto camera = prefix + ".sub_camera.0.";
        if (const auto it = values.find(camera + "near_clip"); it != values.end()) {
            // An invalid optional override must not disable the whole database.
            const auto& s = it->second;
            float distance{};
            const auto r = std::from_chars(s.data(), s.data() + s.size(), distance);
            if (r.ec == std::errc{} && r.ptr == s.data() + s.size()
                && std::isfinite(distance) && distance > 0)
                c.near_clip = distance;
        }
        if (values.contains(camera + "enabled")) c.enabled = integer(camera + "enabled", 0, 1) != 0;
        if (values.contains(camera + "characters_only"))
            c.characters_only = integer(camera + "characters_only", 0, 1) != 0;
        if (values.contains(camera + "activation")) {
            const auto activation = text(camera + "activation");
            if (activation != "db" && activation != "dsc") throw std::runtime_error("invalid activation");
            c.db_activation = activation == "db";
        }
        if (values.contains(camera + "static_camera.enabled"))
            c.static_camera = integer(camera + "static_camera.enabled", 0, 1) != 0;
        if (c.static_camera) {
            const auto base = camera + "static_camera.";
            c.eye_x = number(base + "eye.x"); c.eye_y = number(base + "eye.y"); c.eye_z = number(base + "eye.z");
            c.interest_x = number(base + "interest.x"); c.interest_y = number(base + "interest.y"); c.interest_z = number(base + "interest.z");
            c.up_x = number(base + "up.x"); c.up_y = number(base + "up.y"); c.up_z = number(base + "up.z");
            c.fov_degrees = number(base + "fov_degrees"); c.roll_degrees = number(base + "roll_degrees");
            const float dx = c.interest_x-c.eye_x, dy=c.interest_y-c.eye_y, dz=c.interest_z-c.eye_z;
            const float rx = dy*c.up_z-dz*c.up_y, ry=dz*c.up_x-dx*c.up_z, rz=dx*c.up_y-dy*c.up_x;
            if (dx*dx+dy*dy+dz*dz < 1e-8f || rx*rx+ry*ry+rz*rz < 1e-8f
                || c.fov_degrees <= 0 || c.fov_degrees >= 179)
                throw std::runtime_error("invalid static camera basis/FOV");
        }
        integer(camera + "root", 1, 1);
        const auto mode = text(camera + "mode");
        if (mode != "many_character" && mode != "ordinary_root1")
            throw std::runtime_error("unsupported camera mode");
        c.ordinary_root1 = mode == "ordinary_root1";
        // Ordinary scene rendering accepts either a validated static view or Root1.
        if (!c.ordinary_root1 && text(camera + "character_slot_policy") != "fixed")
            throw std::runtime_error("unsupported character slot policy");
        c.orthographic = integer(camera + "orthographic", 0, 1) != 0;
        c.width = integer(camera + "width", 16, 4096);
        c.height = integer(camera + "height", 16, 4096);
        if (c.ordinary_root1 && c.orthographic)
            throw std::runtime_error("ordinary_root1 requires perspective projection");
        if (!c.ordinary_root1) {
            c.count = integer(camera + "character_count", 1, 6);
            c.bound_x = number(camera + "bound_x"); c.bound_y = number(camera + "bound_y");
            c.offset_y = number(camera + "offset_y"); c.offset_z = number(camera + "offset_z");
            if (c.bound_x <= 0 || c.bound_y <= 0) throw std::runtime_error("invalid bounds");
            c.background = text(camera + "background.path");
            if (c.background.rfind("rom/", 0) != 0 || c.background.find("..") != std::string::npos
                || c.background.find(':') != std::string::npos || c.background.find('\\') != std::string::npos)
                throw std::runtime_error("invalid background path");
            c.bg_tiling_x = number(camera + "background.tiling.x");
            c.bg_tiling_y = number(camera + "background.tiling.y");
            c.bg_offset_x = number(camera + "background.offset.x");
            c.bg_offset_y = number(camera + "background.offset.y");
        }
        const auto groupCount = groups[prefix];
        if (!groupCount) throw std::runtime_error("missing monitor object set");
        for (unsigned group=1; group<=groupCount; ++group) {
            const auto monitor = prefix + (group==1 ? "" : "#" + std::to_string(group)) + ".monitor.";
            bool character_uv=false;
            if (values.contains(monitor + "uv_space")) {
                const auto space = text(monitor + "uv_space");
                if (space != "atlas" && space != "character")
                    throw std::runtime_error("invalid monitor UV space");
                character_uv = space == "character";
            }
            if (c.ordinary_root1 && character_uv)
                throw std::runtime_error("ordinary_root1 requires atlas UV space");
            const auto set_id = integer(monitor + "object_set_id", 0, 65534);
            const auto set_name = text(monitor + "object_set_name");
            const auto texture_slot = integer(monitor + "texture_slot", 0, 7);
            const auto texture_id = integer(monitor + "expected_texture_id", 0, 0xFFFFF);
            const auto texture_name = text(monitor + "expected_texture_name");
            const int count = integer(monitor + "length", 1, 64);
            if (group == 1) {
                c.set_id=set_id; c.set_name=set_name; c.character_uv=character_uv;
                c.texture_slot=texture_slot; c.texture_id=texture_id; c.texture_name=texture_name;
            }
            if (c.bindings.size()+count>64) throw std::runtime_error("too many monitor meshes per PV");
            for (int i = 0; i < count; ++i) {
                const auto binding = monitor + std::to_string(i) + ".";
                Binding b;
                b.set_id=set_id; b.texture_slot=texture_slot;
                b.texture_id=texture_id; b.character_uv=character_uv;
                integer(binding + "camera", 0, 0);
                b.object_id = integer(binding + "object_id", 0, 65534);
                b.object_name = text(binding + "object_name"); b.mesh_name = text(binding + "mesh_name");
                if (b.mesh_name.size() >= 64) throw std::runtime_error("mesh name too long");
                b.character = c.ordinary_root1 ? 0 : integer(binding + "character", 0, c.count - 1);
                b.tiling_x = number(binding + "tiling.x"); b.tiling_y = number(binding + "tiling.y");
                b.offset_x = number(binding + "offset.x"); b.offset_y = number(binding + "offset.y");
                for (const auto& old : c.bindings)
                    if (old.set_id == b.set_id && old.object_id == b.object_id && old.mesh_name == b.mesh_name)
                        throw std::runtime_error("duplicate binding");
                c.bindings.push_back(std::move(b));
            }
        }
        for (const auto& old : output)
            if (old.pv == c.pv) throw std::runtime_error("duplicate PV");
        output.push_back(std::move(c));
    }
    if (output.empty()) throw std::runtime_error("no camera records");
    return output;
}
}
