#pragma once
#include <filesystem>
#include <vector>
#include <cstdint>
namespace mmtex {
using Buffer = std::vector<std::uint8_t>;
// One TXP3 set ready for the native texture uploader.
Buffer load(const std::filesystem::path& file);
}
