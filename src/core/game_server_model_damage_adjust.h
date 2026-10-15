#pragma once
#include "game_server_model_prepare.h"

namespace nr2003::core {
std::uint32_t __cdecl damage_override_00547f50(const void*);
std::uint32_t __cdecl damage_complete_00548310(const void*);
float __cdecl damage_component_00548790(void*);
std::uint32_t __cdecl damage_mask_005489b0(const void*, std::uint32_t);
std::uint32_t __cdecl damage_pair_00548b90(const void*, std::uint32_t);
std::uint32_t __cdecl damage_pair_00548bf0(const void*, std::uint32_t);
std::uint32_t __cdecl damage_pair_flag_00548ce0(const void*, std::uint32_t);
extern const std::uint8_t damage_selection_threshold_006ea470[];
}
