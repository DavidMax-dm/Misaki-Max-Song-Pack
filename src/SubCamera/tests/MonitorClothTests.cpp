#include "../src/MonitorClothVisibility.hpp"
#include <cstdio>
#include <thread>
int main() {
    using namespace monitor_cloth;
    if (selected(-1,5,-1) || selected(5,5,-1) || selected(2,5,1)
        || !selected(4,5,-1) || !selected(1,5,1)) return 1;
    for (int native = 0; native <= 2; ++native) {
        Scope outer(true);
        { Scope unrelated(false); if (object_result(0)) return 2; }
        int worker = -1;
        std::thread([&] { worker = object_result(0); }).join();
        if (worker || object_result(native) != (native ? native : 2)) return 3;
        if (object_result(0)) return 4;
    }
    { Scope noCall(true); }
    if (object_result(0)) return 5;
    std::puts("Monitor cloth owner/filter, first test only, nesting, TLS and reset PASS");
}
