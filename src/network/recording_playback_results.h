#pragma once
#include "recording_result_state.h"

namespace nr2003::network {
void __cdecl update_recorded_results_00503990();
void __cdecl copy_recorded_grid_005aa390(RecordedGridView*);
RecordedGridView* __cdecl recorded_lap_table_005aa380();
const void* __cdecl recorded_result_packet_005aa3b0();
std::int32_t __cdecl recorded_session_index_005aa800();
std::int32_t __cdecl recorded_session_row_005aa810();
double __cdecl recorded_session_duration_005aa820();
std::int32_t __cdecl recorded_lap_key_005aa860();
double __cdecl recorded_result_cutoff_005aa840();
std::uint32_t __cdecl selected_recorded_session_00567260();
std::int32_t __cdecl recorded_session_count_005672a0();
}

namespace nr2003::server {
std::int32_t __cdecl recorded_session_index_005aa310();
double __cdecl recorded_session_duration_005aa330();
double __cdecl recorded_result_cutoff_005aa350();
std::int32_t __cdecl recorded_lap_key_005aa370();
}
