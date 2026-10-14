#include "rts_profile_construction.h"
#include <array>
#include <cassert>

namespace nr::physics {

void check_rts_profile_default_constructor() {
    struct GuardedProfile {
        unsigned char before[8];
        nr2003::core::SeriesProfileValue value;
        unsigned char after[8];
    } guarded;
    static_assert(sizeof(GuardedProfile) == 50);
    static_assert(offsetof(GuardedProfile, value) == 8);
    static_assert(offsetof(GuardedProfile, after) == 42);
    std::array<unsigned char, sizeof(GuardedProfile)> original;
    auto* bytes = reinterpret_cast<unsigned char*>(&guarded);
    for (std::size_t index = 0; index < original.size(); ++index) {
        bytes[index] = original[index] = static_cast<unsigned char>(index * 37 + 19);
    }
    auto* value = &guarded.value;
    assert(rts_ProfileValue_default_construct(value, nullptr) == value);
    assert(value->table == reinterpret_cast<void**>(const_cast<std::uint32_t*>(rts_profile_value_table_100251e8)));
    for (std::size_t index = 0; index < original.size(); ++index) {
        if (index < 8 || index >= 42) {
            assert(bytes[index] == original[index]);
            continue;
        }
        const auto field = index - 8;
        if ((field >= 0x08 && field < 0x14) || field >= 0x1c) assert(bytes[index] == 0);
        else if (field >= 0x04) assert(bytes[index] == original[index]);
    }
}

}
