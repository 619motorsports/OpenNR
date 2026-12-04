#include "pit_lane_strings.h"
#include "pit_lane_query.h"
#include "track_frame.h"
#include "track_coordinates.h"
#include "track_edges.h"
#include <intrin.h>
#include <cstring>
#include <initializer_list>

namespace nr::physics {


// NR2003.exe 0x004FFF30 through 0x004FFF44.
void __cdecl initialize_pit_lane_indices_004fff30() {
    for (std::int32_t index = 0; index < 2; ++index) {
        pit_lane_records_00b6f480[index].index = index;
    }
}

// NR2003.exe 0x00535C30 through 0x00535C33.
std::int32_t __thiscall PitLaneSegment::count_00535c30() {
    return count;
}

// NR2003.exe 0x00536180 through 0x005361DA.
std::int32_t __thiscall PitLaneMap::select_00536180(std::int32_t entry, std::int32_t* remainder) {
    if (entry == 0x7FFFFFFF) {
        return selected;
    }
    *remainder = entry;
    std::uint32_t segment = 0;
    auto* current = segments;
    while (current->count_00535c30() <= *remainder) {
        const auto count = current->count_00535c30();
        *remainder = static_cast<std::int32_t>(static_cast<std::uint32_t>(*remainder) -
                                              static_cast<std::uint32_t>(count));
        ++segment;
        current = reinterpret_cast<PitLaneSegment*>(reinterpret_cast<std::uint8_t*>(current) + 0x394);
    }
    return static_cast<std::int32_t>(segment);
}

// NR2003.exe 0x004FFF50 through 0x004FFF6C.
PitLaneRecord* __cdecl pit_lane_record_004fff50(std::int32_t entry) {
    const std::int32_t segment = pit_lane_map_00bdbd98.select_00536180(entry, &entry);
    const auto offset = static_cast<std::uint32_t>(segment) << 6;
    return reinterpret_cast<PitLaneRecord*>(reinterpret_cast<std::uint8_t*>(pit_lane_records_00b6f480) + offset);
}

}

