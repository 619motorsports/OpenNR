#pragma once
#include "game_server_lobby.h"

namespace nr2003::core {
std::uint32_t __cdecl count_server_sessions_004faa30(void*,std::int32_t,std::int32_t);
std::uint32_t __cdecl server_contexts_idle_004f7ed0();
std::uint32_t __cdecl advance_server_generation_00544b90();
std::int32_t __cdecl server_session_switch_limit_0056e150();
void __cdecl restart_server_clock_005465e0();
void __cdecl resume_server_clock_00546750();
std::uint32_t __cdecl wait_server_phase_00546820();
std::uint32_t __cdecl resume_server_phase_00546830();
void __cdecl restart_server_model_clock_00546590(std::uint8_t*);
struct ServerSessionControlModel {
    void __thiscall shift_ticks_005a1920(std::uint32_t);
    std::uint32_t __fastcall active_005a1980();
    std::uint32_t __fastcall tick_005a19a0();
};
// These complete native storage extents remain unresolved.
extern std::uint8_t server_session_switch_count_00b63928[];
extern std::uint8_t server_session_switch_limit_0074ee88[];
}
