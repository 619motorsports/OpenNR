#include "rts_custom_memory.h"

namespace nr::physics {

// rts.dll 10014B60, 97 bytes. The native result is a version category, not a Boolean.
std::uint32_t __cdecl rts_memory_windows_version_10014b60() {
    OSVERSIONINFOA version{};
    static_assert(sizeof(version) == 0x94);
    version.dwOSVersionInfoSize = 0x94;
    if (!::GetVersionExA(&version)) return 0;
    if (version.dwPlatformId == 1) return version.dwMinorVersion != 0 ? 2 : 1;
    return version.dwPlatformId == 2 ? 3 : 0;
}

// rts.dll 1000C830, 178 bytes. The native walker advances before each VirtualQuery call.
void __cdecl rts_memory_query_regions_1000c830(std::uint32_t* output, void* records,
    std::int32_t* count, std::uint32_t limit, std::int32_t capacity,
    const void* begin, const void* end) {
    auto* limit_slot = reinterpret_cast<volatile std::uint32_t*>(&limit);
    if (*limit_slot == 0) *limit_slot = 0x7fffffff;
    auto* counter = *reinterpret_cast<std::int32_t* volatile*>(&count);
    MEMORY_BASIC_INFORMATION information{};
    static_assert(sizeof(information) == 0x1c);
    if (counter != nullptr) *reinterpret_cast<volatile std::int32_t*>(counter) = 0;
    auto position = reinterpret_cast<std::uint32_t>(*reinterpret_cast<const void* volatile*>(&begin));
    const auto initial_end = reinterpret_cast<std::uint32_t>(*reinterpret_cast<const void* volatile*>(&end));
    std::uint32_t total = 0;
    if (position < initial_end) {
        auto* entries = *reinterpret_cast<void* volatile*>(&records);
        do {
            const auto previous = *reinterpret_cast<volatile std::uint32_t*>(&information.RegionSize);
            if (total >= *limit_slot) break;
            position += previous;
            if (::VirtualQuery(reinterpret_cast<void*>(position), &information, 0x1c) != 0x1c) break;
            const auto state = *reinterpret_cast<volatile std::uint32_t*>(&information.State);
            const auto span = *reinterpret_cast<volatile std::uint32_t*>(&information.RegionSize);
            if (state == 0x1000) {
                const auto protection = *reinterpret_cast<volatile std::uint32_t*>(&information.Protect);
                if (protection == 2 || protection == 4) {
                    if (counter != nullptr && entries != nullptr) {
                        const auto index = *reinterpret_cast<volatile std::int32_t*>(counter);
                        const auto maximum = *reinterpret_cast<volatile std::int32_t*>(&capacity);
                        if (index < maximum) {
                            auto* record = reinterpret_cast<volatile std::uint32_t*>(
                                reinterpret_cast<std::uint32_t>(entries) + static_cast<std::uint32_t>(index) * 8u);
                            record[0] = position;
                            record[1] = span;
                            *reinterpret_cast<volatile std::uint32_t*>(counter) = static_cast<std::uint32_t>(index) + 1;
                        }
                    }
                    total += span;
                }
            }
        } while (position < reinterpret_cast<std::uint32_t>(*reinterpret_cast<const void* volatile*>(&end)));
    }
    auto* target = *reinterpret_cast<std::uint32_t* volatile*>(&output);
    if (target != nullptr) *reinterpret_cast<volatile std::uint32_t*>(target) = total;
}

}
