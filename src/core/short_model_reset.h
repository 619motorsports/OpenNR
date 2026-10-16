#pragma once
#include "core/game_server_session_step.h"

namespace nr2003::core {
extern const std::uint8_t auxiliary_server_table_006f3dec[];
extern const std::uint8_t auxiliary_client_table_006f5e18[];
extern std::uint8_t model_reset_interface_00bdb9d8[];
std::uint8_t* __cdecl publish_server_auxiliary_004f5950();
std::uint8_t* __cdecl publish_client_auxiliary_00562e60();
void __cdecl auxiliary_server_startup_004f5940();
void __cdecl auxiliary_client_startup_00562e50();
struct ServerResetAuxiliary { std::uint32_t __thiscall reset_0059fa80(std::uint32_t); };
struct ClientResetAuxiliary { std::uint32_t __thiscall reset_00566ad0(std::uint32_t); };
struct ServerResetRace { std::uint32_t __thiscall reset_model_0053d4d0(std::uint32_t); };
struct SessionResetAccess { std::uint32_t __thiscall query_0053b6a0(std::uint32_t); };
struct ModelResetFlags { std::uint32_t __thiscall mark_00534a90(std::uint32_t); };
}
