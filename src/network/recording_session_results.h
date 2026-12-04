#pragma once
#include "recording_result_state.h"

namespace nr2003::network {
struct SessionResults {
    void* __thiscall row_00539860(std::uint32_t);
    void __thiscall refresh_005398f0();
    void __thiscall finalize_00539ed0();
    void __thiscall enter_finalize_00539d60();
    void __thiscall update_finalize_00539e30();
    void __thiscall reset_results_00539730();
    void __thiscall reset_clocks_005397e0();
    void __thiscall reset_00539af0();
    void __thiscall initialize_00539bc0();
};
std::int32_t __cdecl first_race_session_00539b80();
void __cdecl merge_recorded_best_00594780(void*, std::int32_t, ...);
void __cdecl merge_recorded_quotas_00594950(void*, std::int32_t, ...);
std::int32_t __cdecl find_recorded_row_005940d0(void*, std::uint32_t);
void __cdecl insert_missing_recorded_row_00594b50(void*, std::uint32_t);
void __cdecl fill_missing_recorded_rows_00594be0(void*, std::int32_t, std::uint32_t);
}
