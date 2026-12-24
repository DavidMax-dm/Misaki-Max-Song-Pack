#pragma once
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>
#include <stdexcept>

namespace ft {
using Bytes = std::vector<uint8_t>;
template<class T> T get(const Bytes& b, size_t p) {
    if (p > b.size() || sizeof(T) > b.size()-p) throw std::runtime_error("Truncated FT field");
    T v; std::memcpy(&v,b.data()+p,sizeof(v)); return v;
}
template<class T> void put(Bytes& b,size_t p,T v) {
    if (p > b.size() || sizeof(T) > b.size()-p) throw std::runtime_error("Truncated FT field");
    std::memcpy(b.data()+p,&v,sizeof(v));
}
struct Node {
    std::string sig; uint32_t version=0, attrib=0x10000000;
    Bytes data; std::vector<Node> children;
    Node* child(const char* s); const Node* child(const char* s) const;
};
struct Entry { std::string name; Bytes data; };
struct Texture { uint64_t hash=0; uint32_t width=0,height=0,format=0; size_t stored=0; };
struct Key { int16_t type=1,frame=0; float value=0,left=0,right=0,random=0; };
struct Document {
    std::filesystem::path path;
    std::vector<Entry> entries; std::vector<Node> roots;
    size_t dve=0; bool dirty=false;
    std::vector<std::string> names; std::vector<Texture> textures;
    void open(const std::filesystem::path& p);
    Bytes archive() const;
    void save(const std::filesystem::path& p);
    Node& group();
};
Bytes read(const std::filesystem::path& p);
void atomic_write(const std::filesystem::path& p,const Bytes& b);
std::vector<Entry> unpack_archive(const Bytes& b);
Bytes pack_archive(const std::vector<Entry>& entries);
std::vector<Node> unpack_nodes(const Bytes& b);
Bytes pack_nodes(const std::vector<Node>& roots);
std::vector<Key> keys(const Node& curve);
void set_keys(Node& curve,std::vector<Key> keys);
float evaluate(const std::vector<Key>& k,float frame);
size_t texture_offset(const Node& p);
}
