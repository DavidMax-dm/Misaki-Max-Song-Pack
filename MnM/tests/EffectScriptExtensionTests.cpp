#include "EffectScript.hpp"

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>

namespace {

void write_words(const std::filesystem::path& path,
    const std::vector<std::int32_t>& words) {
    std::ofstream stream(path, std::ios::binary);
    stream.write(reinterpret_cast<const char*>(words.data()),
        static_cast<std::streamsize>(words.size() * sizeof(std::int32_t)));
}

bool expect(bool condition, const char* message) {
    if (!condition)
        std::cerr << "FAILED: " << message << '\n';
    return condition;
}

} // namespace

int main(int argc, char** argv) {
    if (argc > 1) {
        const auto loaded = effect_script::load_file(argv[1]);
        size_t play = 0, stop = 0;
        for (const auto& event : loaded.events) {
            play += event.action == effect_script::EventAction::Play;
            stop += event.action == effect_script::EventAction::Stop;
        }
        std::cout << "events=" << loaded.events.size() << " stage=" << play
            << " stop=" << stop << " error=" << loaded.error << '\n';
        return loaded.error.empty() && play && stop ? 0 : 1;
    }
    const auto directory = std::filesystem::temp_directory_path()
        / "misaki_effect_script_extension_tests";
    std::filesystem::create_directories(directory);
    const auto valid = directory / "script_effect_subframerender.dsc";
    const auto truncated = directory / "script_effect_truncated.dsc";
    const auto combined = directory / "script_effect_combined_ft.dsc";

    // Plugin-owned FT stream: ON at 1000; same-tick OFF then ON at 2000;
    // final OFF at 3000. It must never be submitted to MM+'s native loader.
    write_words(valid, {
        0x15122517,
        1, 1000, 170, 1,
        1, 2000, 170, 0, 170, 1,
        1, 3000, 170, 0,
        0,
    });
    write_words(truncated, {0x15122517, 1, 1000, 170});

    const auto loaded = effect_script::load_file(valid);
    bool passed = expect(loaded.error.empty(), "valid extension parses")
        && expect(loaded.events.size() == 4, "all four latch events parse")
        && expect(loaded.events[1].time == 2000
            && loaded.events[1].value == 0, "same-tick OFF stays first")
        && expect(loaded.events[2].time == 2000
            && loaded.events[2].value == 1, "same-tick ON stays last");

    const auto bad = effect_script::load_file(truncated);
    passed = expect(!bad.error.empty(), "truncated 170 is rejected") && passed;

    write_words(combined, {
        0x14050921, 1, 0,
        171, 5000, 4000, 3000, 1000, 1000, 1000, 0, 0, 0, 0,
        172, 0, 3000, 2000, 1000, 0, 0, 10000,
        173, 250000, 900000,
        174, 600000, -1500, 3300,
        175, 12200, 6790,
        181, 1, 50000, 14000, 1000000, 0, 10000,
        180, 0, 0, 0,
        182, 1, // EYESWAP must remain separate and harmless.
        183, 330,
        185, 1000, // PJSK_NEAR must not interrupt native particle commands.
        184, 0, 1, 0, 5, 2000, 3000, 4000, 0, 0, -15000, 30000000, 15000000, 0, 10000, 10000, 1,
        111, 0, 1, 1, 1000, 164, 0, 1, 0,
    });
    const auto mixed = effect_script::load_file(combined);
    passed = expect(mixed.error.empty(), "FT editor header and post effects parse")
        && expect(mixed.events.size() == 2, "particle play and stop survive post effects")
        && expect(mixed.events[0].action == effect_script::EventAction::Play,
            "STAGE_EFFECT survives")
        && expect(mixed.events[1].action == effect_script::EventAction::Stop,
            "STOP_EFFECT survives") && passed;

    std::error_code ec;
    std::filesystem::remove_all(directory, ec);
    if (passed)
        std::cout << "Effect-script SUBFRAMERENDER tests passed.\n";
    return passed ? 0 : 1;
}
