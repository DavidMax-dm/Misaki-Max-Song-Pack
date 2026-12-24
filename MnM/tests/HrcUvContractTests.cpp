#include "../src/HrcUvAnimation/contract.hpp"
#include <iostream>
#include <cstdlib>

void require(bool value, const char* message) {
    if (!value) { std::cerr << message << '\n'; std::exit(1); }
}
int main() {
    using namespace hrcuv;
    Prefix key("objhrc.2.tex_transform.1");
    require(key.slice.begin == key.buffer.data(), "prefix begin");
    const std::string suffix = ".offsetU";
    std::memcpy(key.slice.cursor, suffix.data(), suffix.size()); key.slice.cursor += suffix.size();
    require(std::string_view(key.slice.begin, key.slice.cursor - key.slice.begin)
        == "objhrc.2.tex_transform.1.offsetU", "native prefix append contract");
    std::array<std::byte, uv_size> native{};
    const std::uint32_t id = 0x12345678;
    float matrix[16]; for (int i = 0; i < 16; ++i) matrix[i] = float(i) + 0.25f;
    std::memcpy(native.data() + 0x28, &id, 4);
    std::memcpy(native.data() + 0x300, matrix, 64);
    auto packet = packet_from_native(native.data());
    require(packet.texid == id && !std::memcmp(packet.matrix, matrix, 64), "native UV packet layout");
    TextureState state{};
    for (std::size_t i = 0; i < max_transforms; ++i) {
        state.packets[i].texid = std::uint32_t(i); state.packets[i].matrix[0] = float(i);
    }
    state.count = 2; const auto before = state;
    try {
        StateScope parent(&state); state.count = 1; state.packets[0] = packet;
        const auto parent_state = state;
        { StateScope child(&state); state.count = 0; state.packets[23].texid = 99; }
        require(!std::memcmp(&state, &parent_state, sizeof(state)), "nested state restoration");
        throw 1;
    } catch (int) {}
    require(!std::memcmp(&state, &before, sizeof(state)), "exception/unused packet restoration");
    int context = 7;
    { ContextScope<int> parent(context, 9); { ContextScope<int> child(context, 0); require(!context, "child bypass"); }
      require(context == 9, "parent context restoration"); }
    require(context == 7, "outer context restoration");
    std::cout << "HRC UV contract checks passed\n";
}
