#pragma once
#include <cstdint>
#include "session_activation.h"
#include "recording_events.h"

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

namespace effect_queue_detail {
inline volatile std::uint32_t& word(std::uintptr_t address) {
    return recording_word(reinterpret_cast<void*>(address));
}

// Main 004ED230 / Server 004ECD40.
inline void rotate_voice(std::uintptr_t holder) {
    if (const auto voice = word(holder)) {
        const auto state = recording_byte(voice + 0x155);
        recording_byte(voice + 0x155) = 0;
        recording_byte(voice + 0x156) = state;
    }
}

// Main 005AE683 / Server 005AE193 visit the live list after draining the queue.
inline void refresh_active_effects(std::uint32_t current) {
    using Refresh = void (__thiscall*)(void*, void*);
    while (current) {
        const auto source = word(current + 0x5c);
        const auto transform = word(source);
        reinterpret_cast<Refresh>(word(transform + 0x14))(reinterpret_cast<void*>(source),
                                                         reinterpret_cast<void*>(current + 4));
        if (const auto velocity = word(current + 0x60)) {
            reinterpret_cast<Refresh>(word(word(velocity)))(reinterpret_cast<void*>(velocity),
                                                           reinterpret_cast<void*>(current + 0x10));
        } else {
            word(current + 0x18) = 0;
            word(current + 0x14) = 0;
            word(current + 0x10) = 0;
        }
        rotate_voice(current);
        current = word(current + 0x64);
    }
}
}
}
namespace nr2003::menus {
void __fastcall rotate_voice_state_004ed230(void**);
}
