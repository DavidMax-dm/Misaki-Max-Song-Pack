#include "../src/MonitorDatabase.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
int main(int argc, char** argv) {
    if (argc != 2) return 1;
    std::ifstream file(argv[1]);
    std::ostringstream text;
    if (!file || monitor_db::select_near(nullptr, 100.f) != .01f
        || monitor_db::select_near(nullptr, .004f) != .002f
        || monitor_db::select_near(nullptr, 0.f) != 0.f) return 2;
    for (std::string line; std::getline(file, line); )
        if (!monitor_db::trim(line.substr(0, line.find('='))).ends_with(".sub_camera.0.near_clip"))
            text << line << '\n';
    for (const char* value : {"", "0.035", "0", "-1", "nan", "inf", "0.5x", "100", "101"}) {
        std::istringstream input(text.str() + (value[0] ?
            std::string("\npv_960.sub_camera.0.near_clip=") + value +
            "\npv_950.sub_camera.0.near_clip=" + value : ""));
        int checked = 0;
        for (const auto& c : monitor_db::parse(input)) {
            bool selected = c.pv == 960 || c.pv == 950;
            checked += selected;
            if (monitor_db::select_near(&c, 100.f) !=
                (selected && std::string(value) == "0.035" ? .035f : .01f)) return 3;
        }
        if (checked != 2) return 4;
    }
    std::cout << "Near clip override, private default, invalid input and PV isolation PASS\n";
}
