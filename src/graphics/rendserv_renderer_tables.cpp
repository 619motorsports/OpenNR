#include "../platform/msvc_alias.h"
#include "rendserv_renderer_state.h"
#include "rendserv_viewport_draw.h"

namespace nr::graphics {
using Word = std::uint32_t;
using Int = std::int32_t;
using Byte = std::uint8_t;

extern "C" {
void* __fastcall rendserv_create_selection_10006060(RendservRenderer*, void*, HWND, Word, Word, Word);
void* __fastcall rendserv_create_window_selection_10006040(RendservRenderer*, void*, HWND);
void __fastcall rendserv_renderer_delete_selection_100060a0(RendservRenderer*, void*, void*);
void __fastcall rendserv_set_viewport_100063a0(RendservRenderer*, void*, Word, Word, Word, Word);
void __fastcall rendserv_get_viewport_100063d0(const RendservRenderer*, void*, volatile Word*, volatile Word*,
                                             volatile Word*, volatile Word*);
void __fastcall rendserv_set_origin_10006400(RendservRenderer*, void*, Word, Word);
void __fastcall rendserv_get_origin_10006420(const RendservRenderer*, void*, volatile Word*);
Int __fastcall rendserv_renderer_select_100060c0(RendservRenderer*, void*, void*);
bool __fastcall rendserv_is_selection_10006140(const RendservRenderer*, void*, const void*);
void* __fastcall rendserv_get_selection_10006160(const RendservRenderer*);
bool __fastcall rendserv_selection_has_window_10006170(void*, void*, const GdiSelection*, HWND);
Int __fastcall rendserv_selection_mode_available_10006190(RendservRenderer*, void*, unsigned, unsigned);
Int __fastcall rendserv_renderer_get_gdi_10006a40(RendservRenderer*, void*, void**);
Int __fastcall rendserv_get_driver_names_10009f30(RendservRenderer*, void*, void**);
void __fastcall rendserv_configure_mode_10006990(
    RendservRenderer*, void*, Word, Word, Word, Word, Word, Word, Word, Word);
void __fastcall rendserv_set_state_providers_10006cb0(RendservRenderer*, void*, StateDefaults, ValueDefaults, Word);
void* __fastcall rendserv_change_selection_mode_100069d0(RendservRenderer*, void*, GdiMode*);
Int __fastcall rendserv_renderer_close_selection_10006a30();
void __fastcall rendserv_skip_mode_10006360(RendservRenderer*, void*, Word, Word, Word);
void __fastcall rendserv_get_clip_10006470(const RendservRenderer*, void*, volatile Word*, volatile Word*,
                                         volatile Word*, volatile Word*);
void __fastcall rendserv_set_draw_color_100064d0(void*, void*, const Word*);
void __fastcall rendserv_skip_100064e0(RendservRenderer*, void*, Word, Word, Word);
void __fastcall rendserv_skip_100064f0(RendservRenderer*, void*, Word, Word, Word);
void __fastcall rendserv_forward_10006500(RendservRenderer*, void*, Word, Word);
void __fastcall rendserv_forward_10006520(RendservRenderer*, void*, Word, Word);
void __fastcall rendserv_skip_10006540(RendservRenderer*, void*, Word, Word);
void __fastcall rendserv_skip_10006550(RendservRenderer*, void*, Word, Word);
void __fastcall rendserv_skip_10006560(RendservRenderer*);
void __fastcall rendserv_skip_10006570(RendservRenderer*, void*, Word, Word);
void __fastcall rendserv_skip_10006580(RendservRenderer*, void*, Word, Word, Word, Word);
void __fastcall rendserv_skip_10006970(RendservRenderer*, void*, Word, Word, Word, Word);
Word __fastcall rendserv_zero_10006980(RendservRenderer*, void*, Word);
Word __fastcall rendserv_create_perspective_camera_10004200(RendservRenderer*, void*, void**);
Word __fastcall rendserv_create_orthographic_camera_100049a0(RendservRenderer*, void*, void**);
Word __fastcall rendserv_fixed_limit_10006ce0(RendservRenderer*);
Word __fastcall rendserv_get_mode_word_1000fc30(RendservRenderer*);
Word __fastcall rendserv_get_mode_from_table_10006cf0(RendservRenderer*);
Word __fastcall rendserv_one_1000fca0(RendservRenderer*, void*, Word, Word, Word);
Word __fastcall rendserv_one_1000fc90(RendservRenderer*);
void __fastcall rendserv_asset_notify_1001ab10(RendservRenderer*, void*, Word, Word);
float __fastcall rendserv_asset_time_1001ab20(RendservRenderer*, void*);
Word __fastcall rendserv_asset_acquire_1001ab30(RendservRenderer*, void*, void**, const void*, Word);
Word __fastcall rendserv_asset_lookup_1001ad00(RendservRenderer*, void*, void**, const char*, Word);
Word __fastcall rendserv_asset_validate_1001b010(RendservRenderer*, void*, Word, Word);
void __fastcall rendserv_skip_device_10006a90(RendservRenderer*);
Word __fastcall rendserv_create_pixel_asset_10017dd0(RendservRenderer*, void*, Int, Int, void*, void*);
Word __fastcall rendserv_open_pixel_asset_10017da0(RendservRenderer*, void*, void**, void*);
Word __fastcall rendserv_open_pixel_asset_10017f10(RendservRenderer*, void*, void**, void*);
Word __fastcall rendserv_compile_gfx_object_100104c0(RendservRenderer*, void*, void**, void*, Word, Word, Word);
Word __fastcall rendserv_create_scene_10025440(RendservRenderer*, void*, void**, Word);
Word __fastcall rendserv_compile_static_object_100107f0(RendservRenderer*, void*, void*, void**, Word, Word, Word);
Word __fastcall rendserv_scene_add_tso_10010950(RendservRenderer*, void*, void*, void*, void**);
Word __fastcall rendserv_scene_remove_tso_10010a20(RendservRenderer*, void*, void*, void*);
void* __fastcall rendserv_scene_get_transform_10010b60(RendservRenderer*, void*, void*);
Word __fastcall rendserv_scene_find_tso_10010b90(RendservRenderer*, void*, void*, const char*, void**);
Word __fastcall rendserv_scene_get_corners_10010bc0(RendservRenderer*, void*, void*, double* const*);
Word __fastcall rendserv_compile_track_detail_10010a50(RendservRenderer*, void*, void*, void**, Word);
Word __fastcall rendserv_scene_add_detail_10010d90(RendservRenderer*, void*, void*, void*);
Word __fastcall rendserv_scene_remove_detail_10010dc0(RendservRenderer*, void*, void*, void*);
Word __fastcall rendserv_zero_10006920(RendservRenderer*, void*, Word, Word, Word, Word);
float __fastcall rendserv_unit_10006930(RendservRenderer*, void*, Word, Word, Word);
void __fastcall rendserv_skip_10006940(RendservRenderer*, void*, Word, Word);
Word __fastcall rendserv_zero_10006ab0(RendservRenderer*, void*, Word);
Word __fastcall rendserv_get_state_word_10006d10(const RendservRenderer*);
void __fastcall rendserv_set_state_word_10006d20(RendservRenderer*, void*, Word);
void __cdecl rendserv_noop_10004e10();
float __fastcall rendserv_get_scale_10006d30(const RendservRenderer*);
void __fastcall rendserv_set_scale_10006d40(RendservRenderer*, void*, Word);
float __fastcall rendserv_get_bias_10006d50(const RendservRenderer*);
void __fastcall rendserv_set_bias_10006d60(RendservRenderer*, void*, Word);
void __fastcall rendserv_skip_10006960(RendservRenderer*, void*, Word);
void __fastcall rendserv_skip_10006950(RendservRenderer*, void*, Word);
Word __fastcall rendserv_one_100061a0(RendservRenderer*, void*, Word);
void __fastcall rendserv_discard_mode_resources_100061b0(RendservRenderer*);
void __fastcall rendserv_skip_10006380(RendservRenderer*, void*, Word);
Byte __fastcall rendserv_renderer_flag_10006d00(const RendservRenderer*);
void* __fastcall rendserv_selected_surface_10006ca0(const RendservRenderer*);
Byte __fastcall rendserv_renderer_flag_10006cd0(const RendservRenderer*);
}

extern "C" void __cdecl rendserv_pure_call_10029160();
extern "C" void __fastcall rendserv_ignore_word_10026f50(void*, void*, std::uint32_t) {}
extern "C" bool __fastcall rendserv_false_10004df0() { return false; }
extern "C" std::uint32_t __fastcall rendserv_zero_word_10004e00() { return 0; }

namespace {
// The native base table distinguishes the result width and stack cleanup.
float __fastcall default_depth_10026f60() { return 0.0f; }
void __fastcall ignore_two_words_10026f70(void*, void*, std::uint32_t, std::uint32_t) {}
float __fastcall minimum_range_10006c80() { return 30.0f; }
float __fastcall maximum_range_10006c90() { return 1000.0f; }
} // namespace

#define PURE reinterpret_cast<const void*>(&rendserv_pure_call_10029160)
#define FALSE_BYTE reinterpret_cast<const void*>(&rendserv_false_10004df0)
#define ZERO_WORD reinterpret_cast<const void*>(&rendserv_zero_word_10004e00)
#define SKIP_WORD reinterpret_cast<const void*>(&rendserv_ignore_word_10026f50)
#define DEPTH_DEFAULT reinterpret_cast<const void*>(&default_depth_10026f60)
#define SKIP_TWO reinterpret_cast<const void*>(&ignore_two_words_10026f70)
#define RANGE_MIN reinterpret_cast<const void*>(&minimum_range_10006c80)
#define RANGE_MAX reinterpret_cast<const void*>(&maximum_range_10006c90)

#define METHOD(function) reinterpret_cast<const void*>(&function)

// rendserv.dll 100344A8..100346BF.
extern "C" const void* const rendserv_renderer_table_100344a8[] = {
    METHOD(rendserv_create_selection_10006060),
    METHOD(rendserv_create_window_selection_10006040),
    METHOD(rendserv_renderer_delete_selection_100060a0),
    METHOD(rendserv_set_viewport_100063a0),
    METHOD(rendserv_get_viewport_100063d0),
    METHOD(rendserv_set_origin_10006400),
    METHOD(rendserv_get_origin_10006420),
    METHOD(rendserv_renderer_select_100060c0),
    METHOD(rendserv_is_selection_10006140),
    METHOD(rendserv_get_selection_10006160),
    METHOD(rendserv_selection_has_window_10006170),
    METHOD(rendserv_selection_mode_available_10006190),
    METHOD(rendserv_renderer_get_gdi_10006a40),
    METHOD(rendserv_get_driver_names_10009f30),
    METHOD(rendserv_configure_mode_10006990),
    METHOD(rendserv_set_state_providers_10006cb0),
    METHOD(rendserv_change_selection_mode_100069d0),
    METHOD(rendserv_renderer_close_selection_10006a30),
    METHOD(rendserv_present_10006240),
    METHOD(rendserv_skip_mode_10006360),
    METHOD(rendserv_set_clip_10006440),
    METHOD(rendserv_get_clip_10006470),
    METHOD(rendserv_set_draw_color_100064d0),
    METHOD(rendserv_skip_100064e0),
    METHOD(rendserv_skip_100064f0),
    METHOD(rendserv_forward_10006500),
    METHOD(rendserv_forward_10006520),
    METHOD(rendserv_skip_10006540),
    METHOD(rendserv_skip_10006550),
    METHOD(rendserv_skip_10006560),
    METHOD(rendserv_skip_10006570),
    METHOD(rendserv_skip_10006580),
    METHOD(rendserv_draw_axis_line_10006590),
    METHOD(rendserv_fill_rect_10006700),
    METHOD(rendserv_skip_10006970),
    METHOD(rendserv_draw_bitmap_text_10006f70),
    METHOD(rendserv_zero_10006980),
    METHOD(rendserv_create_perspective_camera_10004200),
    METHOD(rendserv_create_orthographic_camera_100049a0),
    METHOD(rendserv_create_point_light_1000c520),
    METHOD(rendserv_create_infinite_light_1000c3d0),
    METHOD(rendserv_create_object_10009c70),
    METHOD(rendserv_set_options_1000fa40),
    METHOD(rendserv_get_options_1000fac0),
    METHOD(rendserv_set_lod_limit_1000fad0),
    METHOD(rendserv_get_lod_limit_1000fb50),
    METHOD(rendserv_get_lod_limit_1000fbc0),
    METHOD(rendserv_set_detail_scale_1000fc40),
    METHOD(rendserv_get_detail_scale_1000fc80),
    METHOD(rendserv_fixed_limit_10006ce0),
    METHOD(rendserv_get_mode_word_1000fc30),
    METHOD(rendserv_get_mode_from_table_10006cf0),
    ZERO_WORD, FALSE_BYTE, FALSE_BYTE, ZERO_WORD, FALSE_BYTE,
    METHOD(rendserv_one_1000fca0),
    METHOD(rendserv_one_1000fc90),
    METHOD(rendserv_asset_notify_1001ab10),
    METHOD(rendserv_asset_time_1001ab20),
    METHOD(rendserv_asset_acquire_1001ab30),
    METHOD(rendserv_asset_lookup_1001ad00),
    METHOD(rendserv_asset_validate_1001b010),
    SKIP_WORD, FALSE_BYTE,
    METHOD(rendserv_skip_device_10006a90),
    METHOD(rendserv_create_pixel_asset_10017dd0),
    METHOD(rendserv_open_pixel_asset_10017da0),
    METHOD(rendserv_open_pixel_asset_10017f10),
    METHOD(rendserv_compile_gfx_object_100104c0),
    METHOD(rendserv_create_scene_10025440),
    METHOD(rendserv_compile_static_object_100107f0),
    METHOD(rendserv_scene_add_tso_10010950),
    METHOD(rendserv_scene_remove_tso_10010a20),
    METHOD(rendserv_scene_get_transform_10010b60),
    METHOD(rendserv_scene_find_tso_10010b90),
    METHOD(rendserv_scene_get_corners_10010bc0),
    METHOD(rendserv_compile_track_detail_10010a50),
    METHOD(rendserv_scene_add_detail_10010d90),
    METHOD(rendserv_scene_remove_detail_10010dc0),
    METHOD(rendserv_zero_10006920),
    METHOD(rendserv_unit_10006930),
    METHOD(rendserv_skip_10006940),
    METHOD(rendserv_zero_10006ab0),
    METHOD(rendserv_get_state_word_10006d10),
    METHOD(rendserv_set_state_word_10006d20),
    FALSE_BYTE, METHOD(rendserv_noop_10004e10),
    METHOD(rendserv_get_scale_10006d30),
    METHOD(rendserv_set_scale_10006d40),
    METHOD(rendserv_get_bias_10006d50),
    METHOD(rendserv_set_bias_10006d60),
    METHOD(rendserv_skip_10006960),
    METHOD(rendserv_skip_10006950),
    METHOD(rendserv_one_100061a0),
    METHOD(rendserv_discard_mode_resources_100061b0),
    METHOD(rendserv_skip_10006380),
    METHOD(rendserv_renderer_flag_10006d00),
    FALSE_BYTE, DEPTH_DEFAULT, SKIP_WORD, SKIP_WORD, SKIP_WORD,
    SKIP_WORD, SKIP_WORD, SKIP_WORD, ZERO_WORD, FALSE_BYTE, SKIP_WORD, SKIP_WORD, SKIP_WORD,
    SKIP_WORD, SKIP_WORD, SKIP_TWO, SKIP_WORD, SKIP_WORD, SKIP_WORD, SKIP_WORD, SKIP_WORD,
    SKIP_WORD, FALSE_BYTE, FALSE_BYTE, SKIP_WORD, FALSE_BYTE, SKIP_WORD, SKIP_WORD, SKIP_WORD,
    SKIP_WORD, RANGE_MIN, SKIP_WORD, RANGE_MAX,
    METHOD(rendserv_selected_surface_10006ca0), METHOD(rendserv_renderer_flag_10006cd0),
};
NR_ASSERT_LAYOUT_32((sizeof rendserv_renderer_table_100344a8 / sizeof(void*) == 134), "");

// rendserv.dll 100346C0..100348CF.
extern "C" const void* const rendserv_renderer_base_table_100346c0[132] = {
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    FALSE_BYTE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, FALSE_BYTE, DEPTH_DEFAULT, SKIP_WORD, SKIP_WORD, SKIP_WORD,
    SKIP_WORD, SKIP_WORD, SKIP_WORD, ZERO_WORD, FALSE_BYTE, SKIP_WORD, SKIP_WORD, SKIP_WORD,
    SKIP_WORD, SKIP_WORD, SKIP_TWO, SKIP_WORD, SKIP_WORD, SKIP_WORD, SKIP_WORD, SKIP_WORD,
    SKIP_WORD, FALSE_BYTE, FALSE_BYTE, SKIP_WORD, FALSE_BYTE, SKIP_WORD, SKIP_WORD, SKIP_WORD,
    SKIP_WORD, RANGE_MIN, SKIP_WORD, RANGE_MAX,
};

#undef METHOD
#undef RANGE_MAX
#undef RANGE_MIN
#undef SKIP_TWO
#undef DEPTH_DEFAULT
#undef SKIP_WORD
#undef ZERO_WORD
#undef FALSE_BYTE
#undef PURE
} // namespace nr::graphics
