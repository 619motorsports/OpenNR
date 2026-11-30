#pragma once
#include "recording_playback_reset.h"

namespace nr2003::network {
void __cdecl rank_recorded_race_00594340(void*, RecordedGridView*, std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl rank_recorded_race_00593e50(void*, RecordedGridView*, std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl write_recorded_result_00594060(void*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl mirror_recorded_result_00594100(void*);
void __cdecl rank_recorded_best_00594150(void*, RecordedGridView*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t);
}
