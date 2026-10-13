#include "series_profiles.h"

#include "series_flag.h"

#include <cstring>

namespace nr2003 {
namespace core {

SeriesIntegerProfile category_profile_00c5c2ac{};

void __cdecl initialize_name_profile_0056bc30() {
    auto& value = series_state.name_profile.value;
    value.table = name_profile_table_006ef59c;
    std::memset(value.unknown_04 + 4, 0, 12);
    std::memset(value.unknown_04 + 0x18, 0, 6);
}

void __cdecl initialize_category_profile_0056bc90() {
    auto& value = category_profile_00c5c2ac.value;
    value.table = integer_profile_table_006ec710;
    std::memset(value.unknown_04 + 4, 0, 12);
    std::memset(value.unknown_04 + 0x18, 0, 6);
}

void __cdecl initialize_class_profile_0056bcf0() {
    auto& value = series_state.class_profile.value;
    value.table = integer_profile_table_006ec710;
    std::memset(value.unknown_04 + 4, 0, 12);
    std::memset(value.unknown_04 + 0x18, 0, 6);
}

}
}
