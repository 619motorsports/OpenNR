#include "pit_lane_query.h"
#include "core/method_address.h"

namespace nr::physics {

using nr2003::core::method_address;

void* pit_lane_segment_table_006f5388[5] = {
    method_address(&PitLaneSegment::entry_00535d80),
    method_address(&PitLaneSegment::distance_00535da0),
    reinterpret_cast<void*>(&refresh_pit_lane_segment_00535db0),
    method_address(&PitLaneSegment::capacity_00535d00),
    method_address(&PitLaneSegment::reset_00535d10)
};

// NR2003.exe 0x00536D10 through 0x00536D14.
void __cdecl initialize_pit_lane_tables_00536d10() {
    install_pit_lane_tables_00536d20();
}

// NR2003.exe 0x00536D20 through 0x00536D38.
void __cdecl install_pit_lane_tables_00536d20() {
    for (auto& segment : pit_lane_map_00bdbd98.segments) {
        segment.table = pit_lane_segment_table_006f5388;
    }
}

}
