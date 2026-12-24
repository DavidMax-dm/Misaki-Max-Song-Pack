#pragma once
#include "document.hpp"
namespace ft {
struct ImportedTexture { uint32_t width=0,height=0,format=2; Bytes txp; };
ImportedTexture import_image(const std::filesystem::path& p);
void import_texture(Document& document,const ImportedTexture& image,int replace,uint64_t new_hash);
}
