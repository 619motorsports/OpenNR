#pragma once
#include "ogl_material_draw.h"
#include "ogl_pbuffer.h"
#include "ogl_resource_constructor.h"
#include "ogl_frustum_stack.h"
#include "ogl_integer_runtime.h"
#include "ogl_heap_selector.h"
#include "ogl_material_factory.h"

#include "ogl_framebuffer.h"
#include "ogl_frustum_planes.h"
#include "ogl_pow.h"
#include "ogl_pow_errors.h"
#include "ogl_resource_partition_rebuild.h"



#include "ogl_configuration_filter.h"
#include "ogl_fp_startup.h"
#include "ogl_frame_timing.h"
#include "ogl_material_light.h"
#include "ogl_named_region_construct_draw.h"
#include "ogl_noise_overlay.h"
#include "ogl_reset_window.h"
#include "ogl_texture_upload.h"

namespace nr::graphics {
extern const std::uint8_t ogl_depth_atlas_view_10066620[];
extern const std::uint8_t ogl_depth_atlas_view_10066050[];
extern const std::uint8_t ogl_depth_atlas_view_100670f4[];
extern const std::uint8_t ogl_depth_atlas_view_100670f8[];
extern const std::uint8_t ogl_depth_atlas_view_10065624[];
extern const std::uint8_t ogl_depth_atlas_view_100656bc[4];
extern std::uint8_t ogl_depth_atlas_view_1016d974[4];
extern std::uint8_t ogl_depth_atlas_view_1017a758[4];
float __fastcall read_ogl_bound_x_10005b30(void*);
float __fastcall read_ogl_bound_y_10005b40(void*);
void* __fastcall read_ogl_view_matrix_10005c30(void*);
void* __fastcall read_ogl_view_direction_10005c60(void*);
float __fastcall read_ogl_view_near_10005c40(void*);
float __fastcall read_ogl_view_far_10005c70(void*);
std::uint32_t __fastcall set_ogl_view_position_10005bb0(void*, void*, volatile std::uint32_t, volatile std::uint32_t, volatile std::uint32_t);
void __fastcall copy_ogl_view_matrix_10005930(void*, void*, const void*);
std::uint32_t __fastcall set_ogl_view_rectangle_10005980(void*, void*, volatile std::uint32_t, volatile std::uint32_t, volatile std::uint32_t, volatile std::uint32_t);
float __fastcall read_ogl_renderer_projection_10015522(void*);
std::uint32_t __fastcall set_ogl_renderer_atlas_100157d0(void*, void*, std::uint32_t);
void* __fastcall read_ogl_instance_bounds_10015be0(void*);
float __fastcall read_ogl_instance_x_10015bf0(void*);
float __fastcall read_ogl_instance_y_10015c00(void*);
float __fastcall read_ogl_instance_z_10015c10(void*);
float __fastcall read_ogl_instance_height_10015c20(void*);
void* __fastcall read_ogl_instance_matrix_10015c30(void*);
void* __fastcall read_ogl_instance_geometry_bounds_10015c40(void*);
void* __fastcall read_ogl_instance_state_10015c50(void*);
bool __fastcall draw_ogl_instance_100224b0(void*);
void __fastcall capture_ogl_instance_100224d0(void*, void*, void*);
bool __fastcall draw_ogl_compiled_instance_10020010(void*);
bool __fastcall test_ogl_atlas_bounds_1004b670(void*, void*, const void*);
bool __fastcall track_ogl_atlas_bounds_1004b7c0(void*, void*, const void*, std::uint8_t*);
void* __cdecl get_ogl_light_depth_pool_10057990();
void* __fastcall take_ogl_scene_tree_node_1000d0e0(void*, void*, std::uint32_t, std::uint32_t, const char*);
void __fastcall sort_ogl_scene_object_10051660(void*, void*, void*);
void __fastcall sort_ogl_scene_region_10051870(void*, void*, void*);
void __fastcall submit_ogl_scene_region_branches_100574f0(void*, void*, void*);
void __fastcall submit_ogl_scene_object_branches_100575c0(void*, void*, void*);
void __fastcall clear_ogl_light_depth_branch_10057200(void*, void*, void*);
void __fastcall clear_ogl_object_depth_branch_10056fb0(void*, void*, void*);
void __fastcall clear_ogl_object_depth_tree_100555e0(void*);
void __fastcall clear_ogl_region_depth_tree_10055690(void*);
void insert_ogl_frame_instance(void* tree, void* instance);
void insert_ogl_frame_region_list_entry(void* tree, void* entry);
void remove_ogl_frame_current_instance(void* tree, void* current);
void clear_ogl_frame_trees(void* instances, void* objects, void* regions);
void __fastcall draw_ogl_shape_10026a50(void*);
void __fastcall draw_ogl_shape_unchecked_10026ac0(void*);
void __fastcall capture_ogl_shape_10026b00(void*, void*, void*);
void __fastcall draw_ogl_shape_pass8_10026bf0(void*);
bool __fastcall draw_ogl_shape_always_10026c20(void*);
void __fastcall capture_ogl_shape_visible_10026c30(void*, void*, void* volatile);
void __fastcall draw_ogl_shape_pass16_10026c90(void*);
void __fastcall draw_ogl_triangle_strip_1002d230(void*);
void __fastcall draw_ogl_triangle_fan_1002d390(void*);
void __fastcall draw_ogl_triangle_list_1002d4f0(void*);
void __fastcall draw_ogl_progressive_mesh_10027fc0(void*);
bool __fastcall test_ogl_progressive_bounds_10028080(void*);
bool __fastcall test_ogl_progressive_bounds_10028090(void*);
void* __fastcall clone_ogl_progressive_mesh_10016ae0(void*);
void __cdecl reset_ogl_atlas_queue_100459f0();
void __cdecl clear_ogl_atlas_queue_10045a00();
void* __fastcall rightmost_ogl_atlas_node_10055270(void*);
const char* __cdecl lookup_ogl_math_function_1005da26(std::uint32_t);
std::uint32_t __cdecl map_ogl_math_error_1005da4b(std::uint32_t);
std::uint32_t __fastcall publish_ogl_view_frustum_10005910(void*);
std::uint32_t __fastcall set_ogl_secondary_view_parameters_10005d10(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall reset_ogl_instance_scalars_1001e3c0(void*);
void __fastcall update_ogl_instance_scalars_1001e330(void*, void*, const double* volatile);
void __cdecl multiply_ogl_atlas_matrix_10058070(void*, const void*, const void*);
std::uint32_t __fastcall read_ogl_atlas_origin_1004b530(void*, void*, void*);
std::uint32_t __fastcall transform_ogl_atlas_point_1004b580(void*, void*, void*, const void*);
void __fastcall transform_ogl_atlas_matrix_1004b5d0(void*, void*, void*, const void*);
std::uint8_t __cdecl draw_ogl_atlas_texture_chain_10048ee0(void*, std::uint32_t);
std::uint8_t __cdecl draw_ogl_atlas_textures_10048e80(std::uint32_t);
void __cdecl set_ogl_atlas_projection_10049ee0(volatile std::uint32_t);
std::uint8_t __fastcall draw_ogl_atlas_list_1004f890(void*);
std::uint8_t __fastcall draw_ogl_atlas_tree_1004f8f0(void*, void*, void*);
std::uint8_t __cdecl draw_ogl_atlas_pass1_1004fa20();
std::uint8_t __cdecl draw_ogl_atlas_pass2_1004faa0();
void __fastcall bind_ogl_plain_vertices_10026cc0(void*);
void __fastcall build_ogl_sphere_coordinates_10026d30(void*);
void __fastcall bind_ogl_plain_coordinates_100271d0(void*, void*, void* volatile, void* volatile);
std::uint8_t __fastcall execute_ogl_atlas_capture_1004fcb0(void*, void*, void* volatile, void* volatile);
std::uint8_t __fastcall draw_ogl_atlas_strip_1004ac20(void*);
std::uint8_t __fastcall draw_ogl_atlas_strip_list_100510f0(void*);
void** __fastcall find_ogl_scalar_registry_10023150(void*, void*, void**, const void*);
std::uint32_t __fastcall read_ogl_scalar_interface_100215a0(void*, void*, void* volatile, void** volatile);
std::uint32_t __fastcall select_ogl_atlas_samples_100425e0(void*, void*, volatile std::uintptr_t, volatile std::uint32_t, volatile std::uint32_t, void* volatile, void** volatile);
std::uint32_t __fastcall select_ogl_instance_samples_100220f0(void*, void*, void*, std::uint32_t, std::uint32_t, void*);
void __fastcall collect_ogl_atlas_item1_1004a100(void*, void*, std::uint32_t);
void __fastcall collect_ogl_atlas_item2_1004a260(void*, void*, std::uint32_t);
void __fastcall collect_ogl_atlas_samples1_1004f980(void*, void*, void* volatile);
void __fastcall collect_ogl_atlas_samples2_1004f9d0(void*, void*, void* volatile);
void __cdecl fill_ogl_atlas_capture_1004fb20();
void __stdcall draw_ogl_atlas_ordered_tree_1004c990(void* volatile, volatile std::uint32_t);
void __fastcall draw_ogl_atlas_far_list_1004cad0(void*, void*, volatile std::uint32_t);
void __fastcall collect_ogl_atlas_queue_10045a40(void*, void*, void* volatile, volatile std::uint32_t, volatile std::uint32_t);
void __stdcall capture_ogl_atlas_tree_1004cd30(void*, volatile std::uint32_t);
void __fastcall capture_ogl_atlas_current_1004d150(void*, void*, volatile std::uint32_t);
void __fastcall draw_ogl_compiled_pass8_1001ffa0(void*);
void __fastcall draw_ogl_compiled_pass16_100201c0(void*);
extern const std::uint8_t ogl_depth_atlas_view_10065f14[];
extern const std::uint8_t ogl_depth_atlas_view_10066058[8];
extern const std::uint8_t ogl_depth_atlas_view_10066674[];
extern const std::uint8_t ogl_depth_atlas_view_10066680[];
extern const std::uint8_t ogl_depth_atlas_view_10066e6c[4];
extern const std::uint8_t ogl_depth_atlas_view_10067100[4];
extern const std::uint8_t ogl_depth_atlas_view_10067104[4];
extern const std::uint8_t ogl_depth_atlas_view_10067108[8];
extern const std::uint8_t ogl_depth_atlas_view_10067110[8];
extern const std::uint8_t ogl_depth_atlas_view_10067118[4];
extern const std::uint8_t ogl_depth_atlas_view_100671ac[4];
extern std::uint8_t ogl_depth_atlas_view_1007240c[4];
extern std::uint8_t ogl_depth_atlas_view_10072410[4];
extern std::uint8_t ogl_depth_atlas_view_10075dbf[];
extern std::uint8_t ogl_depth_atlas_view_10075dc3[];
extern std::uint8_t ogl_depth_atlas_view_100dc3d8[];
extern std::uint8_t ogl_depth_atlas_view_1011cd58[];
extern std::uint8_t ogl_depth_atlas_view_1011cd5a[];
extern std::uint8_t ogl_depth_atlas_view_1012cfe0[];
extern std::uint8_t ogl_depth_atlas_view_1016fa5c[32];
extern std::uint8_t ogl_depth_atlas_view_1017a770[1];
extern std::uint8_t ogl_depth_atlas_view_1017a918[4];
extern std::uint8_t ogl_depth_atlas_view_1017a91c[4];
extern std::uint8_t ogl_depth_atlas_view_1017a920[1];
std::uint32_t __fastcall configure_ogl_atlas_view_10005760(void*, void*);
std::uint32_t __fastcall project_ogl_depth_record_10014d2e(void*, void*, void*, void*, void*);
bool __fastcall capture_ogl_depth_record_10014e9b(void*, void*, void*, void*, void*);
void __fastcall capture_ogl_plain_coordinates_10027380(void*, void*, void*);
std::uint32_t __fastcall prepare_ogl_atlas_capture_1004fbe0(void*, void*, void*);
double __cdecl floor_ogl_atlas_value_1005a15a(double);
double __cdecl report_ogl_atlas_math_error_1005d3c0(std::uint32_t, double, std::uint32_t);
double __cdecl dispatch_ogl_atlas_math_error_1005d414(std::uint32_t, std::uint32_t, double, double, std::uint32_t);
double __cdecl build_ogl_atlas_math_error_1005d976(std::uint32_t, std::uint32_t, double, double, double, std::uint32_t);
void __fastcall build_ogl_depth_coordinates_10026f20(void*, void*, void*);
void __fastcall copy_ogl_curve_endpoints_100435a0(void*, void*, void*, void*);
std::uint32_t __fastcall sample_ogl_polynomial_curve_10043370(void*, void*, std::int32_t, std::uint32_t, void*, void*);
void __fastcall clip_ogl_curve_endpoints_10043740(void*, void*, void*, void*);
void __fastcall clip_ogl_curve_endpoints_10044430(void*, void*, void*, void*);
void __cdecl build_ogl_atlas_basis_1004cc50(void*, const void*);
std::uint32_t __fastcall sample_ogl_clipped_curve_100439b0(void*, void*, std::uint32_t, std::uint32_t, void*, void*);
std::uint32_t __fastcall sample_ogl_clipped_curve_100446a0(void*, void*, std::uint32_t, std::uint32_t, void*, void*);
void __fastcall allocate_ogl_current_atlas_tile_1004d220(void*, void*, std::uint32_t, void*, void*, void*);
void __fastcall allocate_ogl_tree_atlas_tiles_1004ce40(void*, void*, void*, std::uint32_t, void*, void*, void*);


}
