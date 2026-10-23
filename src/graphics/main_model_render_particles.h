#pragma once
#include "main_model_render_transform.h"
#include "core/game_server_track_providers.h"

namespace nr2003::core {
extern const std::uint8_t track_child_power_base_006e9830[];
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
extern const std::uint8_t particle_kind_threshold_006ef720[];
extern const std::uint8_t particle_pool_limit_006efe54[];
extern const std::uint8_t particle_merge_threshold_006f6868[];
extern const std::uint8_t particle_merge_minimum_006f412c[];
extern const std::uint8_t particle_merge_offset_006efe7c[];
}
