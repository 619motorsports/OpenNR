#pragma once
#include "game_server_session_initialize.h"
#include "crt_startup.h"

namespace nr2003::core {
void __fastcall destroy_session_float_record_0054f880(void*);
std::int32_t __cdecl start_alternate_session_engine_005a33e0();
std::int32_t __cdecl register_alternate_session_exit_005a3400();
void __cdecl destroy_alternate_session_engine_005a3410();
std::int32_t __cdecl start_primary_session_engine_005a3630();
std::int32_t __cdecl register_primary_session_exit_005a3650();
void __cdecl destroy_primary_session_engine_005a3660();
}
