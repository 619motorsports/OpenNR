#pragma once
#include <cstdint>
#include "session_activation.h"

namespace nr2003::network {
extern std::uint8_t scene_effect_queue_00e7b4e8[];
extern std::uint8_t scene_effect_active_00e7d0bc[];
extern std::uint8_t scene_effect_write_00e7d0c0[];
extern std::uint8_t scene_effect_read_00e7d0c4[];
void __cdecl initialize_scene_effect_pool_005ae340();
void __cdecl start_scene_effect_pool_005ae3b0();
void* __cdecl allocate_scene_effect_005ae3d0(std::uint32_t);
void __cdecl recycle_scene_effect_005ae3f0(void*,std::uint32_t);
void __cdecl flush_scene_effects_005ae5d0();
void __cdecl update_scene_effects_005ae660();
void __cdecl spawn_scene_effect_005ae6d0();
}
namespace nr2003::menus {
void __fastcall rotate_voice_state_004ed230(void**);
}
