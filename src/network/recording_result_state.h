#pragma once
#include "recording_results.h"

namespace nr2003::network {
struct ClientRaceFlags {
    std::uint8_t* __thiscall read_flag_0053ddf0(std::uint8_t*, std::int32_t);
};
ClientRaceFlags* __cdecl client_race_interface_00538b30();
std::uint32_t __cdecl recorded_result_class_00594f10(std::uint32_t);
void __cdecl classify_recorded_results_00594f90(void*);
void __cdecl refresh_recorded_result_states_00594fd0(void*);
void __cdecl build_recorded_results_005946b0(void*, RecordedGridView*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
}
