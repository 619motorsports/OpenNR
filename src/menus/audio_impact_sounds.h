#pragma once

#include <cstdint>

namespace nr2003::menus {

// Stock NR2003.exe 00579F00..00579F0A: scales impact impulse*material_response
// by 1.8726591406448279e-06f (006F6610, 0x35FB5814) into normalized audio gain.
float __cdecl scale_impact_sound_gain_00579f00(float impact_force);

// Stock NR2003.exe 005576F0..0055774E: records a type-6 replay sound event
// (20-byte payload: position[3], gain, sound_index).
void __cdecl record_sound_event_005576f0(std::uint32_t sound_index,
                                         const float* position,
                                         float gain);

// Stock NR2003.exe 005576A0..005576E6: plays a one-shot sound resource from
// sound_resources_00d8c358[sound_index] via play_recorded_sound_00557480 and
// records it for replay via record_sound_event_005576f0.
void __cdecl play_sound_resource_005576a0(const float* position,
                                          float gain,
                                          std::uint32_t sound_index,
                                          float priority,
                                          std::int32_t channel_handle);

// Stock NR2003.exe 00557650..00557690: maps (surface_a, surface_b) through
// sound_flags_00c01290 (40 entries: row 0 = car body 0x11, row 1 = other)
// to hit_hard/hit_med/hit_soft/hit_fenc and plays on audio_channel_handle_00c01508.
void __cdecl play_impact_sound_00557650(std::uint32_t surface_a,
                                        std::uint32_t surface_b,
                                        const float* position,
                                        float gain,
                                        float priority);

// Stock NR2003.exe 005543E0..005543E7: arms pending gearshift sound flag (00BF6F35).
void __cdecl trigger_gearshift_sound_005543e0();

// Stock NR2003.exe 005503F0..00550480: consumes pending gearshift sound flag (00BF6F35)
// and plays sound_resources_00d8c358[8] (gearshft.wav) at the selected car frame.
void __cdecl play_pending_gearshift_sound_005503f0();

// Stock NR2003.exe 00549DB6..00549E35 (impact one-shot) and 00549F20..0054A1B7
// (rail/pavement scrape envelope, gain, and 3D contact position).
// Intended to be invoked per collision event inside process_client_damage_events_00549c40.
void __cdecl apply_collision_impact_and_scrape_sounds_00549db6(
    void* self_model, const void* damage_event);

} // namespace nr2003::menus
