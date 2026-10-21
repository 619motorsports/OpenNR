#pragma once
#include "recording_result_state.h"

namespace nr2003::network {
void __cdecl update_recorded_results_00503990();
void __cdecl copy_recorded_grid_005aa390(RecordedGridView*);
std::int32_t __cdecl recorded_session_index_005aa800();
double __cdecl recorded_result_cutoff_005aa840();
std::uint32_t __cdecl selected_recorded_session_00567260();
}
