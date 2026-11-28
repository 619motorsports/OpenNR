#include "pit_lane_query.h"

namespace nr::physics {

// NR2003.exe 0x00536D10 through 0x00536D14.
void __cdecl initialize_pit_lane_tables_00536d10() {
    install_pit_lane_tables_00536d20();
}

// NR2003.exe 0x00536D20 through 0x00536D38.
void __cdecl install_pit_lane_tables_00536d20() {
    for (auto& segment : pit_lane_map_00bdbd98.segments) {
        static_cast<volatile PitLaneSegment*>(&segment)->table = pit_lane_segment_table_006f5388;
    }
}

}
