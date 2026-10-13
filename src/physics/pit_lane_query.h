#pragma once

#include "profile_dependencies.h"

namespace nr::physics {

#pragma pack(push, 4)
struct PitLaneSegment {
    void** table;
    volatile std::int32_t count;
    std::uint8_t unknown_08[0x38C];
    std::int32_t __thiscall count_00535c30();
};

struct PitLaneMap {
    std::int32_t value_00;
    std::int32_t value_04;
    std::int32_t selected;
    PitLaneSegment segments[2];
    std::int32_t __thiscall select_00536180(std::int32_t entry, std::int32_t* remainder);
};
#pragma pack(pop)

static_assert(sizeof(PitLaneSegment) == 0x394);
static_assert(offsetof(PitLaneSegment, count) == 4);
static_assert(offsetof(PitLaneMap, segments) == 0x0C);
static_assert(sizeof(PitLaneMap) == 0x734);

extern PitLaneMap pit_lane_map_00bdbd98;
extern void* selected_model_00760b38;
extern std::uint32_t default_model_enabled_00b8e59a;
extern std::uint8_t default_model_ready_00b8f15c;
extern std::uint32_t default_model_word_00b70db0;
void __cdecl initialize_pit_lane_indices_004fff30();
PitLaneRecord* __cdecl pit_lane_record_004fff50(std::int32_t entry);
void __cdecl select_active_model_00401850();
std::int32_t __cdecl check_default_model_00502460();
std::int32_t __cdecl default_model_ready_00500800();
void check_pit_lane_query();

}
