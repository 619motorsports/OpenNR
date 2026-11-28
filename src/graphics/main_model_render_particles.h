#pragma once
#include "main_model_render_transform.h"
#include "core/game_server_track_providers.h"

namespace nr2003::core {
extern const std::uint8_t controller_step_constant_006e9830[];
extern const std::uint8_t controller_step_constant_006ef720[];
}
namespace nr2003::network {
std::uint32_t __cdecl particle_emission_flags_00583150();
std::uint32_t __cdecl spawn_model_render_particle_00583800(void*, void*, std::uint32_t, std::uint32_t);
void __cdecl find_model_render_particle_neighbors_00583930(void*);
void __cdecl merge_model_render_particle_00582450(void*);
struct ModelRenderParticlePool {
    std::uint32_t __thiscall allocate_00582320(void**, std::uint32_t);
};
// These genuine views have no new storage owners.
extern std::uint8_t particle_flags_00750130[];
extern const std::uint8_t particle_spacing_006f6878[];
extern const std::uint8_t particle_pool_limit_006efe54[];
extern const std::uint8_t particle_merge_threshold_006f6868[];
extern const std::uint8_t particle_merge_minimum_006f412c[];
extern const std::uint8_t particle_merge_offset_006efe7c[];
}

namespace nr2003::server {
std::uint32_t __cdecl emit_model_render_particles_005830c0(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl particle_emission_flags_00582c60();
std::uint32_t __cdecl spawn_model_render_particle_00583310(void*, void*, std::uint32_t, std::uint32_t);
void __cdecl find_model_render_particle_neighbors_00583440(void*);
void __cdecl merge_model_render_particle_00581f60(void*);
// x87 entry: ST1 is the base, ST0 is the exponent; returns in ST0.
void __cdecl particle_power_x87();
struct ModelRenderParticlePool {
    std::uint32_t __thiscall allocate_00581e30(void**, std::uint32_t);
};
extern std::uint32_t particle_flags_0074f198;
}
