#pragma once
#include <d3d11.h>
#include <filesystem>
#include <span>
#include <string>
#include <unordered_set>
#include <vector>
namespace stage_scope {
std::unordered_set<std::string> parse_ft_database(std::span<const unsigned char> bytes);
void initialize();
bool material_enabled();
bool character_enabled();
void register_shader(ID3D11DeviceChild* native,ID3D11DeviceChild* replacement,bool vertex);
void hook_context(ID3D11Device* device);
bool replacement_available();
void set_validation_stages(std::unordered_set<std::string> own,std::unordered_set<std::string> external);
void set_validation_stage(const char* name);
unsigned database_read_count();
}
