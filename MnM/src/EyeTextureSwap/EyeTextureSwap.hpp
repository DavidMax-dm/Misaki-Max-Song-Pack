#pragma once
#include <cstdint>
namespace eye_texture_swap {
void initialize();
void post_initialize();
void on_pv_state(int pv, std::int64_t song_time_ns, bool playing);
void on_frame();
}
