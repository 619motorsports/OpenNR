#include "../platform/msvc_alias.h"
#include "ogl_basic_adapter.h"
#include "ogl_bitmap_font.h"
#include "ogl_byte_10015790.h"
#include "ogl_byte_store_10015890.h"
#include "ogl_compiled_state.h"
#include "ogl_configuration_filter.h"
#include "ogl_configuration_warmup.h"
#include "ogl_convex_region.h"
#include "ogl_depth_atlas.h"
#include "ogl_display_adapter.h"
#include "ogl_display_transition.h"
#include "ogl_drawable.h"
#include "ogl_frame_timing.h"
#include "ogl_framebuffer.h"
#include "ogl_gamma_control.h"
#include "ogl_immediate.h"
#include "ogl_infinite_light.h"
#include "ogl_lod_control.h"
#include "ogl_noise_overlay.h"
#include "ogl_perspective_view.h"
#include "ogl_point_light.h"
#include "ogl_renderer_factories.h"
#include "ogl_renderer_frame_slots.h"
#include "ogl_resource_constructor.h"
#include "ogl_screenshot.h"
#include "ogl_session_resource.h"
#include "ogl_startup_fallback.h"
#include "ogl_texture_budget.h"
#include "ogl_texture_dimensions.h"
#include "ogl_texture_interface.h"
#include "ogl_texture_residency.h"
#include "ogl_unused_resource_create.h"
#include "ogl_window_minimize.h"
#include "ogl_window_state.h"

