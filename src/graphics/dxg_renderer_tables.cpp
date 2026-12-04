#include "dxg_renderer_dispatch.h"

#include <windows.h>

namespace nr::graphics {

void __cdecl pure_call_10085c1c();
std::uint8_t __fastcall default_false_10005eb0(void*);
void __fastcall default_one_word_10027a10(void*, void*, std::uint32_t);
void __fastcall default_two_words_10033440(void*, void*, std::uint32_t, std::uint32_t);

using Byte = std::uint8_t;
using Int = std::int32_t;
using Word = std::uint32_t;
using ResourceFilter = Byte (__cdecl*)(Word);

// Concrete table providers. Keep these signatures identical to their definitions.
DxgRenderContext* __fastcall create_dxg_render_context_10009620(
    DxgRenderer* renderer, void*, HWND target, Word kind, Byte flags, Byte interval);
DxgRenderContext* __fastcall create_default_dxg_render_context_10009600(DxgRenderer* renderer, void*, HWND target);
void __fastcall delete_dxg_render_context_10009670(DxgRenderer* renderer, void*, DxgRenderContext* context);
Int __fastcall set_dxg_viewport_1000a0d0(DxgRenderer* renderer, void*, Word x, Word y, Word width, Word height);
void __fastcall get_dxg_viewport_1000a140(
    DxgRenderer* renderer, void*, Word* x, Word* y, Word* width, Word* height);
void __fastcall set_dxg_scissor_origin_1000a170(DxgRenderer* renderer, void*, Word x, Word y);
void __fastcall get_dxg_scissor_origin_1000a190(DxgRenderer* renderer, void*, void* origin);
Int __fastcall is_dxg_current_context_100097f0(DxgRenderer* renderer, void*, DxgRenderContext* context);
DxgRenderContext* __fastcall get_dxg_current_context_10009810(DxgRenderer* renderer);
Int __fastcall dxg_context_has_window_10009820(DxgRenderer*, void*, DxgRenderContext* context, void* window);
Int __fastcall dispatch_dxg_context_window_10009840(DxgRenderer*, void*, DxgRenderContext* context, void* window);
Int __fastcall get_dxg_display_adapter_1000bbb5(DxgRenderer* renderer, void*, void** result);
Int __fastcall create_dxg_basic_adapter_10014760(DxgRenderer*, void*, void** result);
void __fastcall configure_dxg_window_1000baab(DxgRenderer* renderer, void*, Byte retry, void* window, Word adapter,
    Word width, Word height, Word depth, Byte messageThread, Byte fullscreen);
void __fastcall set_dxg_renderer_callbacks_1000da40(DxgRenderer* renderer, void*, DxgRendererSlot first,
    DxgRendererSlot second, DxgRendererSlot third);
DxgRenderContext* __fastcall transition_dxg_display_1000bb00(DxgRenderer* renderer, void*, void* modeRecord);
Int __fastcall request_dxg_display_state_1000bb77(DxgRenderer* renderer);
void __fastcall present_dxg_frame_10009d50(DxgRenderer* renderer, void*, Byte clear, const Byte* color);
Int __fastcall clear_dxg_buffers_10009e80(DxgRenderer* renderer, void*, Byte flags, const void* rgba, float depth);
void __fastcall set_dxg_scissor_1000a1b0(DxgRenderer* renderer, void*, Word x, Word y, Word width, Word height);
void __fastcall get_dxg_scissor_1000a1e0(DxgRenderer* renderer, void*, Word* x, Word* y, Word* width, Word* height);
void __fastcall set_dxg_immediate_color_1000a240(DxgRenderer*, void*, const void* color);
void __fastcall draw_dxg_lines3_1000a280(DxgRenderer*, void*, Int count, const void* indices, const void*
    positions);
void __fastcall draw_dxg_lines2_1000a400(DxgRenderer*, void*, Int count, const void* indices, const void*
    positions);
void __fastcall draw_dxg_loop3_1000a570(DxgRenderer* renderer, void*, Int count, const void* vertices);
void __fastcall draw_dxg_loop2_1000a590(DxgRenderer* renderer, void*, Int count, const void* vertices);
void __fastcall draw_dxg_strip2_1000a5b0(DxgRenderer*, void*, Int count, const void* positions);
void __fastcall begin_dxg_lines_1000a710(DxgRenderer*, void*, Byte first, Byte second);
void __fastcall end_dxg_lines_1000a770(DxgRenderer*);
void __fastcall submit_dxg_vertices2_1000a780(DxgRenderer*, void*, Int count, const void* positions);
void __fastcall draw_dxg_textured_quads_1000a8a0(DxgRenderer*, void*, Int, const void*, const void*, const void*);
void __fastcall draw_dxg_integer_line_1000a8b0(DxgRenderer* renderer, void*, Int x0, Int y0, Int x1, Int y1, const
    void* color);
void __fastcall fill_dxg_integer_rectangle_1000aa70(DxgRenderer* renderer, void*, Int left, Int top, Int width, Int
    height, const void* color);
void __fastcall draw_dxg_bitmap_text_1000e190(DxgRenderer* renderer, void*, Int x, Int y, const Byte* text, Word
    color, Word);
Int __fastcall create_dxg_convex_region_1000ba9c(DxgRenderer*, void*, void**);
Int __fastcall create_dxg_point_light_10017110(void*, void*, void** result);
Int __fastcall create_dxg_infinite_light_10016fb0(void*, void*, void** result);
Int __fastcall create_dxg_session_resource_10011700(DxgRenderer*, void*, void** result);
void __fastcall apply_dxg_draw_settings_1001d720(DxgRenderer* renderer, void*, const void* profile);
void* __fastcall get_dxg_draw_settings_1001d7a0(DxgRenderer*);
void __fastcall set_dxg_texture_budget_1001d7b0(DxgRenderer*, void*, double fraction);
double __fastcall get_dxg_texture_budget_1001d850(DxgRenderer*);
double __fastcall query_dxg_texture_budget_1001d8b0(DxgRenderer* renderer);
void __fastcall set_dxg_lod_1001d8c0(DxgRenderer*, void*, double factor);
float __fastcall get_dxg_lod_1001d900(DxgRenderer*);
Word __fastcall get_dxg_texture_budget_kib_1001d910(DxgRenderer*);
Word __fastcall dxg_texture_stages_1001d920(DxgRenderer*);
Word __fastcall dxg_texture_stage_limit_1001d930(DxgRenderer*);
Word __fastcall dxg_texture_capability_flags_1001d940(DxgRenderer*);
Byte __fastcall dxg_texture_capability_1001d950(DxgRenderer*);
Byte __fastcall dxg_texture_capability_1001d960(DxgRenderer*);
Word __fastcall dxg_texture_operation_flags_1001d970(DxgRenderer*);
Byte __fastcall dxg_texture_capability_1001d980(DxgRenderer*);
void __fastcall dxg_set_texture_priority_1003d8c0(DxgRenderer* renderer, void*, Word priority_bits, Byte mode);
float __fastcall dxg_texture_priority_1003d8e0(DxgRenderer*);
Word __fastcall lookup_dxg_texture_1003db40(DxgRenderer*, void*, void** output, const char* name, Byte restore);
void __fastcall set_dxg_window_flag_1000da70(DxgRenderer*, void*, Byte value);
Byte __fastcall get_dxg_window_flag_1000da80(DxgRenderer*);
Word __fastcall create_dxg_scene_10021360(DxgRenderer* renderer, void*, void** result, void* descriptor, Word first,
    Word second, Word mode);
Word __fastcall compile_dxg_world_100216d0(DxgRenderer* renderer, void*, void* descriptor, void** result, Word
    clear_cache, Word first, Word second);
Int __fastcall detach_dxg_resource_instance_10021920(DxgRenderer*, void*, Byte* scene, void* instance);
void* __fastcall get_dxg_resource_child_view_10021a70(DxgRenderer*, void*, void* instance);
Int __fastcall find_dxg_resource_child_10021aa0(DxgRenderer*, void*, void* instance, const char* name, void**
    result);
Int __fastcall get_dxg_resource_bounds_10021ad0(DxgRenderer*, void*, void* instance, void* outputs);
Int __fastcall attach_dxg_scene_resource_10021ca0(DxgRenderer*, void*, Byte* scene, void* resource);
Int __fastcall detach_dxg_scene_resource_10021cd0(DxgRenderer*, void*, Byte* scene, void* resource);
Word __fastcall get_dxg_renderer_atlas_1000dba0(DxgRenderer*);
void __fastcall set_dxg_renderer_atlas_1000dbb0(DxgRenderer*, void*, Word value);
Byte __fastcall dxg_supports_gamma_1000ca9a(DxgRenderer* renderer);
void __fastcall restore_dxg_gamma_1000cc6b(DxgRenderer* renderer);
float __fastcall get_dxg_gamma_1000dbc0(DxgRenderer*);
void __fastcall set_dxg_gamma_1000dbd0(DxgRenderer* renderer, void*, Word value);
float __fastcall get_dxg_brightness_1000dbf0(DxgRenderer*);
void __fastcall set_dxg_brightness_1000dc00(DxgRenderer* renderer, void*, Word value);
void __fastcall dxg_apply_pass_1000b49f(DxgRenderer*, void*, Byte* pass);
void __fastcall dxg_apply_pass_1000b47b(DxgRenderer*, void*, Byte* pass);
Word __fastcall dxg_bind_scene_texture_100099b0(DxgRenderer* renderer, void*, void* texture_interface);
void __fastcall dxg_reset_scene_stages_100099e0(DxgRenderer*);
void __fastcall minimize_dxg_window_10009f30(DxgRenderer* renderer, void*, Byte restore);
Byte __fastcall get_dxg_renderer_flag_1000da90(DxgRenderer*);
Byte __fastcall dxg_has_multiple_anisotropy_levels_1000ccb4(DxgRenderer*);
float __fastcall get_dxg_renderer_rate_1000ccf2(DxgRenderer*);
void __fastcall set_dxg_renderer_angle_1000cd07(DxgRenderer* renderer, void*, Word bits);
void __fastcall set_dxg_renderer_flag_1000daa0(DxgRenderer*, void*, Byte value);
void __fastcall set_dxg_renderer_flag_1000dab0(DxgRenderer*, void*, Byte value);
void __fastcall set_dxg_renderer_word_1000dac0(DxgRenderer*, void*, Word value);
void __fastcall set_dxg_renderer_flag_1000dad0(DxgRenderer*, void*, Byte value);
void __fastcall set_dxg_renderer_word_1000dae0(DxgRenderer*, void*, Word value);
Word __fastcall dxg_texture_bump_format_1000cd57(DxgRenderer*);
Byte __fastcall default_true_10005ef0(void*);
void __fastcall set_dxg_child_mode_1000d640(DxgRenderer* renderer, void*, Word value);
void __fastcall set_dxg_renderer_word_1000daf0(DxgRenderer*, void*, Word value);
void __fastcall set_dxg_renderer_flag_1000db00(DxgRenderer*, void*, Byte value);
void __fastcall set_dxg_renderer_word_1000db10(DxgRenderer*, void*, Word value);
void __fastcall set_dxg_renderer_word_1000db20(DxgRenderer*, void*, Word value);
void __fastcall set_dxg_texture_dimensions_1000d3e5(DxgRenderer* renderer, void*, Word width, Word height);
void __fastcall set_dxg_texture_quantum_1000d528(DxgRenderer* renderer, void*, Word quantum);
void __fastcall set_dxg_renderer_flag_1000db30(DxgRenderer*, void*, Byte value);
void __fastcall set_dxg_renderer_word_1000db40(DxgRenderer*, void*, Word value);
void __fastcall set_dxg_renderer_word_1000db50(DxgRenderer*, void*, Word value);
void __fastcall set_dxg_renderer_word_1000db60(DxgRenderer*, void*, Word value);
void __fastcall set_dxg_renderer_flag_1000db70(DxgRenderer*, void*, Byte value);
Int __fastcall dxg_supports_four_texture_stages_1000d684(DxgRenderer*);
Byte __fastcall get_dxg_renderer_flag_1000db80(DxgRenderer*);
void __fastcall set_dxg_renderer_flag_1000db90(DxgRenderer*, void*, Byte value);
Byte __fastcall dxg_texture_depth_capability_1000d720(DxgRenderer*);
void __fastcall set_dxg_renderer_word_1000d694(DxgRenderer*, void*, Word value);
void __fastcall set_dxg_renderer_word_1000d6ad(DxgRenderer*, void*, Word value);
void __fastcall set_dxg_resource_filter_1000d735(DxgRenderer*, void*, ResourceFilter filter);
void __fastcall set_dxg_surface_rate_1000d74e(DxgRenderer*, void*, Word value);
float __fastcall get_dxg_surface_rate_1000d763(DxgRenderer*);
void __fastcall set_dxg_projection_1000d774(DxgRenderer*, void*, Word value);
float __fastcall get_dxg_projection_1000d78d(DxgRenderer*);
DxgRenderContext* __fastcall get_dxg_scissor_context_1000da30(DxgRenderer*);
Word __fastcall create_dxg_resource_view_10005b20(DxgRenderer* renderer, void*, void** output);
Byte __fastcall get_dxg_renderer_flag_1000da60(DxgRenderer*);

// Strong dependencies: the native functions below still need C++ providers.
// Fastcall puts the receiver in ECX and leaves the native stack arguments in place.
void __fastcall draw_dxg_noise_overlay_1000b6f6(DxgRenderer*, void*, Int x, Int y, Int width, Int height);
Word __fastcall create_dxg_perspective_view_10004240(DxgRenderer*, void*, void** result);
Word __fastcall create_dxg_orthographic_view_100052c0(DxgRenderer*, void*, void** result);
Word __fastcall analyze_dxg_display_1001da00(DxgRenderer*, void*, void* previous_mode, void* next_mode, Byte force);
Word __fastcall initialize_dxg_profile_1001d990(DxgRenderer*);
Word __fastcall bind_dxg_texture_1003d8f0(DxgRenderer*, void*, void** output, const void* descriptor, Byte restore);
Word __fastcall reconcile_dxg_resource_textures_1003e3a0(DxgRenderer*, void*, void* resource, Byte force);
void __fastcall warm_dxg_renderer_textures_1000bc2b(DxgRenderer*);
Word __fastcall create_dxg_unused_resource_interface_100349d0(
    DxgRenderer*, void*, Word width, Word height, void** output, Byte flag);
Word __fastcall acquire_dxg_resource_interface_100349a0(DxgRenderer*, void*, void** output, const void* packet);
Word __fastcall load_dxg_named_resource_10034b50(DxgRenderer*, void*, void** output, const void* packet);
Word __fastcall create_dxg_scene_resource_10058400(DxgRenderer*, void*, void** output, void* descriptor);
Word __fastcall create_dxg_resource_instance_10021840(
    DxgRenderer*, void*, void* scene, void* resource, void** output);
Word __fastcall open_dxg_track_detail_10021950(DxgRenderer*, void*, void* descriptor, void** output, Byte compile);
void* __stdcall create_dxg_compiled_track_1000ac30(Byte* scene, void* descriptor, Word tag, void* previous);
long double __fastcall sample_dxg_path_1000ac50(DxgRenderer*, void*, const void* segment, float distance, void* sample);
Word __fastcall save_dxg_screenshot_1000c55a(DxgRenderer*, void*, const char* path);
Byte __fastcall reset_dxg_context_device_10009d30(DxgRenderer*);

Word __stdcall detach_dxg_compiled_track_1000b454(Byte* scene, void* view);

namespace {

void* __fastcall default_renderer_value_10006060(DxgRenderer*) { return nullptr; }
float __fastcall default_renderer_scale_1000da00(DxgRenderer*) { return 0.0f; }
float __fastcall default_renderer_rate_1000da10(DxgRenderer*) { return 30.0f; }
float __fastcall default_renderer_interval_1000da20(DxgRenderer*) { return 1000.0f; }

} // namespace

#define DXG_SLOT(name) reinterpret_cast<DxgRendererSlot>(name)
#define PURE pure_call_10085c1c
#define FALSE_SLOT DXG_SLOT(default_false_10005eb0)
#define IGNORE_WORD DXG_SLOT(default_one_word_10027a10)

// 10097018: the concrete table contains 136 distinct function addresses.
const DxgRendererDispatch<136> dxg_renderer_table_10097018{{
    DXG_SLOT(create_dxg_render_context_10009620), // 0
    DXG_SLOT(create_default_dxg_render_context_10009600), // 1
    DXG_SLOT(delete_dxg_render_context_10009670), // 2
    DXG_SLOT(set_dxg_viewport_1000a0d0), // 3
    DXG_SLOT(get_dxg_viewport_1000a140), // 4
    DXG_SLOT(set_dxg_scissor_origin_1000a170), // 5
    DXG_SLOT(get_dxg_scissor_origin_1000a190), // 6
    DXG_SLOT(set_dxg_renderer_context_100096a0), // 7
    DXG_SLOT(is_dxg_current_context_100097f0), // 8
    DXG_SLOT(get_dxg_current_context_10009810), // 9
    DXG_SLOT(dxg_context_has_window_10009820), // 10
    DXG_SLOT(dispatch_dxg_context_window_10009840), // 11
    DXG_SLOT(get_dxg_display_adapter_1000bbb5), // 12
    DXG_SLOT(create_dxg_basic_adapter_10014760), // 13
    DXG_SLOT(configure_dxg_window_1000baab), // 14
    DXG_SLOT(set_dxg_renderer_callbacks_1000da40), // 15
    DXG_SLOT(transition_dxg_display_1000bb00), // 16
    DXG_SLOT(request_dxg_display_state_1000bb77), // 17
    DXG_SLOT(present_dxg_frame_10009d50), // 18
    DXG_SLOT(clear_dxg_buffers_10009e80), // 19
    DXG_SLOT(set_dxg_scissor_1000a1b0), // 20
    DXG_SLOT(get_dxg_scissor_1000a1e0), // 21
    DXG_SLOT(set_dxg_immediate_color_1000a240), // 22
    DXG_SLOT(draw_dxg_lines3_1000a280), // 23
    DXG_SLOT(draw_dxg_lines2_1000a400), // 24
    DXG_SLOT(draw_dxg_loop3_1000a570), // 25
    DXG_SLOT(draw_dxg_loop2_1000a590), // 26
    DXG_SLOT(draw_dxg_strip2_1000a5b0), // 27
    DXG_SLOT(begin_dxg_lines_1000a710), // 28
    DXG_SLOT(end_dxg_lines_1000a770), // 29
    DXG_SLOT(submit_dxg_vertices2_1000a780), // 30
    DXG_SLOT(draw_dxg_textured_quads_1000a8a0), // 31
    DXG_SLOT(draw_dxg_integer_line_1000a8b0), // 32
    DXG_SLOT(fill_dxg_integer_rectangle_1000aa70), // 33
    DXG_SLOT(draw_dxg_noise_overlay_1000b6f6), // 34
    DXG_SLOT(draw_dxg_bitmap_text_1000e190), // 35
    DXG_SLOT(create_dxg_convex_region_1000ba9c), // 36
    DXG_SLOT(create_dxg_perspective_view_10004240), // 37
    DXG_SLOT(create_dxg_orthographic_view_100052c0), // 38
    DXG_SLOT(create_dxg_point_light_10017110), // 39
    DXG_SLOT(create_dxg_infinite_light_10016fb0), // 40
    DXG_SLOT(create_dxg_session_resource_10011700), // 41
    DXG_SLOT(apply_dxg_draw_settings_1001d720), // 42
    DXG_SLOT(get_dxg_draw_settings_1001d7a0), // 43
    DXG_SLOT(set_dxg_texture_budget_1001d7b0), // 44
    DXG_SLOT(get_dxg_texture_budget_1001d850), // 45
    DXG_SLOT(query_dxg_texture_budget_1001d8b0), // 46
    DXG_SLOT(set_dxg_lod_1001d8c0), // 47
    DXG_SLOT(get_dxg_lod_1001d900), // 48
    DXG_SLOT(get_dxg_texture_budget_kib_1001d910), // 49
    DXG_SLOT(dxg_texture_stages_1001d920), // 50
    DXG_SLOT(dxg_texture_stage_limit_1001d930), // 51
    DXG_SLOT(dxg_texture_capability_flags_1001d940), // 52
    DXG_SLOT(dxg_texture_capability_1001d950), // 53
    DXG_SLOT(dxg_texture_capability_1001d960), // 54
    DXG_SLOT(dxg_texture_operation_flags_1001d970), // 55
    DXG_SLOT(dxg_texture_capability_1001d980), // 56
    DXG_SLOT(analyze_dxg_display_1001da00), // 57
    DXG_SLOT(initialize_dxg_profile_1001d990), // 58
    DXG_SLOT(dxg_set_texture_priority_1003d8c0), // 59
    DXG_SLOT(dxg_texture_priority_1003d8e0), // 60
    DXG_SLOT(bind_dxg_texture_1003d8f0), // 61
    DXG_SLOT(lookup_dxg_texture_1003db40), // 62
    DXG_SLOT(reconcile_dxg_resource_textures_1003e3a0), // 63
    DXG_SLOT(set_dxg_window_flag_1000da70), // 64
    DXG_SLOT(get_dxg_window_flag_1000da80), // 65
    DXG_SLOT(warm_dxg_renderer_textures_1000bc2b), // 66
    DXG_SLOT(create_dxg_unused_resource_interface_100349d0), // 67
    DXG_SLOT(acquire_dxg_resource_interface_100349a0), // 68
    DXG_SLOT(load_dxg_named_resource_10034b50), // 69
    DXG_SLOT(create_dxg_scene_10021360), // 70
    DXG_SLOT(create_dxg_scene_resource_10058400), // 71
    DXG_SLOT(compile_dxg_world_100216d0), // 72
    DXG_SLOT(create_dxg_resource_instance_10021840), // 73
    DXG_SLOT(detach_dxg_resource_instance_10021920), // 74
    DXG_SLOT(get_dxg_resource_child_view_10021a70), // 75
    DXG_SLOT(find_dxg_resource_child_10021aa0), // 76
    DXG_SLOT(get_dxg_resource_bounds_10021ad0), // 77
    DXG_SLOT(open_dxg_track_detail_10021950), // 78
    DXG_SLOT(attach_dxg_scene_resource_10021ca0), // 79
    DXG_SLOT(detach_dxg_scene_resource_10021cd0), // 80
    DXG_SLOT(create_dxg_compiled_track_1000ac30), // 81
    DXG_SLOT(sample_dxg_path_1000ac50), // 82
    DXG_SLOT(detach_dxg_compiled_track_1000b454), // 83
    DXG_SLOT(save_dxg_screenshot_1000c55a), // 84
    DXG_SLOT(get_dxg_renderer_atlas_1000dba0), // 85
    DXG_SLOT(set_dxg_renderer_atlas_1000dbb0), // 86
    DXG_SLOT(dxg_supports_gamma_1000ca9a), // 87
    DXG_SLOT(restore_dxg_gamma_1000cc6b), // 88
    DXG_SLOT(get_dxg_gamma_1000dbc0), // 89
    DXG_SLOT(set_dxg_gamma_1000dbd0), // 90
    DXG_SLOT(get_dxg_brightness_1000dbf0), // 91
    DXG_SLOT(set_dxg_brightness_1000dc00), // 92
    DXG_SLOT(dxg_apply_pass_1000b49f), // 93
    DXG_SLOT(dxg_apply_pass_1000b47b), // 94
    DXG_SLOT(dxg_bind_scene_texture_100099b0), // 95
    DXG_SLOT(dxg_reset_scene_stages_100099e0), // 96
    DXG_SLOT(minimize_dxg_window_10009f30), // 97
    DXG_SLOT(get_dxg_renderer_flag_1000da90), // 98
    DXG_SLOT(dxg_has_multiple_anisotropy_levels_1000ccb4), // 99
    DXG_SLOT(get_dxg_renderer_rate_1000ccf2), // 100
    DXG_SLOT(set_dxg_renderer_angle_1000cd07), // 101
    DXG_SLOT(set_dxg_renderer_flag_1000daa0), // 102
    DXG_SLOT(set_dxg_renderer_flag_1000dab0), // 103
    DXG_SLOT(set_dxg_renderer_word_1000dac0), // 104
    DXG_SLOT(set_dxg_renderer_flag_1000dad0), // 105
    DXG_SLOT(set_dxg_renderer_word_1000dae0), // 106
    DXG_SLOT(dxg_texture_bump_format_1000cd57), // 107
    DXG_SLOT(default_true_10005ef0), // 108
    DXG_SLOT(set_dxg_child_mode_1000d640), // 109
    DXG_SLOT(set_dxg_renderer_word_1000daf0), // 110
    DXG_SLOT(set_dxg_renderer_flag_1000db00), // 111
    DXG_SLOT(set_dxg_renderer_word_1000db10), // 112
    DXG_SLOT(set_dxg_renderer_word_1000db20), // 113
    DXG_SLOT(set_dxg_texture_dimensions_1000d3e5), // 114
    DXG_SLOT(set_dxg_texture_quantum_1000d528), // 115
    DXG_SLOT(set_dxg_renderer_flag_1000db30), // 116
    DXG_SLOT(set_dxg_renderer_word_1000db40), // 117
    DXG_SLOT(set_dxg_renderer_word_1000db50), // 118
    DXG_SLOT(set_dxg_renderer_word_1000db60), // 119
    DXG_SLOT(set_dxg_renderer_flag_1000db70), // 120
    DXG_SLOT(dxg_supports_four_texture_stages_1000d684), // 121
    DXG_SLOT(get_dxg_renderer_flag_1000db80), // 122
    DXG_SLOT(set_dxg_renderer_flag_1000db90), // 123
    DXG_SLOT(dxg_texture_depth_capability_1000d720), // 124
    DXG_SLOT(set_dxg_renderer_word_1000d694), // 125
    DXG_SLOT(set_dxg_renderer_word_1000d6ad), // 126
    DXG_SLOT(set_dxg_resource_filter_1000d735), // 127
    DXG_SLOT(set_dxg_surface_rate_1000d74e), // 128
    DXG_SLOT(get_dxg_surface_rate_1000d763), // 129
    DXG_SLOT(set_dxg_projection_1000d774), // 130
    DXG_SLOT(get_dxg_projection_1000d78d), // 131
    DXG_SLOT(get_dxg_scissor_context_1000da30), // 132
    DXG_SLOT(reset_dxg_context_device_10009d30), // 133
    DXG_SLOT(create_dxg_resource_view_10005b20), // 134
    DXG_SLOT(get_dxg_renderer_flag_1000da60), // 135
}};

// 10097238: construction installs this table before the concrete table.
const DxgRendererDispatch<132> dxg_renderer_base_table_10097238{{
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    FALSE_SLOT, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, FALSE_SLOT, DXG_SLOT(default_renderer_scale_1000da00),
    IGNORE_WORD, IGNORE_WORD, IGNORE_WORD,
    IGNORE_WORD, IGNORE_WORD, IGNORE_WORD, DXG_SLOT(default_renderer_value_10006060),
    FALSE_SLOT, IGNORE_WORD, IGNORE_WORD, IGNORE_WORD,
    IGNORE_WORD, IGNORE_WORD, DXG_SLOT(default_two_words_10033440), IGNORE_WORD,
    IGNORE_WORD, IGNORE_WORD, IGNORE_WORD, IGNORE_WORD,
    IGNORE_WORD, FALSE_SLOT, FALSE_SLOT, IGNORE_WORD, FALSE_SLOT,
    IGNORE_WORD, IGNORE_WORD, IGNORE_WORD,
    IGNORE_WORD, DXG_SLOT(default_renderer_rate_1000da10), IGNORE_WORD,
    DXG_SLOT(default_renderer_interval_1000da20),
}};

#undef IGNORE_WORD
#undef FALSE_SLOT
#undef PURE
#undef DXG_SLOT

} // namespace nr::graphics
