#include "../src/ScopedSssMaterialEnable.hpp"
#include <array>
#include <cstdlib>
#include <cstdio>

static void require(bool value) { if (!value) std::abort(); }
static void record_and_return(void* object) {
    ScopedSssMaterialEnable scope(object, true);
    require(static_cast<unsigned char*>(object)[1] == 1);
    return;
}
int main() {
    for (unsigned char original : {0, 1, 7}) {
        std::array<unsigned char, 0x120> object{};
        object.fill(0xAB);
        object[1] = original;
        const auto saved = object;
        {
            ScopedSssMaterialEnable outer(object.data(), true);
            require(object[1] == 1);
            { ScopedSssMaterialEnable inner(object.data(), true); }
            require(object[1] == 1);
        }
        require(object == saved);
        record_and_return(object.data());
        require(object == saved);
        { ScopedSssMaterialEnable unavailable(object.data(), false); require(object == saved); }
        require(object == saved);
    }
    { ScopedSssMaterialEnable null_object(nullptr, true); }
    std::puts("SSS material enable scope: PASS");
}
