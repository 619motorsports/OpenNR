#include "core/series_flag.h"
#include "core/command_line.h"
#include "core/series_selection.h"
#include "core/task_scheduler.h"
#include "core/task_clock_math.h"
#include "core/task_feedback.h"
#include "core/crt_startup.h"
#include "core/crt_strings.h"
#include "core/crt_locale.h"
#include "core/locale_native.h"
#include "core/crt_math_startup.h"
#include "core/crt_float_entries.h"
#include "core/crt_float_backends.h"
#include "core/crt_float_producer.h"
#include "core/crt_formatted_output.h"
#include "core/filter_startup.h"
#include "core/season_profile_fields.h"
#include "core/crt_curve_math.h"
#include "core/crt_pow.h"
#include "core/crt_scan.h"
#include "core/platform_input.h"
#include "graphics/startup_video.h"
#include "graphics/startup_graphics_options.h"
#include "graphics/ogl_renderer_module.h"
#include "graphics/ogl_compiled_state.h"
#include "graphics/ogl_crt_error.h"
#include "graphics/ogl_legacy_blocks.h"
#include "graphics/ogl_small_lifetime.h"
#include "physics/rts_profile_native_error.h"
#include "physics/rts_custom_memory.h"
#include "physics/rts_native_crt_startup.h"
#include "physics/rts_native_float_conversion.h"
#include "physics/rts_native_float_binary.h"
#include "network/tapi_devices.h"
#include "network/tapi_static_startup.h"
#include "network/discovery_ticks.h"
#include "network/discovery_startup.h"
#include "network/discovery_configuration.h"
#include "graphics/ogl_codepage.h"
#include "graphics/ogl_arguments.h"
#include "graphics/ogl_fp_startup.h"
#include "graphics/ogl_float_conversion.h"
#include "network/discovery_target_profile.h"
#include "core/task_state_exchange.h"
#include "core/game_background.h"
#include "core/game_server.h"
#include "network/rts_ring.h"
#include "menus/audio_root_registry.h"
#include "physics/rts_profile_locale_wrappers.h"
#include "network/tapi_modem.h"
#include "network/comm_frame.h"
#include "network/tapi_pool.h"
#include "network/tapi_connection_begin.h"
#include "network/tapi_release.h"
#include "physics/rts_profile_thread_allocation.h"
#include "graphics/ogl_text_wrappers.h"
#include "graphics/ogl_exception_runtime.h"
#include "graphics/ogl_heap_selector.h"
#include "graphics/ogl_heap_realloc.h"
#include "network/socket_factory.h"
#include "network/socket_ticks.h"
#include "network/socket_handshake.h"
#include "network/socket_address.h"
#include "network/tapi_callback.h"
#include "core/crt_locks.h"
#include "core/crt_termination.h"
#include "core/crt_stream_state.h"
#include "core/crt_descriptor_state.h"
#include "core/crt_heap.h"
#include "core/crt_heap_startup.h"
#include "core/crt_c_initializers.h"
#include "core/crt_heap_resize.h"
#include "core/crt_seh.h"
#include "core/crt_error_text.h"
#include "core/crt_memory.h"
#include "core/crt_small_heap.h"
#include "core/crt_old_small_heap.h"
#include "core/crt_integer_math.h"
#include "core/crt_x87.h"
#include "core/crt_x87_error.h"
#include "menus/menu_flag.h"
#include "menus/startup_audio.h"
#include "menus/sound_curves.h"
#include "menus/resource_manager.h"
#include "menus/bff_tree.h"
#include "menus/bff_input.h"
#include "menus/bff_lookup.h"
#include "menus/bff_metrics.h"
#include "menus/bff_vertical.h"
#include "menus/wave_input.h"
#include "menus/wave_voice.h"
#include "menus/wave_voice_pool.h"
#include "menus/wave_voice_methods.h"
#include "menus/wave_voice_mono_22050.h"
#include "menus/wave_voice_mono_5500.h"
#include "menus/wave_voice_mono_22050_16.h"
#include "menus/wave_compressed.h"
#include "menus/wave_compressed_playback.h"
#include "menus/wave_compressed_lifetime.h"
#include "menus/audio_root.h"
#include "menus/audio_backend_two.h"
#include "menus/audio_backend_dispatch.h"
#include "menus/audio_buffer_layout.h"
#include "menus/view_manager.h"
#include "menus/view_registry.h"
#include "menus/view_registry_registration.h"
#include "menus/view_registry_geometry.h"
#include "graphics/main_bitmap.h"
#include "graphics/renderer_vertices.h"
#include "graphics/renderer_triangles.h"
#include "graphics/renderer_shape.h"
#include "graphics/renderer_appearance.h"
#include "graphics/renderer_texture_descriptor.h"
#include "graphics/renderer_texture_cache.h"
#include "graphics/renderer_texture_callers.h"
#include "network/crc32.h"
#include "network/socket_service.h"
#include "network/socket_lifecycle.h"
#include "network/icmp_text.h"
#include "network/socket_port.h"
#include "network/socket_startup.h"
#include "network/communication.h"
#include "network/context_protocol.h"
#include "network/context_packets.h"
#include "network/context_transfers.h"
#include "network/adapter_discovery.h"
#include "network/adapter_ipv4.h"
#include "network/crt_thread.h"
#include "network/session_contexts.h"
#include "network/context_protected.h"
#include "network/session_queues.h"
#include "network/address_enumeration.h"
#include "physics/mechanical_drag.h"
#include "physics/coefficient_table.h"
#include "physics/profile_dependencies.h"
#include "physics/pit_lane_query.h"
#include "physics/track_frame.h"
#include "physics/track_coordinates.h"
#include "physics/track_initialization.h"
#include "physics/track_surface_population.h"
#include "physics/track_fields.h"
#include "physics/track_material_profile.h"
#include "physics/track_links.h"
#include "physics/damage_classification.h"
#include "physics/damage_condition_input.h"
#include "physics/model_damage_input.h"
#include "physics/model_wear.h"
#include "physics/model_damage_totals.h"
#include "physics/model_initialize.h"
#include "physics/suspension_condition.h"
#include "physics/tire_condition.h"

