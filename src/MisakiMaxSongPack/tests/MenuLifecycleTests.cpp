#include "EffectScript.hpp"
#include "PvDatabaseCache.hpp"
#include "FogPvSession.hpp"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
#include <stdexcept>

namespace fs = std::filesystem;
using namespace effect_script;
void require(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}
void text(const fs::path& path, const char* value) { std::ofstream(path) << value; }

int main(int argc, char** argv) {
    try {
        using fog_depth_height_fix::FogPvSession;
        FogPvSession fog;
        constexpr uintptr_t owner = 0x10000;
        require(fog.active_pv() == -1, "menu starts with fog disabled");
        for (int pv : {942, 70211}) {
            // Both modes use this native primary DSC load completion.
            fog.loaded(owner, owner + 0xc8, pv, true);
            require(fog.active_pv() == pv, "allowed PV load enables fog");
            fog.dsc_state(owner, owner + 0xc8, true);
            require(fog.active_pv() == pv, "pause/unchanged DSC state retains fog");
            fog.dsc_state(owner, owner + 0x1000, false);
            require(fog.active_pv() == pv, "performer END cannot stop primary PV");
            fog.dsc_state(owner, owner + 0xc8, false);
            require(fog.active_pv() == -1, "primary END disables fog");
            fog.native_frame(owner, owner + 0xc8, pv, true, true, false);
            require(fog.active_pv() == pv, "native same-owner retry re-enables fog without file load");
            fog.finished(owner);
            fog.native_frame(owner, owner + 0xc8, pv, true, true, true);
            require(fog.active_pv() == -1, "ending DSC cannot re-enable fog during fadeout");
            fog.native_frame(owner, owner + 0xc8, pv, true, false, false);
            require(fog.active_pv() == -1, "inactive owner cannot re-enable fog in menu");
            fog.loaded(owner, owner + 0xc8, pv, true);
            fog.finished(owner);
            require(fog.active_pv() == -1, "exit/unload disables same-PV fog");
        }
        fog.loaded(owner, owner + 0xc8, 942, true);
        fog.loaded(owner + 0x10000, owner + 0x100c8, 70211, true);
        fog.finished(owner);
        require(fog.active_pv() == 70211, "old owner cleanup cannot stop new PV");
        for (int pv : {-1, 0, 1, 70212, 948}) {
            fog.loaded(owner, owner + 0xc8, pv, true);
            require(fog.active_pv() == -1, "other PVs never enable fog");
        }
        fog.loaded(owner, owner + 0xc8, 942, false);
        require(fog.active_pv() == -1, "nonplaying load cannot enable fog");

        auto root = fs::temp_directory_path() / ("misaki_db_snapshot_"
            + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
        fs::create_directories(root / "rom");
        text(root / "rom/chart.dsc", "fixture");
        text(root / "rom/mod_pv_db.txt",
            "pv_00942.effect.script_file=rom/effect.dsc\n"
            "pv_942.effect_texture.2=rom/missing.png\n"
            "pv_942.difficulty.hard.0.script_file_name=rom/chart.dsc\n"
            "pv_942.difficulty.extreme.0.script_file_name=rom/chart.dsc\n"
            "pv_70211.effect.script_file=rom/other.dsc # comment\n"
            "pv_70211.effect_texture.0=rom/mask.png\n");
        text(root / "rom/mod_pv_field.txt",
            "pv_942.field.2.effect_rs_list.0=particles\n"
            "pv_942.field.2.play_eff_list.1=burst\n"
            "pv_942.field.2.stop_eff_list.3=stop\n");
        const std::vector<fs::path> roots{root};
        auto entries = find_effect_script_entries(roots);
        auto script = find_script_file_from_pv_db(roots, 942);
        auto textures = find_effect_textures_from_pv_db(roots, 942);
        auto charts = find_chart_script_files_from_pv_db(roots, 942);
        auto fields = load_field_effects(roots, 942);
        initialize_database_cache(roots);
        auto cache = database_cache_for(roots);
        require(cache && cache->files_read == 2, "one startup read per DB file");
        require(find_effect_script_entries(roots).size() == entries.size(), "entry enumeration preserved");
        require(find_script_file_from_pv_db(roots, 942) == script, "script precedence preserved");
        require(find_effect_textures_from_pv_db(roots, 942) == textures, "sparse missing-texture paths preserved");
        require(find_chart_script_files_from_pv_db(roots, 942) == charts, "chart dedup preserved");
        const auto cached_fields = load_field_effects(roots, 942);
        require(cached_fields.size() == fields.size()
            && cached_fields[0].field_index == fields[0].field_index
            && cached_fields[0].effect_rs_list == fields[0].effect_rs_list
            && cached_fields[0].play_eff_list == fields[0].play_eff_list
            && cached_fields[0].stop_eff_list == fields[0].stop_eff_list, "field lists preserved");
        fs::remove(root / "rom/mod_pv_db.txt");
        fs::remove(root / "rom/mod_pv_field.txt");
        initialize_database_cache(roots);
        require(database_cache_for(roots) == cache, "startup snapshot is not rebuilt");
        require(find_script_file_from_pv_db(roots, 942) == script
            && find_effect_textures_from_pv_db(roots, 942) == textures
            && find_chart_script_files_from_pv_db(roots, 942) == charts
            && load_field_effects(roots, 942)[0].play_eff_list == fields[0].play_eff_list,
            "PV changes work even with both DB files removed after startup");
        require(find_script_file_from_pv_db(roots, 99999).empty()
            && find_effect_textures_from_pv_db(roots, -1).empty(),
            "unknown/invalid PV is an in-memory miss");
        fs::remove_all(root);
        if (argc > 1) {
            const std::vector<fs::path> real_roots{fs::path(argv[1])};
            struct Before { int pv; fs::path script; std::vector<fs::path> textures, charts; std::vector<FieldEffects> fields; };
            std::vector<Before> before;
            std::set<int> ids{942, 70211, 948, 70192, 999999};
            for (const auto& entry : find_effect_script_entries(real_roots)) ids.insert(entry.pv_id);
            for (int pv : ids)
                before.push_back({pv, find_script_file_from_pv_db(real_roots, pv),
                    find_effect_textures_from_pv_db(real_roots, pv),
                    find_chart_script_files_from_pv_db(real_roots, pv), load_field_effects(real_roots, pv)});
            auto start = std::chrono::steady_clock::now();
            initialize_database_cache(real_roots);
            auto indexed = database_cache_for(real_roots);
            std::cout << "startup_ms=" << std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now()-start).count()
                << " files=" << indexed->files_read << " pvs=" << indexed->pvs.size() << '\n';
            for (const auto& expected : before) {
                require(find_script_file_from_pv_db(real_roots, expected.pv) == expected.script, "real script matches old reader");
                require(find_effect_textures_from_pv_db(real_roots, expected.pv) == expected.textures, "real textures match old reader");
                require(find_chart_script_files_from_pv_db(real_roots, expected.pv) == expected.charts, "real charts match old reader");
                const auto actual = load_field_effects(real_roots, expected.pv);
                require(actual.size() == expected.fields.size(), "real fields count matches old reader");
                for (size_t i = 0; i < actual.size(); ++i)
                    require(actual[i].field_index == expected.fields[i].field_index
                        && actual[i].effect_rs_list == expected.fields[i].effect_rs_list
                        && actual[i].play_eff_list == expected.fields[i].play_eff_list
                        && actual[i].stop_eff_list == expected.fields[i].stop_eff_list,
                        "real field content matches old reader");
            }
            std::cout << "real_PV_comparisons=" << before.size() << '\n';
        }
        std::cout << "Menu lifecycle and DB snapshot tests passed\n";
        return 0;
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
