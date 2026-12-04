#pragma once
#include "game_server_session_configure.h"

namespace nr2003::core {
void* __fastcall initialize_session_float_record_004f6320(void*);
struct ServerSessionInitializer {
    void* __thiscall construct_005a38b0(std::uint32_t);
};
void __cdecl initialize_alternate_session_engine_005a33f0();
void __cdecl initialize_primary_session_engine_005a3640();
// The complete engine storage extents remain unproved.
extern std::uint8_t alternate_session_engine_00e0b728[];
}
