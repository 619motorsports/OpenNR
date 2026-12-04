#pragma once
#include "core/game_server_session_step.h"

namespace nr2003::core {
extern std::uint8_t model_reset_interface_00bdb9d8[];
std::uint8_t* __cdecl publish_server_auxiliary_004f5950();
std::uint8_t* __cdecl publish_client_auxiliary_00562e60();
void __cdecl auxiliary_server_startup_004f5940();
void __cdecl auxiliary_client_startup_00562e50();
void __fastcall ignore_client_reset_00566ad0(void*, void*, std::uint32_t);

inline std::uint8_t* publish_auxiliary_rows(std::uint8_t* row, const void* methods) {
    for (unsigned i = 0; i != 48; ++i, row += 0x32c)
        *reinterpret_cast<const void* volatile*>(row) = methods;
    return row;
}

struct ServerResetRace { std::uint32_t __thiscall reset_model_0053d4d0(std::uint32_t); };
struct SessionResetAccess { std::uint32_t __thiscall query_0053b6a0(std::uint32_t); };
struct ModelResetFlags { std::uint32_t __thiscall mark_00534a90(std::uint32_t); };
}
