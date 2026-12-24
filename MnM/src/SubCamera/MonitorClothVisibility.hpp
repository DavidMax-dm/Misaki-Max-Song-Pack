#pragma once

namespace monitor_cloth {
inline bool selected(int owner, int count, int filter) {
    return owner >= 0 && owner < count && (filter < 0 || filter == owner);
}

// B230 checks its temporary object before C580 tests individual meshes.
// Even a successful first check consumes the override.
inline thread_local bool pending{};
struct Scope {
    bool saved = pending;
    explicit Scope(bool active) { pending = active; }
    ~Scope() { pending = saved; }
};
inline int object_result(int native) {
    if (!pending) return native;
    pending = false;
    return native == 0 ? 2 : native;
}
}
