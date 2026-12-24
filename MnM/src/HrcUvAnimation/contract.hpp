#pragma once
#include <array>
#include <cstdint>
#include <cstring>
#include <string_view>
#include <stdexcept>

namespace hrcuv {
constexpr std::size_t uv_size = 0x370;
constexpr std::size_t hrc_size = 0x178;
constexpr std::size_t max_transforms = 24;
// 14045ACB0 copies 0x44 bytes; its clear branch writes texid at +0x4CC.
// The matrix is unaligned at +4, matching ReDIVA texture_transform_struct.
struct Packet { std::uint32_t texid; float matrix[16]; };
static_assert(sizeof(Packet) == 0x44);
static_assert(offsetof(Packet, matrix) == 4);
struct TextureState { std::uint32_t count; Packet packets[max_transforms]; };
static_assert(sizeof(TextureState) == 4 + 0x44 * max_transforms);

// Native prefix builder: begin, current write cursor, buffer end.
struct Slice { char* begin; char* cursor; char* end; };
static_assert(sizeof(Slice) == 24);
struct Prefix {
    std::array<char, 512> buffer{};
    Slice slice{};
    explicit Prefix(std::string_view text) {
        if (text.size() >= buffer.size() - 64) throw std::length_error("A3DA prefix");
        std::memcpy(buffer.data(), text.data(), text.size());
        slice = {buffer.data(), buffer.data() + text.size(), buffer.data() + buffer.size()};
    }
    Prefix(const Prefix&) = delete;
    Prefix& operator=(const Prefix&) = delete;
};

template<class T> T read(const void* p, std::size_t offset) {
    T value; std::memcpy(&value, static_cast<const char*>(p) + offset, sizeof(value)); return value;
}
inline Packet packet_from_native(const void* uv) {
    Packet p{};
    p.texid = read<std::uint32_t>(uv, 0x28);
    std::memcpy(p.matrix, static_cast<const char*>(uv) + 0x300, sizeof(p.matrix));
    return p;
}
class StateScope {
    TextureState* target_;
    TextureState saved_;
public:
    explicit StateScope(TextureState* target) : target_(target), saved_(*target) {}
    ~StateScope() { std::memcpy(target_, &saved_, sizeof(saved_)); }
    StateScope(const StateScope&) = delete;
    StateScope& operator=(const StateScope&) = delete;
};
template<class T> class ContextScope {
    T& target_; T saved_;
public:
    ContextScope(T& target, T value) : target_(target), saved_(target) { target_ = value; }
    ~ContextScope() { target_ = saved_; }
};
}
