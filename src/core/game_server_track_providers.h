#pragma once
#include "game_server_track_updates.h"

namespace nr2003::core {
std::int32_t __cdecl configuration_track_count_005954c0();
std::uint8_t* __cdecl configuration_track_name_00595520(std::int32_t);
std::int32_t __cdecl remap_track_target_00459380(std::uint32_t);
struct TrackTargetMap { std::int32_t __thiscall find_00595830(std::uint32_t); };
struct TrackTargetBank {
    std::int32_t __thiscall count_00459060();
    std::uint32_t __thiscall resolve_004593a0(std::int32_t*, std::int32_t);
    std::int32_t __thiscall read_count_00459100(std::int32_t);
    void __thiscall write_target_00459240(std::uint32_t, std::int32_t);
    void __thiscall write_count_00459280(std::uint32_t, std::int32_t);
};

// Native storage extents remain unresolved.
extern std::uint8_t background_track_configuration_00c0692a[];
extern std::uint8_t configuration_track_rows_00d8c450[];
extern std::uint8_t configuration_track_count_00d95460[];
extern std::uint8_t configuration_track_fallback_00d95465[];
extern std::uint8_t track_target_bank_008b1c00[];
extern std::uint8_t track_target_map_008b1e58[];
extern std::uint8_t track_pending_short_rows_00b8f3f0[];
extern std::uint8_t track_pending_long_rows_00b8f930[];
extern std::uint8_t track_object_free_00d6a5d8[];
extern std::uint8_t track_object_count_00d6a5dc[];
extern std::uint8_t track_object_head_00d6a5e0[];
extern std::uint8_t track_object_tail_00d6a5e4[];
}
