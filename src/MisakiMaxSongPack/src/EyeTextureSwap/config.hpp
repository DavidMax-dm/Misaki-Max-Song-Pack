#pragma once
#include <filesystem>
#include <map>
#include <string>
#include <vector>
namespace eye {
using Key=std::pair<int,int>;
struct Rule {std::filesystem::path left,right;};
using Rules=std::map<Key,Rule>;
int side(const std::string& name);
std::vector<std::filesystem::path> data_roots(const std::filesystem::path& game);
Rules read_rules(const std::vector<std::filesystem::path>& roots);
void read_db(const std::filesystem::path& file,const std::filesystem::path& root,Rules& rules);
}
