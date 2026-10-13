#include "track_fields.h"

#include <cassert>
#include <limits>

namespace nr::physics {

void check_track_material() {
    const std::uint32_t low[13] = {0, 1, 2, 4, 5, 6, 7, 8, 9, 2, 0, 0, 3};
    const std::uint32_t high[11] = {2, 10, 11, 12, 13, 14, 15, 16, 2, 13, 10};
    for (std::int32_t index = 0; index < 13; ++index) {
        assert(map_track_material_00579d60(index) == low[index]);
    }
    for (std::int32_t index = 0; index < 11; ++index) {
        assert(map_track_material_00579d60(0x801 + index) == high[index]);
    }
    assert(map_track_material_00579d60(-1) == 0);
    assert(map_track_material_00579d60(0x800) == 0);
    assert(map_track_material_00579d60(0x80C) == 0);
    assert(map_track_material_00579d60(0x1801) == 0);
    assert(map_track_material_00579d60(std::numeric_limits<std::int32_t>::min()) == 0);
    assert(map_track_material_00579d60(std::numeric_limits<std::int32_t>::max()) == 0);
    assert(track_field_three_006ea62c == 0x40400000U);
    assert(track_field_limit_006f4648 == 0x6753C21CU);
    const float seed = 17.25F;
    std::uint16_t before;
    __asm {
        fnstcw before
        fld dword ptr [seed]
    }
    const auto mapped = map_track_material_00579d60(0x80B);
    float preserved;
    std::uint16_t after;
    __asm {
        fstp dword ptr [preserved]
        fnstcw after
    }
    assert(mapped == 10 && preserved == seed && after == before);
}

}
