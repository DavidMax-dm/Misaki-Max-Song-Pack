#include "../src/MonitorSceneSampling.hpp"
#include <cassert>
#include <cstdio>

int main() {
    using character_monitor::ScopedSceneSamplingSize;
    std::array<std::byte, 0x700> data{};
    const std::array<float, 4> main_size{
        1.0f / 2560, 1.0f / 1440, 0.25f, 0.75f};
    std::memcpy(data.data() + ScopedSceneSamplingSize::kFramebufferSizeOffset,
        main_size.data(), sizeof(main_size));
    const std::uint32_t initial_flags = 0x400;
    std::memcpy(data.data(), &initial_flags, sizeof(initial_flags));
    for (const auto width : {1536U, 3072U}) {
        {
            ScopedSceneSamplingSize scope(data.data(), width, width / 2);
            std::array<float, 4> current{};
            std::memcpy(current.data(), data.data() +
                ScopedSceneSamplingSize::kFramebufferSizeOffset, sizeof(current));
            assert(current[0] == 1.0f / width && current[1] == 2.0f / width);
            assert(current[2] == current[0] && current[3] == current[1]);
            std::uint32_t flags{};
            std::memcpy(&flags, data.data(), sizeof(flags));
            assert(flags == 0x402);
            flags |= 0x800; // Dirty state added by draws must survive restoration.
            std::memcpy(data.data(), &flags, sizeof(flags));
        }
        assert(std::memcmp(data.data() + ScopedSceneSamplingSize::kFramebufferSizeOffset,
            main_size.data(), sizeof(main_size)) == 0);
        std::uint32_t flags{};
        std::memcpy(&flags, data.data(), sizeof(flags));
        assert(flags == 0xC02);
        std::memcpy(data.data(), &initial_flags, sizeof(initial_flags));
    }
    auto early_return = [&] {
        ScopedSceneSamplingSize scope(data.data(), 3072, 1536);
        return;
    };
    early_return();
    assert(std::memcmp(data.data() + ScopedSceneSamplingSize::kFramebufferSizeOffset,
        main_size.data(), sizeof(main_size)) == 0);
    { ScopedSceneSamplingSize disabled(nullptr, 3072, 1536); }
    std::puts("MonitorSceneSampling: PASS (1536/3072 atlas, exact restore, dirty bits, early return, disabled)");
}