namespace nr::graphics {

// The thiscall member at 10065A80 has one code-pointer word on Win32.
using OglNoiseMethod = decltype(&OglNoiseOverlayView::draw_ogl_noise_overlay_100135e0);
struct OglRendererTable {
    void* before_noise[34];
    OglNoiseMethod noise;
    void* after_noise[100];
};
NR_ASSERT_LAYOUT_32((offsetof(OglRendererTable, noise) == 34 * 4), "");
NR_ASSERT_LAYOUT_32((offsetof(OglRendererTable, after_noise) == 35 * 4), "");
NR_ASSERT_LAYOUT_32((sizeof(OglRendererTable) == 135 * 4), "");

// rend_ogl.dll 100659F8..10065C13, before the zero word at 10065C14.
#define OGL_METHOD(fn) reinterpret_cast<void*>(&fn)
const OglRendererTable ogl_renderer_table_100659f8{
    {
        OGL_METHOD(create_ogl_drawable_10006b70), // 0
        OGL_METHOD(create_default_ogl_drawable_10006ad0),
        OGL_METHOD(remove_ogl_drawable_10006c00),
        OGL_METHOD(set_ogl_viewport_10012c80),
        OGL_METHOD(get_ogl_viewport_10012cf0),
        OGL_METHOD(set_ogl_scissor_origin_10012d20),
        OGL_METHOD(get_ogl_zero_origin_10012d40),
        OGL_METHOD(bind_ogl_drawable_10012d60),
        OGL_METHOD(is_ogl_bound_drawable_10012dd0),
        OGL_METHOD(get_ogl_bound_drawable_10012df0),
        OGL_METHOD(has_ogl_drawable_window_10012e00), // 10
        OGL_METHOD(dispatch_ogl_drawable_10012e20),
        OGL_METHOD(create_ogl_display_adapter_10009cd0),
        OGL_METHOD(create_ogl_basic_adapter_10009d50),
        OGL_METHOD(configure_ogl_window_100147f4),
        OGL_METHOD(set_ogl_window_callbacks_10015770),
        OGL_METHOD(transition_ogl_display_10009fd0),
        OGL_METHOD(request_ogl_display_reset_1000a180),
        OGL_METHOD(present_ogl_frame_10012a30),
        OGL_METHOD(clear_ogl_buffers_10012bc0),
        OGL_METHOD(set_ogl_scissor_10012e90), // 20
        OGL_METHOD(get_ogl_scissor_10012f20),
        OGL_METHOD(set_ogl_immediate_color_10012f60),
        OGL_METHOD(draw_ogl_lines3_10012f80),
        OGL_METHOD(draw_ogl_lines2_10013000),
        OGL_METHOD(draw_ogl_loop3_10013070),
        OGL_METHOD(draw_ogl_loop2_100130e0),
        OGL_METHOD(draw_ogl_strip2_10013140),
        OGL_METHOD(begin_ogl_lines_100131a0),
        OGL_METHOD(end_ogl_lines_100131e0),
        OGL_METHOD(submit_ogl_vertices2_10013200), // 30
        OGL_METHOD(draw_ogl_textured_quads_10013240),
        OGL_METHOD(draw_ogl_integer_line_100132d0),
        OGL_METHOD(fill_ogl_integer_rectangle_10013330),
    },
    &OglNoiseOverlayView::draw_ogl_noise_overlay_100135e0, // 34
    {
        OGL_METHOD(draw_ogl_bitmap_text_10006da0),
        OGL_METHOD(create_ogl_convex_region_100143d0),
        OGL_METHOD(create_ogl_perspective_view_10004200),
        OGL_METHOD(create_ogl_orthographic_view_10004f10),
        OGL_METHOD(create_ogl_point_light_1000fce0),
        OGL_METHOD(create_ogl_infinite_light_1000fb90), // 40
        OGL_METHOD(create_ogl_session_resource_1000b480),
        OGL_METHOD(apply_ogl_draw_settings_1001a380),
        OGL_METHOD(get_ogl_draw_settings_1001a410),
        OGL_METHOD(set_ogl_texture_budget_1001a420),
        OGL_METHOD(get_ogl_texture_budget_1001a4c0),
        OGL_METHOD(query_ogl_texture_budget_1001a500),
        OGL_METHOD(set_ogl_lod_1001a580),
        OGL_METHOD(query_ogl_lod_1001a5c0),
        OGL_METHOD(get_ogl_texture_budget_kib_1001a510),
        OGL_METHOD(read_ogl_capability_word_1001a520), // 50
        OGL_METHOD(read_ogl_capability_word_1001a530),
        OGL_METHOD(read_ogl_capability_integer_1001a540),
        OGL_METHOD(read_ogl_capability_byte_1001a550),
        OGL_METHOD(read_ogl_capability_byte_1001a560),
        OGL_METHOD(read_ogl_capability_word_1001a570),
        OGL_METHOD(ogl_default_false_10005b00),
        OGL_METHOD(analyze_ogl_display_1001a5f0),
        OGL_METHOD(initialize_ogl_profile_1001a5d0),
        OGL_METHOD(set_ogl_texture_priority_100341b0),
        OGL_METHOD(get_ogl_texture_priority_100341d0), // 60
        OGL_METHOD(bind_ogl_texture_100341e0),
        OGL_METHOD(lookup_ogl_texture_10034430),
        OGL_METHOD(reconcile_ogl_resource_textures_10036690),
        OGL_METHOD(set_ogl_window_flag_100157a0),
        OGL_METHOD(read_ogl_window_flag_100157b0),
        OGL_METHOD(warm_ogl_renderer_textures_1001485a),
        OGL_METHOD(create_ogl_unused_resource_interface_1002e9e0),
        OGL_METHOD(acquire_ogl_resource_interface_1002e9b0),
        OGL_METHOD(load_ogl_named_resource_1002eb60),
        OGL_METHOD(create_ogl_scene_1001d3b0), // 70
        OGL_METHOD(create_ogl_scene_resource_10050270),
        OGL_METHOD(create_ogl_resource_adapter_1001d700),
        OGL_METHOD(create_ogl_resource_instance_1001d870),
        OGL_METHOD(detach_ogl_resource_instance_1001d950),
        OGL_METHOD(get_ogl_resource_child_view_1001daa0),
        OGL_METHOD(dispatch_ogl_resource_child_1001dad0),
        OGL_METHOD(get_ogl_resource_bounds_1001db00),
        OGL_METHOD(open_ogl_track_detail_1001d980),
        OGL_METHOD(attach_ogl_scene_resource_1001dcd0),
        OGL_METHOD(detach_ogl_scene_resource_1001dd00), // 80
        OGL_METHOD(create_ogl_compiled_track_10013b20),
        OGL_METHOD(ogl_frame_10013b40),
        OGL_METHOD(ogl_frame_10014344),
        OGL_METHOD(save_ogl_screenshot_1001443a),
        OGL_METHOD(read_ogl_renderer_atlas_100157c0),
        OGL_METHOD(set_ogl_renderer_atlas_100157d0),
        OGL_METHOD(query_ogl_gamma_100148db),
        OGL_METHOD(restore_ogl_gamma_10014ad5),
        OGL_METHOD(get_ogl_gamma_100157e0),
        OGL_METHOD(set_ogl_gamma_100157f0), // 90
        OGL_METHOD(get_ogl_brightness_10015800),
        OGL_METHOD(set_ogl_brightness_10015810),
        OGL_METHOD(ogl_frame_1001438f),
        OGL_METHOD(ogl_frame_1001436b),
        OGL_METHOD(ogl_frame_10012e30),
        OGL_METHOD(reset_ogl_texture_bindings_10012950),
        OGL_METHOD(minimize_ogl_window_10014879),
        OGL_METHOD(read_ogl_renderer_byte_10015820),
        OGL_METHOD(test_ogl_capability_limit_10014b1c),
        OGL_METHOD(read_ogl_renderer_rate_10014b55), // 100
        OGL_METHOD(ogl_frame_10014b6a),
        OGL_METHOD(set_ogl_renderer_byte_10015830),
        OGL_METHOD(set_ogl_renderer_byte_10015840),
        OGL_METHOD(ogl_empty_one_word_10005bf0),
        OGL_METHOD(set_ogl_renderer_byte_10015850),
        OGL_METHOD(set_ogl_renderer_word_10015860),
        OGL_METHOD(ogl_frame_10014bd4),
        OGL_METHOD(ogl_frame_10014be9),
        OGL_METHOD(set_ogl_renderer_word_10015870),
        OGL_METHOD(set_ogl_renderer_word_10015880), // 110
        OGL_METHOD(ogl_store_byte_6d1_10015890),
        OGL_METHOD(set_ogl_renderer_word_100158a0),
        OGL_METHOD(set_ogl_renderer_word_100158b0),
        OGL_METHOD(set_ogl_texture_dimensions_100152dc),
        OGL_METHOD(set_ogl_texture_quantum_1001541f),
        OGL_METHOD(set_ogl_renderer_byte_100158c0),
        OGL_METHOD(set_ogl_renderer_word_100158d0),
        OGL_METHOD(set_ogl_renderer_word_100158e0),
        OGL_METHOD(set_ogl_renderer_word_100158f0),
        OGL_METHOD(ogl_empty_one_word_10005bf0), // 120
        OGL_METHOD(ogl_default_false_10005b00),
        OGL_METHOD(ogl_default_false_10005b00),
        OGL_METHOD(ogl_empty_one_word_10005bf0),
        OGL_METHOD(ogl_default_false_10005b00),
        OGL_METHOD(ogl_empty_one_word_10005bf0),
        OGL_METHOD(ogl_empty_one_word_10005bf0),
        OGL_METHOD(ogl_empty_one_word_10005bf0),
        OGL_METHOD(ogl_empty_one_word_10005bf0),
        OGL_METHOD(read_ogl_renderer_float_10015740),
        OGL_METHOD(ogl_frame_10015509), // 130
        OGL_METHOD(read_ogl_renderer_projection_10015522),
        OGL_METHOD(get_ogl_scissor_drawable_10015760),
        OGL_METHOD(create_ogl_resource_view_10005690),
        OGL_METHOD(ogl_read_byte_10015790),
    },
};
#undef OGL_METHOD

} // namespace nr::graphics
