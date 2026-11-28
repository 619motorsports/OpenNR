#pragma once
#include "ogl_resource_partition_rebuild.h"
#include "ogl_texture_upload.h"
namespace nr::graphics {
extern const float ogl_frustum_minimum_near_10065568;
extern void* ogl_frustum_plane_manager_1017a914;
std::uint32_t __fastcall publish_ogl_frustum_planes_10004920(void*);
std::uint32_t __fastcall initialize_ogl_frustum_planes_1004bd80(void*, void*, const void*, const void*, const void*, std::uint32_t);
std::uint32_t __fastcall create_ogl_frustum_plane_1004c090(void*, void*, const void*, const void*, const void*);
std::uint32_t __fastcall transform_ogl_frustum_plane_1004c130(void*, void*, const void*, const void*);
void __cdecl normalize_ogl_vector_10057e50(float*);
void* __cdecl transpose_ogl_matrix3_10057ec0(void*, const void*);
std::uint32_t __cdecl transform_ogl_transposed_vector_100581a0(void*, const void*, const void*);
}
