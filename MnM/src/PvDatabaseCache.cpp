#include "PvDatabaseCache.hpp"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <fstream>
#include <regex>
#include <set>

namespace effect_script {
namespace {
std::atomic<std::shared_ptr<const PvDatabaseCache>> snapshot;

std::string trim(std::string value) {
    const auto first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return {};
    return value.substr(first, value.find_last_not_of(" \t\r\n") - first + 1);
}
std::filesystem::path resolve(const std::filesystem::path& root, std::string value) {
    std::replace(value.begin(), value.end(), '/', '\\');
    auto path = root / value;
    if (std::filesystem::exists(path)) return path;
    if (value.rfind("rom\\", 0) == 0) {
        auto fallback = root / value.substr(4);
        if (std::filesystem::exists(fallback)) return fallback;
    }
    return path;
}
std::string strip_comment(const std::string& line) {
    char quote = 0;
    for (size_t i = 0; i < line.size(); ++i) {
        const char c = line[i];
        if ((c == '\'' || c == '"') && (i == 0 || line[i - 1] != '\\')) {
            if (!quote) quote = c;
            else if (quote == c) quote = 0;
        } else if (c == '#' && !quote) return line.substr(0, i);
    }
    return line;
}
}

std::shared_ptr<const PvDatabaseCache> database_cache_for(
    const std::vector<std::filesystem::path>& roots) {
    auto cache = snapshot.load(std::memory_order_acquire);
    return cache && cache->roots == roots ? cache : nullptr;
}

void initialize_database_cache(const std::vector<std::filesystem::path>& roots) {
    if (database_cache_for(roots)) return;
    auto cache = std::make_shared<PvDatabaseCache>();
    cache->roots = roots;
    std::set<std::filesystem::path> files;
    const std::regex db_name(R"(.*pv_(db|field).*\.txt$)", std::regex::icase);
    for (const auto& root : roots) {
        std::error_code error;
        std::filesystem::recursive_directory_iterator it(root,
            std::filesystem::directory_options::skip_permission_denied, error), end;
        while (!error && it != end) {
            if (it->is_regular_file(error)
                && std::regex_match(it->path().filename().string(), db_name))
                files.insert(it->path());
            it.increment(error);
        }
    }
    const std::regex record(R"((^|[.\s])pv_0*(\d+)\.([^=]+?)\s*=\s*(.+?)\s*$)",
        std::regex::icase);
    const std::regex texture_key(R"(effect_texture\.(\d+))", std::regex::icase);
    const std::regex chart_key(R"(difficulty\.[^.]+\.\d+\.script_file_name)", std::regex::icase);
    const std::regex field_key(R"(field\.(\d+)\.(effect_rs_list|play_eff_list|stop_eff_list)\.(\d+))",
        std::regex::icase);
    std::map<int32_t, std::map<int32_t, FieldEffects>> fields;
    std::map<std::pair<int32_t, std::filesystem::path>, EffectScriptEntry> entries;
    for (const auto& file : files) {
        std::ifstream stream(file);
        if (!stream) continue;
        ++cache->files_read;
        const auto root = file.parent_path().filename() == "rom"
            ? file.parent_path().parent_path() : file.parent_path();
        std::string filename = file.filename().string();
        std::transform(filename.begin(), filename.end(), filename.begin(),
            [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        const bool is_db = filename.find("pv_db") != std::string::npos;
        std::string line;
        while (std::getline(stream, line)) {
            line = strip_comment(line);
            std::smatch match;
            if (!std::regex_search(line, match, record)) continue;
            const auto pv = std::stoi(match[2].str());
            auto key = trim(match[3].str());
            std::transform(key.begin(), key.end(), key.begin(),
                [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            const auto value = trim(match[4].str());
            std::smatch suffix;
            auto& metadata = cache->pvs[pv];
            if (is_db && key == "effect.script_file") {
                auto path = resolve(root, value);
                if (metadata.script.empty()) metadata.script = path;
                entries[{pv, path}] = {pv, path};
            } else if (is_db && std::regex_match(key, suffix, texture_key)) {
                const auto slot = static_cast<size_t>(std::stoul(suffix[1].str()));
                if (metadata.textures.size() <= slot) metadata.textures.resize(slot + 1);
                metadata.textures[slot] = resolve(root, value);
            } else if (is_db && std::regex_match(key, chart_key)) {
                auto path = resolve(root, value);
                if (std::filesystem::exists(path)) metadata.charts.push_back(path);
            } else if (!is_db && std::regex_match(key, suffix, field_key)) {
                const auto index = std::stoi(suffix[1].str());
                auto& field = fields[pv][index];
                field.field_index = index;
                const auto name = suffix[2].str();
                auto& list = name == "effect_rs_list" ? field.effect_rs_list
                    : name == "play_eff_list" ? field.play_eff_list : field.stop_eff_list;
                const auto slot = static_cast<size_t>(std::stoul(suffix[3].str()));
                if (list.size() <= slot) list.resize(slot + 1);
                list[slot] = value;
            }
        }
    }
    for (auto& [pv, indexed] : fields)
        for (auto& [index, field] : indexed)
            cache->pvs[pv].fields.push_back(std::move(field));
    for (auto& [pv, metadata] : cache->pvs) {
        auto& charts = metadata.charts;
        std::sort(charts.begin(), charts.end());
        charts.erase(std::unique(charts.begin(), charts.end()), charts.end());
    }
    for (auto& [key, entry] : entries) cache->entries.push_back(std::move(entry));
    snapshot.store(std::move(cache), std::memory_order_release);
}
}
