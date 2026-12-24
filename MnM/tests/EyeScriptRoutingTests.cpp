#include "../src/ScriptPvDscParser.hpp"
#include <iostream>
int main() {
    for (const auto* name : {"pv_961_eyeswap.dsc", "PV_00961_EYESWAP.DSC"})
        if (!script_pv::is_eye_timeline_file(name)) return 1;
    for (const auto* name : {"pv_961.dsc", "pv_961_look.dsc", "pv_961_eyeswap_backup.dsc", "pv_961_eyeswap.txt"})
        if (script_pv::is_eye_timeline_file(name)) return 2;
    if (!script_pv::matches_pv_script_name("pv_961_eyeswap.dsc", 961)) return 3;
    std::cout << "PASS: dedicated eye tracks routed away from generic supplemental dispatcher\n";
}
