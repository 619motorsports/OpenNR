#pragma once
#include <cstdint>
namespace nr2003::network {
extern std::uint8_t ambient_voice_slots_00d8ac78[];
extern std::uint8_t ambient_voice_state_00d8c308[];
extern std::uint8_t ambient_voice_fade_00750988[];
void __cdecl clear_ambient_voices_00593470();
void __cdecl update_ambient_voices_00593510(std::uint32_t);
void __cdecl prepare_ambient_voices_00593650(std::uint32_t);
void __cdecl apply_ambient_gain_00593990(std::uint32_t,std::uint32_t);
// The native interface returns its value directly in ST(0), without a store.
void __cdecl ambient_gain_00593a00();
void __cdecl publish_ambient_gain_00593a20(std::uint32_t);
void __cdecl start_scene_effect_storage_005ae330();
std::int32_t __cdecl register_scene_effect_exit_005ae390();
void __cdecl finalize_scene_effect_storage_005ae3a0();
}
namespace nr2003::menus {
void __fastcall set_voice_holder_gain_004ed190(void**,void*,std::uint32_t);
}
