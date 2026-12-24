#pragma once
#include <cstdint>
#include <vector>

namespace character_only {
struct Entry { void* object; std::uint64_t a, b; };
struct List { Entry* data; std::int32_t count; std::uint32_t padding; };
static_assert(sizeof(Entry) == 0x18 && sizeof(List) == 0x10);

// Native recording consumes these list entries synchronously, as in the
// existing monitor-category private list. Never modify native entry storage:
// sorting may mutate the selected copy, and the exact descriptor is restored.
class ScopedList {
    List& list_;
    const List saved_;
    std::vector<Entry> selected_;
public:
    template<class IsCharacter>
    ScopedList(List& list, IsCharacter is_character) : list_(list), saved_(list) {
        if (saved_.data && saved_.count > 0 && saved_.count <= 4096) {
            selected_.reserve(saved_.count);
            for (int i = 0; i < saved_.count; ++i)
                if (is_character(saved_.data[i].object)) selected_.push_back(saved_.data[i]);
        }
        list_.data = selected_.data();
        list_.count = static_cast<std::int32_t>(selected_.size());
    }
    ~ScopedList() { list_ = saved_; }
    ScopedList(const ScopedList&) = delete;
    ScopedList& operator=(const ScopedList&) = delete;
    bool empty() const { return selected_.empty(); }
};
}
