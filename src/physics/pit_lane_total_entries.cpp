#include "pit_lane_query.h"
namespace nr::physics {
// Main 00536170, 4 bytes.
std::int32_t __thiscall PitLaneMap::total_entries_00536170() {
    return *reinterpret_cast<volatile std::int32_t*>(&value_04);
}
}