int main() {
    if (!nr::graphics::check_ogl_control_word_mapping()) return 1;
    if (!nr::graphics::check_ogl_float_providers()) return 1;
    if (!nr2003::core::check_task_state_registration()) return 1;
    if (!nr2003::core::check_game_background_signals()) return 1;
    if (!nr2003::core::check_game_server_empty_contexts()) return 1;
    if (!nr2003::network::check_rts_ring()) return 1;
    nr::physics::check_track_material_profile();
    nr2003::core::check_crt_c_initializer_primitives();
    nr2003::network::check_socket_lifecycle_primitives();
    nr::physics::check_track_surface_population();
    nr2003::core::check_series_classes();
    nr2003::core::check_command_line();
    nr2003::core::check_category_points();
    nr2003::core::check_task_signals();
    nr2003::core::check_task_clock_math();
    nr2003::core::check_task_thread_rotation();
    nr2003::core::check_task_feedback_reset();
    nr2003::core::check_bounded_copy();
    nr2003::core::check_crt_string_search();
    nr2003::core::check_crt_locale_data();
    nr2003::core::check_crt_locale_native();
    nr2003::core::check_crt_math_control();
    nr2003::core::check_crt_float_entries();
    nr2003::core::check_crt_float_backends();
    nr2003::core::check_crt_float_producer();
    nr2003::core::check_crt_formatted_output();
    nr2003::core::check_filter_pointer();
    nr2003::network::check_socket_handshake_primitives();
    nr::graphics::check_ogl_text_length();
    nr::graphics::check_ogl_memory_fill();
    nr::graphics::check_ogl_legacy_page_run();
    nr::graphics::check_ogl_unwind_guard();
    nr::graphics::check_ogl_native_text();
    nr::graphics::check_ogl_lock_state();
    nr::graphics::check_ogl_selector_strings();
    nr2003::network::check_socket_availability();
    nr2003::network::check_socket_dispatch_leaves();
    nr2003::network::check_tapi_state();
    nr2003::network::check_comm_frame();
    nr2003::network::check_tapi_pool();
    nr2003::core::check_season_profile_fields();
    nr2003::menus::check_sound_array_constructor();
    nr2003::core::check_crt_curve_math();
    nr2003::core::check_crt_pow();
    nr2003::core::check_crt_scan();
    nr2003::graphics::check_startup_video_pace();
    nr2003::network::check_tapi_cached_failures();
    nr2003::network::check_tapi_device_parameters();
    nr2003::network::check_tapi_static_startup();
    nr2003::network::check_discovery_metadata();
    nr2003::network::check_discovery_startup_guards();
    if (!nr2003::network::check_discovery_configuration()) return 1;
    if (!nr2003::network::check_discovery_target_profile()) return 1;
    nr2003::graphics::check_startup_graphics_options();
    nr::graphics::check_ogl_renderer_module_primitives();
    nr::graphics::check_ogl_compiled_state();
    nr::graphics::check_ogl_crt_strings();
    nr::physics::check_rts_native_pure_methods();
    if (!nr::physics::check_rts_custom_memory_pure()) return 1;
    nr::physics::check_rts_locale_strncnt();
    nr2003::network::check_tapi_transfer_window();
    nr::physics::check_rts_thread_allocation();
    nr2003::menus::check_sound_curve_callbacks();
    nr2003::network::check_socket_port_tokens();
    nr2003::core::check_crt_static_locks();
    nr2003::core::check_crt_termination_walker();
    nr2003::core::check_crt_exit_handles();
    nr2003::core::check_crt_stream_data();
    nr2003::core::check_crt_descriptor_data();
    nr2003::core::check_crt_heap_data();
    nr2003::core::check_crt_fill();
    nr2003::core::check_crt_move();
    nr2003::core::check_crt_small_regions();
    nr2003::core::check_crt_old_small_heap_data();
    nr2003::core::check_crt_old_small_regions();
    nr2003::core::check_crt_signed_divide();
    nr2003::core::check_crt_heap_threshold();
    nr2003::core::check_crt_stack_probe();
    nr2003::core::check_crt_seh_data();
    nr2003::core::check_crt_error_text();
    nr2003::core::check_crt_heap_resize();
    nr2003::core::check_crt_x87_classifier();
    nr2003::core::check_crt_x87_error_primitives();
    nr2003::menus::check_set_byte_00489120();
    nr2003::menus::check_resource_tree();
    nr2003::menus::check_bff_tree();
    nr2003::menus::check_bff_input();
    nr2003::menus::check_bff_lookup();
    nr2003::menus::check_bff_metrics();
    nr2003::menus::check_bff_vertical();
    nr2003::menus::check_wave_input_primitives();
    nr2003::menus::check_wave_voice();
    nr2003::menus::check_wave_voice_pool();
    nr2003::menus::check_wave_voice_primitives();
    nr2003::menus::check_wave_voice_mono();
    nr2003::menus::check_wave_voice_mono_22050_length();
    nr2003::menus::check_wave_voice_mono_22050_playback();
    nr2003::menus::check_wave_voice_mono_5500_playback();
    nr2003::menus::check_wave_voice_mono_22050_16_length();
    nr2003::menus::check_wave_voice_mono_22050_16_playback();
    nr2003::menus::check_wave_compressed_primitives();
    nr2003::menus::check_compressed_voice_metrics();
    nr2003::menus::check_compressed_pool_storage();
    nr2003::menus::check_audio_root_pool();
    if (!nr2003::menus::check_audio_root_voice()) return 1;
    if (!nr2003::menus::check_audio_root_registry()) return 1;
    nr2003::core::check_platform_input_devices();
    nr2003::core::check_platform_input_buttons();
    if (!nr2003::core::check_platform_input_samples()) return 1;
    if (!nr2003::core::check_platform_input_calibration()) return 1;
    nr::graphics::check_ogl_codepage();
    nr::graphics::check_ogl_arguments();
    nr::graphics::check_ogl_memory_move();
    nr::graphics::check_ogl_memory_copy();
    nr::physics::check_rts_native_copy();
    if (!nr::physics::check_rts_native_cropzeros()) return 1;
    if (!nr::physics::check_rts_native_float_binary()) return 1;
    if (!nr::physics::check_rts_native_decimal_words()) return 1;
    if (!nr::physics::check_rts_native_decimal_scale()) return 1;
    if (!nr::physics::check_rts_native_decimal_providers()) return 1;
    if (!nr::physics::check_rts_native_move_closure()) return 1;
    nr2003::menus::check_backend_two_pool();
    nr2003::menus::check_audio_volume();
    nr2003::menus::check_audio_buffer_pool();
    nr2003::menus::check_audio_buffer_leaf();
    nr2003::menus::check_audio_listener_transform();
    nr2003::network::check_tapi_dcb();
    nr2003::menus::check_view_primitives();
    nr2003::menus::check_view_selection();
    nr2003::menus::check_view_registry();
    nr2003::menus::check_view_registry_registration_guards();
    nr2003::menus::check_view_registry_geometry();
    nr2003::menus::check_main_bitmap_pixels();
    nr2003::menus::check_renderer_vertices_access();
    nr2003::menus::check_renderer_triangle_branches();
    nr2003::menus::check_renderer_shape_names();
    nr2003::menus::check_renderer_appearance_name();
    nr2003::menus::check_renderer_texture_descriptor_name();
    nr2003::menus::check_renderer_texture_cache();
    nr2003::menus::check_renderer_texture_references();
    nr2003::network::check_crc32();
    nr2003::network::check_network_service_primitives();
    nr2003::network::check_icmp_text();
    nr2003::network::check_socket_port();
    nr2003::network::check_network_startup_primitives();
    nr2003::network::check_communication_primitives();
    nr2003::network::check_context_protocol_primitives();
    nr2003::network::check_context_packet_primitives();
    nr2003::network::check_context_transfer_primitives();
    nr2003::network::check_adapter_formatters();
    nr2003::network::check_ipv4_discovery_data();
    nr2003::core::check_crt_thread_initialization();
    nr2003::core::check_crt_exception_action_lookup();
    nr2003::network::check_session_context_primitives();
    nr2003::network::check_context_protected_data();
    nr2003::network::check_context_protected_pool();
    nr2003::network::check_context_protected_xor();
    nr2003::network::check_session_queue_data();
    nr2003::network::check_network_address_parsers();
    nr::physics::check_mechanical_drag();
    nr::physics::check_coefficient_table();
    nr::physics::check_profile_dependency_data();
    nr::physics::check_pit_lane_query();
    nr::physics::check_track_frame_data();
    nr::physics::check_track_coordinates();
    nr::physics::check_track_fpu();
    nr::physics::check_track_material();
    nr::physics::check_track_link_math();
    nr::physics::check_damage_classification();
    nr::physics::check_damage_condition_input();
    nr::physics::check_model_damage_input();
    nr::physics::check_model_iteration();
    nr::physics::check_suspension_condition();
    nr::physics::check_tire_condition();
    nr::physics::check_model_damage_totals();
    nr::physics::check_model_initialize();
}
