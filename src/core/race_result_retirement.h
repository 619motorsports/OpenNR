#pragma once
#include "game_server_track_providers.h"

namespace nr2003::core {
void __cdecl retire_result_models_0053a3c0(void*);
struct ResultSessionFlags { std::uint8_t __thiscall flag_0053b630(std::uint32_t); };
struct ResultRaceTotals { void __thiscall copy_0053da40(void*); };
std::uint8_t __cdecl race_profile_allowed_004f94c0(void*);
void* __cdecl race_result_limits_004f8f50();
std::uint32_t __cdecl configuration_track_class_005956a0(void*);
extern std::uint8_t race_result_limits_00bebdf9[];
}
