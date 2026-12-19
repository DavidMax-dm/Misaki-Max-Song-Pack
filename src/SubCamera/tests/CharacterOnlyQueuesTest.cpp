#include "../src/CharacterOnlyQueues.hpp"
#include "../src/MonitorDatabase.hpp"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

void require(bool condition) {
    if (!condition) throw std::runtime_error("character-only regression");
}
int main(int argc, char** argv) {
    require(argc == 2);
    std::ifstream file(argv[1]); require(bool(file));
    std::string text{std::istreambuf_iterator<char>(file), {}};
    const std::string disabled = "pv_964.sub_camera.0.characters_only=0\n";
    const auto toggle = text.find(disabled); require(toggle != std::string::npos);
    std::istringstream disabled_input(text);
    require(!monitor_db::parse(disabled_input)[0].characters_only);
    text[toggle + disabled.size() - 2] = '1';
    std::istringstream input(text);
    const auto cameras = monitor_db::parse(input);
    require(cameras.size() == 1 && cameras[0].characters_only);
    auto without = text;
    const std::string key = "pv_964.sub_camera.0.characters_only=1\n";
    const auto position = without.find(key); require(position != std::string::npos);
    without.erase(position, key.size());
    std::istringstream legacy(without);
    require(!monitor_db::parse(legacy)[0].characters_only);
    auto invalid = text; invalid[position + key.size() - 2] = '2';
    bool rejected = false;
    try { std::istringstream stream(invalid); monitor_db::parse(stream); }
    catch (const std::runtime_error&) { rejected = true; }
    require(rejected);

    int p1{}, stage{}, hair{};
    character_only::Entry entries[]{{&p1,1,2},{&stage,3,4},{&hair,5,6}};
    character_only::List list{entries,3,0x12345678};
    const auto is_character = [&](void* object) { return object == &p1 || object == &hair; };
    {
        character_only::ScopedList selected(list, is_character);
        require(list.count == 2 && list.data != entries);
        require(list.data[0].object == &p1 && list.data[1].object == &hair);
        std::swap(list.data[0], list.data[1]);
        require(entries[0].object == &p1 && entries[2].object == &hair);
    }
    require(list.data == entries && list.count == 3 && list.padding == 0x12345678);
    {
        character_only::ScopedList selected(list, [](void*) { return false; });
        require(selected.empty() && list.count == 0);
    }
    require(list.data == entries && list.count == 3);
    try {
        character_only::ScopedList selected(list, is_character);
        throw 1;
    } catch (int) {}
    require(list.data == entries && list.count == 3);
    list.count = 4097;
    {
        character_only::ScopedList selected(list, is_character);
        require(selected.empty());
    }
    require(list.count == 4097);
    std::cout << "PASS: DB default/opt-in/rejection, ownership selection, sort isolation, empty, exception restore, count guard\n";
}
