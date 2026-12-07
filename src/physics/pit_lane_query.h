#pragma once
#include "../platform/msvc_alias.h"

#include "profile_dependencies.h"

namespace nr::physics {

#pragma pack(push, 4)
struct PitLaneSegment {
    void** table;
    volatile std::int32_t count;
    std::uint8_t unknown_08[0x38C];
    std::int32_t __thiscall count_00535c30();
    void __thiscall clear_entries_00535c40();
    void __thiscall populate_count_00535c80();
    std::int32_t __thiscall capacity_00535d00();
    void __thiscall reset_00535d10();
    float* __thiscall entry_00535d80(std::int32_t index);
    float __thiscall distance_00535da0(std::int32_t index);
    float* __thiscall special_entry_00536010();
};

struct PitLaneMap {
    std::int32_t value_00;
    std::int32_t value_04;
    std::int32_t selected;
    PitLaneSegment segments[2];
    std::int32_t __thiscall count_00536160();
    std::int32_t __thiscall total_entries_00536170();
    std::int32_t __thiscall select_00536180(std::int32_t entry, std::int32_t* remainder);
    void __thiscall reset_005360c0();
    void __thiscall populate_00536100();
    PitLaneSegment* __thiscall segment_00536260(std::int32_t index);
    // The native distance remains extended in ST0.
    void __thiscall distance_00536210(std::int32_t index);
    float* __thiscall entry_00536280(std::int32_t index);
    long double __thiscall entry_angle_00536200(std::int32_t index);
    float* __thiscall special_entry_005362d0(std::int32_t index);
    std::uint8_t __thiscall contains_range_00536510(float distance, std::int32_t index);
    std::uint8_t __thiscall find_directional_segment_005365c0(const void* pose, std::int32_t* selected);
    std::uint8_t __thiscall contains_00536660(void* state, std::int32_t index, std::uint8_t* longitudinal);
    std::uint8_t __thiscall contains_entry_00536760(void* state, const float* entry, std::int32_t index, std::uint8_t* longitudinal);
    std::uint8_t __thiscall rectangle_005368c0(void* state, const void* origin, float cosine, float sine,
                                           float upper, float lower, float width, std::uint8_t* longitudinal);
    std::uint32_t __thiscall slow_entry_00536960(void* state, std::int32_t index);
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(PitLaneSegment) == 0x394), "");
NR_ASSERT_LAYOUT_32((offsetof(PitLaneSegment, count) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(PitLaneMap, segments) == 0x0C), "");
NR_ASSERT_LAYOUT_32((sizeof(PitLaneMap) == 0x734), "");

extern PitLaneMap pit_lane_map_00bdbd98;
extern void* pit_lane_segment_table_006f5388[5];
void __fastcall refresh_pit_lane_segment_00535db0(PitLaneSegment* segment);
void __cdecl initialize_pit_lane_tables_00536d10();
void __cdecl install_pit_lane_tables_00536d20();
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

namespace nr2003::server {
void __fastcall refresh_pit_lane_segment_005358c0(nr::physics::PitLaneSegment*);
}
