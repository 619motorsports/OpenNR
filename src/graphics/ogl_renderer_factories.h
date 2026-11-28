#pragma once

#include <cstdint>

namespace nr::graphics {
struct OglRendererStorage;

// These are constructor-published table anchors. Their owners supply the tables.
extern void* ogl_orthographic_base_table_10065600[];
extern void* ogl_orthographic_table_100655dc[];
extern void* ogl_orthographic_reference_table_10065578[];
extern void* ogl_archive_owner_table_10066240[];
extern void* ogl_scene_table_100661f8[];
extern void* ogl_scene_reference_table_100661e8[];
extern std::uint8_t ogl_scene_default_object_1007a540[];
extern std::uint8_t ogl_scene_shared_object_1017a788[];

extern "C" {

std::uint32_t __stdcall create_ogl_orthographic_view_10004f10(void**);
float __cdecl get_ogl_texture_priority_100341d0();
std::uint32_t __fastcall load_ogl_named_resource_1002eb60(OglRendererStorage*, void*, void**, void*);
std::uint32_t __fastcall create_ogl_scene_1001d3b0(OglRendererStorage*, void*, void**, void*, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall create_ogl_scene_resource_10050270(OglRendererStorage*, void*, void**, void*);
std::uint32_t __fastcall create_ogl_resource_adapter_1001d700(OglRendererStorage*, void*, void*, void**, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __stdcall detach_ogl_resource_instance_1001d950(void*, void*);
std::uint32_t __stdcall get_ogl_resource_bounds_1001db00(void*, double* const*);
std::uint32_t __fastcall open_ogl_track_detail_1001d980(OglRendererStorage*, void*, void*, void**, std::uint32_t);
std::uint32_t __stdcall attach_ogl_scene_resource_1001dcd0(void*, void*);
std::uint32_t __stdcall detach_ogl_scene_resource_1001dd00(void*, void*);
}

std::uint32_t __fastcall detach_ogl_resource_instance_100529f0(void*, void*, void*);
std::uint32_t __fastcall attach_ogl_scene_resource_10052a70(void*, void*, void*);
std::uint32_t __fastcall detach_ogl_scene_resource_10052b10(void*, void*, void*);
void __fastcall destroy_ogl_archive_owner_1001d5b0(void*);
void __fastcall clear_ogl_archive_subtree_10023400(void*, void*, void*);
void __fastcall destroy_ogl_scene_reference_1001d680(void*);
void* __fastcall delete_ogl_scene_partition_10056f50(void*, void*, std::uint32_t);
void* __fastcall delete_ogl_archive_owner_10022870(void*, void*, std::uint32_t);
void* __fastcall delete_ogl_scene_reference_100229f0(void*, void*, std::uint32_t);
void __cdecl initialize_ogl_scene_default_1001d390();
std::uint32_t bind_scene_transform_10022240(void*, void*);
void __fastcall retain_ogl_scene_shared_10031b80(void*);
void __fastcall release_ogl_scene_shared_10031ba0(void*);
float __fastcall get_ogl_scene_shared_value_10031c90(void*);
void __fastcall set_ogl_orthographic_orientation_100054f0(void*, void*, float, float, float);
void __fastcall set_ogl_orthographic_rectangle_100055d0(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall set_ogl_orthographic_frustum_10005600(void*, void*, float, float, float, float, float, float);
}
