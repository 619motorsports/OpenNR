#pragma once
#include "ogl_frustum_planes.h"
namespace nr::graphics {
std::uint32_t __fastcall push_ogl_frustum_frame_1004c020(void*, void*, const void*, const void*);
std::uint64_t __fastcall pop_ogl_frustum_frame_1004c070(void*);
std::uint32_t __fastcall transform_ogl_frustum_frame_1004c170(void*, void*, const void*, const void*, const void*);
std::uint32_t __cdecl multiply_ogl_matrices3_10057f30(void*, const void*, const void*);
}
