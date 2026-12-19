#include "../src/SubCameraSession.hpp"
#include <array>
#include <cassert>
#include <iostream>
int main() {
    sub_camera_session::Timeline clock;
    assert(clock.observe(950,0));
    assert(!clock.observe(950,0)); // Paused/repeated observation, no reset.
    assert(!clock.observe(950,1000000000));
    assert(!clock.observe(950,1000000000));
    assert(clock.observe(950,0)); // Same PV retry/rewind.
    assert(!clock.observe(950,500000000));
    assert(clock.observe(-1,0)); // Exit/invalid PV.
    assert(!clock.observe(-1,0));
    assert(clock.observe(942,0)); // New PV.
    assert(!clock.observe(942,100));
    assert(clock.observe(950,100)); // New PV, even equal clock.
    std::array<std::uintptr_t,15> slots{};
    slots[3]=123;
    assert(sub_camera_session::registered(123,slots.data(),slots.size()));
    assert(!sub_camera_session::registered(0,slots.data(),slots.size()));
    assert(!sub_camera_session::registered(456,slots.data(),slots.size()));
    slots[3]=0; // Unloaded texture address must not be dereferenced.
    assert(!sub_camera_session::registered(123,slots.data(),slots.size()));
    assert(sub_camera_session::owns_alias(456,456));
    assert(!sub_camera_session::owns_alias(789,456)); // Native replacement wins.
    assert(!sub_camera_session::owns_alias(0,0));
    std::cout << "SubCameraSession: PASS (PV changes, retry, rewind, exit, pause, live registration, alias ownership)\n";
}
