#pragma once
#include "ogl_resource_partition.h"

namespace nr::graphics {
extern const std::uint8_t ogl_partition_bounds_name_1007247c[];
extern const std::uint8_t ogl_partition_payload_name_10072484[];
__declspec(noinline) std::uint32_t __fastcall rebuild_ogl_resource_partition_100531e0(void*);
__declspec(noinline) void __fastcall transform_ogl_resource_bounds_10021980(void*, void*, const void*);
__declspec(noinline) const void* __cdecl transform_ogl_vector_10058100(void*, const void*, const void*);
std::uint32_t __fastcall read_ogl_resource_filter_1001e490(const void*);
}
