#pragma once
#include <string_view>

namespace rim_light_mask {
enum class MaskKind { None, Face, Oral, Eye };

inline bool contains_ascii_ci(std::string_view value, std::string_view token) {
    for (std::size_t i = 0; i + token.size() <= value.size(); ++i) {
        bool matches = true;
        for (std::size_t j = 0; j < token.size(); ++j) {
            const char c = value[i + j];
            const char lower = c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c;
            if (lower != token[j]) { matches = false; break; }
        }
        if (matches) return true;
    }
    return false;
}

inline MaskKind classify_material(std::string_view name) {
    if(contains_ascii_ci(name,"eyeball"))return MaskKind::Eye;
    // These tokens include the sp_face/sp_oral/sporal FT variants.
    if (contains_ascii_ci(name, "oral_ch")) return MaskKind::Oral;
    if (contains_ascii_ci(name, "face_ch_skin")
        || contains_ascii_ci(name, "face_ac_ch_skin")
        || contains_ascii_ci(name, "faceit_ch_skin")) return MaskKind::Face;
    return MaskKind::None;
}
}
