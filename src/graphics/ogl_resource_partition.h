#pragma once
#include "ogl_resource_hierarchy.h"

namespace nr::graphics {
inline constexpr auto ogl_resource_partition_table_100673ac = ogl_scene_partition_table_100673a8 + 1;
void* __fastcall construct_ogl_resource_partition_10055a60(void*);
__declspec(noinline) std::uint32_t __fastcall build_ogl_resource_partition_10055ab0(void*, void*, std::int32_t, void*, void*, std::uint32_t);
__declspec(noinline) void* __fastcall delete_ogl_resource_partition_10056dd0(void*, void*, std::uint32_t);
__declspec(noinline) std::uint32_t __stdcall partition_ogl_resource_pairs_10057310(std::int32_t, void*, void*, void*, void*, std::uint32_t);
}
