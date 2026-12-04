#pragma once
#include "recording_playback.h"

namespace nr2003::network {
extern std::uint8_t recording_models_00e0c238[];
extern std::uint8_t recording_auxiliary_00e4d4c8[];
extern std::uint8_t recording_model_head_00e4d4b8[];
extern std::uint8_t recording_model_count_00e4d4bc[];
extern std::uint8_t recording_step_00e4d4c0[];
extern std::uint8_t recording_rate_00e4d4c4[];
extern std::uint8_t recording_reset_words_00e56d08[];
extern std::uint8_t recording_grid_00e56d28[];
extern std::uint8_t recording_results_00e6f86c[];
extern std::uint8_t recording_configuration_00b8e921[];
extern std::uint8_t recording_frame_rows_00bcf868[];

void __cdecl set_recorded_frame_row_00523de0(void*, const void*, const void*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);

bool __cdecl next_recorded_model_005aa620(void**);
bool __cdecl next_active_recorded_model_005aa650(void**);
void __cdecl unlink_recorded_model_005aa570(void*);
void __cdecl reset_recorded_lists_005aa6b0();
void __cdecl clear_recorded_references_005632f0(void*);
void __cdecl set_recorded_model_phase_005632e0(void*, std::uint32_t);
void __cdecl reset_recorded_model_motion_005635c0(void*);
void __cdecl activate_recorded_model_005aa460(void*);
void __cdecl reset_recorded_results_00593fc0(void*);
void __cdecl reset_recorded_handlers_005ab420();
void __cdecl release_recorded_handlers_005ab4b0();
struct RecordedGridView {
    RecordedGridView* __thiscall initialize_005433c0(void*, void*, void*, std::int32_t, std::int32_t);
    void __thiscall copy_rows_00543470(RecordedGridView*, std::uint32_t);
    void __thiscall merge_rows_00543500(RecordedGridView*);
    double __thiscall earliest_time_00543ac0(std::int32_t*, std::uint32_t);
    double __thiscall gap_to_earliest_00543be0(std::uint32_t, std::uint32_t);
    std::int32_t __thiscall cached_last_row_005443a0();
    std::int32_t __thiscall cached_row_count_005443b0();
    double __thiscall cached_best_overall_00544410(std::int32_t*, std::int32_t*);
    void __thiscall cached_column_leader_00544430(std::int32_t*, std::uint32_t);
    std::uint32_t __thiscall cached_field38_00544450();
    double __thiscall cell_time_00543880(std::uint32_t, std::uint32_t);
    std::uint32_t __thiscall flag_28_005438c0(std::uint32_t, std::uint32_t);
    std::uint32_t __thiscall flag_31_00543920(std::uint32_t, std::uint32_t);
    void __thiscall earliest_row_00543cc0(std::int32_t*, std::uint32_t);
    std::int32_t __thiscall last_row_00543d50();
    std::int32_t __thiscall row_count_00543d60();
    std::int32_t __thiscall last_column_00543d70(std::uint32_t);
    std::int32_t __thiscall latest_column_00543d90(std::int32_t*);
    double __thiscall best_interval_00543db0(std::uint32_t, std::int32_t*, std::uint32_t);
    double __thiscall best_overall_00543de0(std::int32_t*, std::int32_t*);
    bool __thiscall row_available_00543e00(double, std::uint32_t);
    std::int32_t __thiscall last_row_before_00543e80(double);
    std::int32_t __thiscall row_count_before_00543ec0(double);
    std::int32_t __thiscall last_column_before_00543f10(double, std::uint32_t);
    std::int32_t __thiscall latest_column_before_00543fd0(double, std::int32_t*);
    double __thiscall best_interval_before_00544030(double, std::uint32_t, std::int32_t*, std::uint32_t);
    double __thiscall best_overall_before_00544150(double, std::int32_t*, std::int32_t*);
    double __thiscall cached_best_interval_005443f0(std::uint32_t, std::int32_t*);
    void __thiscall reset_column_00544220(std::uint32_t);
    void __thiscall clear_00543410();
    void __thiscall reset_00544240();
    void __thiscall recompute_005442c0();
};
}
