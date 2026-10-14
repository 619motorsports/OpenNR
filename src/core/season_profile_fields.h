#pragma once

#include "series_profiles.h"
#include <cstring>

namespace nr2003::core {

inline void initialize_profile_fields(SeriesProfileValue& value, void** table) {
    value.table = table;
    std::memset(value.unknown_04 + 4, 0, 12);
    value.unknown_04[24] = 0;
    value.unknown_04[25] = 0;
    std::memset(value.unknown_04 + 26, 0, 4);
}

void check_season_profile_fields();

}
