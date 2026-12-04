#pragma once

#include <cstdint>

namespace nr2003::network {

// Stock NR2003.exe 00750138: debris visibility/enable flag (bit 0).
extern std::uint32_t debris_flags_00750138;

// Stock NR2003.exe 00583250..0058348D: emit metal/wall spark particles (kind 32).
std::uint32_t __cdecl emit_sparks_particles_00583250(
    const float* pos, const float* vel, float unused_param, float intensity);

// Stock NR2003.exe 00583490..0058358A: emit fuel fire/flame sprite (kind 8).
std::uint32_t __cdecl emit_fire_particle_00583490(
    const float* pos, const float* vel, float unused_param, float unused_intensity);

// Stock NR2003.exe 00583A40..00583A9B: emit colored paint/chip particle (kind 64).
void* __cdecl emit_paint_chip_particle_00583a40(
    const float* pos, std::uint32_t color_rgba);

// Stock NR2003.exe 00582690..00582F16: build per-kind particle sprite lists
// (white smoke, black/oil smoke, dust/dirt, fire, sparks, paint chips) from
// either the live particle pool (00D6A5E0) or the replay buffer (00D68FD8).
void __cdecl build_primary_particle_render_lists_00582690();

// Stock NR2003.exe 00582F80..00583081: update sprite visibility flags and
// submit all primary particle lists to the active rend_dxg/rend_ogl IScene.
void __cdecl submit_primary_particle_lists_00582f80(void* live_scene);

// Stock NR2003.exe 00585B50..00585B86: tick all active 3D debris slots (00D7B7A0).
void __cdecl update_debris_particles_00585b50();

// Stock NR2003.exe 005862C0..005866AB: spawn crash debris pieces (type 1) from
// high-energy impacts.
std::uint32_t __cdecl spawn_crash_debris_005862c0(
    const float* pos, const float* vel, std::uint32_t model_index,
    float dt, float energy);

// Stock NR2003.exe 00585B90..00585D96 + 005850D0: instantiate/position active
// 3D debris drawables and attach them to live_scene for the current frame.
std::int32_t __cdecl attach_debris_to_scene_00585b90(
    void* live_scene, void** out_attached, std::int32_t max_attached);

// Detach previously attached 3D debris drawables from live_scene after draw.
void __cdecl detach_debris_from_scene(
    void* live_scene, void* const* attached, std::int32_t count);

} // namespace nr2003::network
