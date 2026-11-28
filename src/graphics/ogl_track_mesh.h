#pragma once

#include <cstdint>

namespace nr::graphics {

std::uint32_t __fastcall compile_ogl_track_mesh_1003c960(void*, void*, const void*);
void seed_ogl_track_mesh_bounds(void* mesh, const void* archive);
void finish_ogl_track_mesh_geometry(void* mesh, const void* archive, std::int32_t limit);

}
