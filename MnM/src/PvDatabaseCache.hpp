#pragma once

#include "EffectScript.hpp"
#include <map>
#include <memory>

namespace effect_script {
struct CachedPvMetadata {
    std::filesystem::path script;
    std::vector<std::filesystem::path> textures;
    std::vector<std::filesystem::path> charts;
    std::vector<FieldEffects> fields;
};
struct PvDatabaseCache {
    std::vector<std::filesystem::path> roots;
    std::map<int32_t, CachedPvMetadata> pvs;
    std::vector<EffectScriptEntry> entries;
    size_t files_read = 0;
};

// Publish a complete immutable snapshot before installing gameplay hooks.
void initialize_database_cache(const std::vector<std::filesystem::path>& roots);
std::shared_ptr<const PvDatabaseCache> database_cache_for(
    const std::vector<std::filesystem::path>& roots);
}
