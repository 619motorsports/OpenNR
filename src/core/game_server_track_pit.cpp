#include "game_server_track_reactions.h"

namespace nr2003::core {
// NR2003.exe 004FFFA0, 17 bytes; 004FFF80, 23 bytes.
std::uint8_t __thiscall TrackPitSelection::flag_004fffa0() {
    auto* segment = nr::physics::pit_lane_map_00bdbd98.segment_00536260(
        server_packet_field<std::int32_t>(reinterpret_cast<std::uint8_t*>(this), 0));
    return server_packet_field<std::uint8_t>(reinterpret_cast<std::uint8_t*>(segment), 8);
}
void __thiscall TrackPitSelection::speed_004fff80() {
    auto* segment = nr::physics::pit_lane_map_00bdbd98.segment_00536260(
        server_packet_field<std::int32_t>(reinterpret_cast<std::uint8_t*>(this), 0));
    __asm {
        mov eax, segment
        fld dword ptr [eax + 02bh]
        fmul dword ptr [track_pair_scale_006e9810]
    }
}
}
