#include "season_profile_fields.h"

#include <cassert>

namespace nr2003::core {

void check_season_profile_fields() {
    SeriesProfileValue value;
    std::memset(&value, 0xA5, sizeof(value));
    initialize_profile_fields(value, nullptr);
    assert(value.table == nullptr);
    for (unsigned offset = 0; offset < sizeof(value.unknown_04); ++offset) {
        const bool cleared = (offset >= 4 && offset < 16) || offset >= 24;
        assert(value.unknown_04[offset] == (cleared ? 0 : 0xA5));
    }
}

}
