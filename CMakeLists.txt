cmake_minimum_required(VERSION 3.22)
project(OpenNR2003 LANGUAGES CXX)

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "Recovered object layouts require a 32-bit build.")
endif()

enable_language(ASM_MASM)
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/wsock32_legacy.lib"
    COMMAND "${CMAKE_AR}" /nologo /machine:x86
        "/def:${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/wsock32_legacy.def"
        "/out:${CMAKE_CURRENT_BINARY_DIR}/wsock32_legacy.lib"
    DEPENDS src/runtime/wsock32_legacy.def
    VERBATIM)
add_custom_target(wsock32_legacy_imports DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/wsock32_legacy.lib")
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/dinput_legacy.lib"
    COMMAND "${CMAKE_AR}" /nologo /machine:x86
        "/def:${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/dinput_legacy.def"
        "/out:${CMAKE_CURRENT_BINARY_DIR}/dinput_legacy.lib"
    DEPENDS src/runtime/dinput_legacy.def
    VERBATIM)
add_custom_target(dinput_legacy_imports DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/dinput_legacy.lib")
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/msvcrt_legacy.lib"
    COMMAND "${CMAKE_AR}" /nologo /machine:x86
        "/def:${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/msvcrt_legacy.def"
        "/out:${CMAKE_CURRENT_BINARY_DIR}/msvcrt_legacy.lib"
    DEPENDS src/runtime/msvcrt_legacy.def
    VERBATIM)
add_custom_target(msvcrt_legacy_imports DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/msvcrt_legacy.lib")
set(NR2003_RTS_EXPORTS "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/rts_exports.def")
set(NR2003_RTS_IMPORTS "${CMAKE_CURRENT_BINARY_DIR}/rts_named.lib")
set(NR2003_RTS_IMPORT_DEF "${CMAKE_CURRENT_BINARY_DIR}/rts_named.def")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${NR2003_RTS_EXPORTS}")
file(READ "${NR2003_RTS_EXPORTS}" rts_exports)
# Keep named imports in consumers, while the DLL publishes explicit ordinals.
string(REGEX REPLACE "(\n[ \t]+[^= \t\r\n]+)(=[^ \t\r\n]+)?[ \t]+@[0-9]+" "\\1" rts_named_exports "${rts_exports}")
file(GENERATE OUTPUT "${NR2003_RTS_IMPORT_DEF}" CONTENT "${rts_named_exports}")
add_custom_command(OUTPUT "${NR2003_RTS_IMPORTS}"
    COMMAND "${CMAKE_AR}" /nologo /machine:x86
        "/def:${NR2003_RTS_IMPORT_DEF}" "/out:${NR2003_RTS_IMPORTS}"
    DEPENDS "${NR2003_RTS_IMPORT_DEF}"
    VERBATIM)
add_custom_target(rts_named_imports DEPENDS "${NR2003_RTS_IMPORTS}")
set_source_files_properties(src/physics/rts_persistent_service_startup.cpp PROPERTIES COMPILE_OPTIONS "/Gy-")
set_source_files_properties(src/graphics/ogl_window_minimize.cpp PROPERTIES COMPILE_OPTIONS "/Oy-")
set_source_files_properties(
    src/graphics/ogl_perspective_math.cpp
    src/graphics/ogl_perspective_values.cpp
    src/graphics/main_renderer_perspective.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-")
set_source_files_properties(src/network/rts_profile_collection.cpp PROPERTIES COMPILE_OPTIONS "/Gy-")
set_source_files_properties(
    src/graphics/ogl_perspective_projection_math.cpp
    src/graphics/ogl_perspective_projection_values.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-")
set_source_files_properties(src/graphics/main_model_render_selection_frames.asm PROPERTIES COMPILE_OPTIONS "/safeseh")
set_source_files_properties(src/menus/layout_row_append.cpp PROPERTIES COMPILE_OPTIONS "/Gy-")
set_source_files_properties(src/core/model_frame_lookups.cpp PROPERTIES COMPILE_OPTIONS "/arch:IA32;/fp:strict")
set_source_files_properties(src/core/platform_input_effects.cpp PROPERTIES COMPILE_OPTIONS "/arch:IA32;/fp:strict")
set_source_files_properties(src/core/startup_ratios.cpp src/core/game_background_startup_providers.cpp src/core/server_background_startup_providers.cpp src/core/game_server_track_reset_startup.cpp src/graphics/ogl_convex_region.cpp PROPERTIES COMPILE_OPTIONS "/arch:IA32;/fp:strict")
set_source_files_properties(src/network/recording_playback_reset.cpp PROPERTIES COMPILE_OPTIONS "/arch:IA32;/fp:strict")
set_source_files_properties(src/network/record_controller_phase.cpp PROPERTIES COMPILE_OPTIONS "/arch:IA32;/fp:strict")
set_source_files_properties(src/core/game_server_track_configuration.cpp PROPERTIES COMPILE_OPTIONS "/arch:IA32;/fp:strict")
set_source_files_properties(src/graphics/ogl_cpp_initializers.cpp PROPERTIES COMPILE_OPTIONS "/arch:IA32;/fp:strict")
set_source_files_properties(src/core/crt_fdiv_probe.cpp PROPERTIES COMPILE_OPTIONS "/arch:IA32;/fp:strict")
set_source_files_properties(src/network/session_activation_initialize.cpp PROPERTIES COMPILE_OPTIONS "/arch:IA32;/fp:strict")
set_source_files_properties(src/physics/track_section_load.cpp src/physics/track_section_callbacks.cpp PROPERTIES COMPILE_OPTIONS "/arch:IA32;/fp:strict")
set_source_files_properties(
    src/graphics/ogl_perspective_apply.cpp
    src/graphics/ogl_perspective_matrix_math.cpp
    src/graphics/ogl_perspective_matrix_copy.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-"
)
set_source_files_properties(src/core/crt_binary_dispatch.asm PROPERTIES COMPILE_OPTIONS "/safeseh")
set_source_files_properties(src/core/model_row_condition_values.cpp PROPERTIES COMPILE_OPTIONS "/arch:IA32;/fp:strict")
set_source_files_properties(src/core/model_row_force.cpp PROPERTIES COMPILE_OPTIONS "/Oy-;/arch:IA32;/fp:precise")
set_source_files_properties(src/core/model_row_wear.cpp PROPERTIES COMPILE_OPTIONS "/Oy-;/arch:IA32;/fp:precise")
set_source_files_properties(src/core/model_row_refresh.cpp PROPERTIES COMPILE_OPTIONS "/Oy-;/arch:IA32;/fp:precise")
set_source_files_properties(src/physics/pit_lane_refresh.cpp PROPERTIES COMPILE_OPTIONS "/arch:IA32;/fp:precise")
set_source_files_properties(src/graphics/main_model_draw_voice.cpp PROPERTIES COMPILE_OPTIONS "/arch:IA32;/fp:precise")
set_source_files_properties(
    src/graphics/ogl_perspective_region.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-"
)
set_source_files_properties(
    src/graphics/ogl_frustum_planes.cpp
    src/graphics/ogl_frustum_plane_math.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-"
)
set_source_files_properties(src/core/game_server_model_receive_frames.asm PROPERTIES COMPILE_OPTIONS "/safeseh")
set_source_files_properties(
    src/graphics/ogl_frustum_stack.cpp
    src/graphics/ogl_frustum_stack_math.cpp
    src/graphics/ogl_frustum_stack_values.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-"
)
set_source_files_properties(
    src/core/game_server_status_update_frames.asm
    PROPERTIES COMPILE_OPTIONS "/safeseh"
)
set_source_files_properties(
    src/graphics/ogl_material_light.cpp
    src/graphics/ogl_material_light_values.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-"
)
set_source_files_properties(src/core/game_session_stage.cpp PROPERTIES COMPILE_DEFINITIONS NR2003_STAGE_COMMON=1)
set_source_files_properties(
    src/graphics/ogl_material_resource.cpp
    src/graphics/ogl_material_effects.cpp
    src/graphics/ogl_material_resource_tables.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-"
)
set_source_files_properties(
    src/core/game_server_chat_target_frames.asm
    PROPERTIES COMPILE_OPTIONS "/safeseh"
)
set_source_files_properties(
    src/graphics/ogl_material_build.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-"
)
set_source_files_properties(
  src/core/game_server_discovery_advertisement_frames.asm
  PROPERTIES COMPILE_OPTIONS "/safeseh"
)
set_source_files_properties(
    src/graphics/ogl_material_orchestrator.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-"
)
set_source_files_properties(
    src/graphics/ogl_material_factory.cpp
    src/graphics/ogl_material_cache.cpp
    src/graphics/ogl_material_choices.cpp
    src/graphics/ogl_material_construct.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-"
)
set_source_files_properties(
    src/graphics/ogl_material_lifetime.cpp
    src/graphics/ogl_material_lifetime_values.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-"
)
set_source_files_properties(
    src/network/protocol_buffer_reader_frames.cpp
    src/core/native_protocol_exception_frames.cpp
    src/menus/audio_object_allocate.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-"
)
# Main wide-string growth retries after a structured exception.
set_source_files_properties(src/core/native_protocol_string_frames.cpp
    PROPERTIES COMPILE_OPTIONS "/EHa;/Oy-;/Gy-")
set_source_files_properties(
    src/graphics/ogl_shader_cache.cpp
    src/graphics/ogl_shader_cache_values.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-"
)
set_source_files_properties(
    src/network/worker_packet_decode_frames.cpp
    src/network/worker_packet_protocol_frames.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-"
)
set_source_files_properties(
    src/network/worker_backend_frames.cpp
    src/network/worker_channel_status_frames.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-"
)
set_source_files_properties(src/physics/track_path_file.cpp PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-")
set_source_files_properties(
    src/graphics/ogl_material_passes.cpp
    src/graphics/ogl_material_passes_values.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-"
)
set_source_files_properties(
    src/network/protocol_stream_frames.cpp
    src/network/protocol_stream_result_frames.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-"
)
set_source_files_properties(
    src/physics/track_paths.cpp
    src/physics/track_path_scratch.cpp
    src/physics/track_path_spline_lifetime.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-"
)
set_source_files_properties(
    src/graphics/ogl_scene_light_math.cpp
    src/graphics/ogl_scene_light_math_runtime.cpp
    src/graphics/ogl_scene_lighting.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-"
)
set_source_files_properties(
    src/network/protocol_cipher_key_frames.cpp
    src/core/native_protocol_key_string_frames.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-"
)
set_source_files_properties(
    src/graphics/ogl_material_draw_dispatch.cpp
    src/graphics/ogl_material_draw_environment.cpp
    src/graphics/ogl_material_draw_geometry.cpp
    src/graphics/ogl_material_draw_multitexture.cpp
    src/graphics/ogl_material_draw_tessellation.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-"
)
set_source_files_properties(
    src/menus/lap_time_menu.cpp
    src/menus/lap_time_format.cpp
    src/menus/lap_time_localization.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-"
)
set_source_files_properties(src/physics/rts_file_short_name.cpp PROPERTIES VS_SETTINGS
    "$<$<CONFIG:Debug>:BasicRuntimeChecks=Default;Optimization=MaxSpeed;InlineFunctionExpansion=AnySuitable;SupportJustMyCode=false>")
set_source_files_properties(
    src/core/recorded_model_startup.cpp
    src/core/recorded_model_lifetime.cpp
    src/core/server_recorded_model_startup.cpp
    src/core/session_model_lifetime.cpp
    src/core/session_model_bounds.cpp
    src/core/session_model_geometry.cpp
    src/core/session_model_selected.cpp
    src/core/session_model_generic.cpp
    src/core/physical_model_startup.cpp
    src/core/physical_model_bank_startup.cpp
    src/core/physical_model_tree_cleanup.cpp
    src/core/physical_model_bank_visit.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-"
)
set_source_files_properties(
    src/core/short_model_quaternion.cpp
    src/core/crt_x87_mantissa.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-"
)
set_source_files_properties(src/core/physical_model_tree_pool_data.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-;/Gw-"
)
set_source_files_properties(
    src/core/recorded_model_activation.cpp
    src/core/recorded_bank_startup.cpp
    src/core/recorded_bank_configuration.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-"
)
set_source_files_properties(
    src/physics/session_collision_helpers.cpp
    src/physics/session_collision_variants.cpp
    src/physics/session_collision_pool_startup.cpp
    src/physics/session_collision_link_lifetime.cpp
    src/physics/server_session_collision_primitives.cpp
    src/physics/server_session_collision_contacts.cpp
    src/physics/server_session_collision_solvers.cpp
    src/physics/session_collision_normal_solver.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-;/arch:IA32;/fp:strict"
)
set_source_files_properties(
    src/core/game_background_assist_callbacks.cpp
    src/core/game_current_view_rate.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-;/arch:IA32;/fp:strict"
)
set_source_files_properties(src/physics/server_session_collision_tree.cpp PROPERTIES COMPILE_OPTIONS "/Oy-")
set_source_files_properties(
    src/physics/server_collision_geometry_query.cpp
    src/physics/session_collision_query.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-;/arch:IA32;/fp:strict"
)
set_source_files_properties(src/physics/server_session_collision_link_methods.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-;/arch:IA32;/fp:precise"
)
set_source_files_properties(src/core/server_physical_model_bank_startup.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-"
)
set_source_files_properties(src/physics/session_collision_primitive_delete.cpp PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-")
set_source_files_properties(src/network/transport_rts_import_bindings.asm PROPERTIES COMPILE_OPTIONS "/safeseh")
set_source_files_properties(src/network/rts_pdevice_import_bindings.asm PROPERTIES COMPILE_OPTIONS "/safeseh")
set_source_files_properties(src/core/background_state_tree_lifecycle.cpp PROPERTIES COMPILE_OPTIONS "/Gy-")
set_source_files_properties(src/network/session_result_base_methods.cpp src/menus/session_result_base_empty.cpp PROPERTIES COMPILE_OPTIONS "/Gy-")
set_source_files_properties(src/network/session_results_table_methods.cpp PROPERTIES COMPILE_OPTIONS "/Gy-")
set_source_files_properties(src/core/server_default_results.cpp PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-;/arch:IA32")
set_source_files_properties(src/core/game_state_read_providers.cpp src/core/game_state_replay_edits.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-")
set_source_files_properties(src/core/game_server_view_selection.cpp PROPERTIES COMPILE_OPTIONS "/EHa")
set_source_files_properties(
    src/core/server_game_view_endpoint.cpp
    src/core/server_native_view_strings.cpp
    PROPERTIES COMPILE_OPTIONS "/EHa;/Oy-")
set_source_files_properties(src/physics/rts_persistent_class_lookup.cpp PROPERTIES COMPILE_OPTIONS "/Gy-")
set_source_files_properties(src/menus/rts_streaming_source_startup.cpp PROPERTIES COMPILE_OPTIONS "/Gy-")
set_source_files_properties(src/core/session_voice_source_read.cpp PROPERTIES COMPILE_OPTIONS "/arch:IA32")
set_source_files_properties(src/core/server_race_phase_operations.cpp PROPERTIES COMPILE_OPTIONS "/Oy-")
set_source_files_properties(
    src/core/server_voice_effect_startup.cpp
    src/core/server_player_profile_controls.cpp
    src/graphics/server_collision_render_damage.cpp
    PROPERTIES COMPILE_OPTIONS "/arch:IA32")
set_source_files_properties(src/menus/sound_bank_pcm_copy.cpp src/menus/sound_bank_pcm_add.cpp
    PROPERTIES COMPILE_OPTIONS "/arch:IA32")
set_source_files_properties(src/menus/sound_bank_resource_control.cpp
    PROPERTIES COMPILE_OPTIONS "/arch:IA32;/fp:strict")
set_source_files_properties(src/menus/environment_volume.cpp PROPERTIES COMPILE_OPTIONS "/arch:IA32")
set_source_files_properties(src/menus/menu_voice_factory.cpp PROPERTIES COMPILE_OPTIONS "/arch:IA32;/fp:strict")
set_source_files_properties(src/menus/server_wave_voice.cpp PROPERTIES COMPILE_OPTIONS "/arch:IA32;/fp:strict")
set_source_files_properties(src/physics/track_model_group_profile.cpp PROPERTIES COMPILE_OPTIONS "/arch:IA32")

set_source_files_properties(src/menus/paintkit_spriteeng_scene.cpp
    PROPERTIES COMPILE_OPTIONS "/arch:IA32;/fp:strict")
set_source_files_properties(src/graphics/rendserv_renderer_tables.cpp
    PROPERTIES COMPILE_OPTIONS "/arch:IA32;/fp:strict")
set_source_files_properties(src/graphics/rendserv_options.cpp
    PROPERTIES COMPILE_OPTIONS "/arch:IA32;/fp:strict")

set(NR2003_PLAY50_SOURCES
    src/menus/paintkit_play50_animation.cpp
    src/menus/paintkit_play50_buttons.cpp
    src/menus/paintkit_play50_data_table.cpp
    src/menus/paintkit_play50_display.cpp
    src/menus/paintkit_play50_input.cpp
    src/menus/paintkit_play50_plugins.cpp
    src/menus/paintkit_play50_range.cpp
    src/menus/paintkit_play50_router.cpp
    src/menus/paintkit_play50_unicode.cpp
    src/menus/paintkit_play50_unicode_composite.cpp
    src/menus/paintkit_play50_unicode_layout.cpp)

set(NR2003_SPRITEENG_SOURCES
    src/menus/paintkit_spriteeng_leases.cpp
    src/menus/paintkit_spriteeng_scene.cpp
    src/menus/paintkit_spriteeng_fill.cpp
    src/menus/paintkit_spriteeng_legacy_pixels.cpp)

add_library(rendserv_objects OBJECT EXCLUDE_FROM_ALL
    src/graphics/rendserv_archive.cpp
    src/graphics/rendserv_profile.cpp
    src/graphics/rendserv_renderer.cpp
    src/graphics/rendserv_crt_exit.cpp
    src/graphics/rendserv_gdi_surface.cpp
    src/graphics/rendserv_renderer_tables.cpp
    src/graphics/rendserv_renderer_callbacks.cpp
    src/graphics/rendserv_crt_diagnostics.cpp
    src/graphics/rendserv_crt_streams.cpp
    src/graphics/rendserv_crt_heap.cpp
    src/graphics/rendserv_crt_arguments.cpp
    src/graphics/rendserv_crt_startup.cpp
    src/graphics/rendserv_viewport_draw.cpp
    src/graphics/rendserv_options.cpp
    src/graphics/rendserv_scene_tree_pools.cpp
    src/graphics/rendserv_app_node_descriptor.cpp
    src/graphics/rendserv_pixel_formats.cpp
    src/graphics/rendserv_startup_globals.cpp
    src/graphics/rendserv_asset_callbacks.cpp
    src/graphics/rendserv_descriptor_registry.cpp)
target_compile_features(rendserv_objects PRIVATE cxx_std_17)
target_compile_definitions(rendserv_objects PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN)
target_include_directories(rendserv_objects PRIVATE src)

# Only standalone recovery links use local RTS import cells.
add_library(nr2003_transport_rts_compat STATIC EXCLUDE_FROM_ALL
    src/network/transport_rts_import_bindings.asm)
set_target_properties(nr2003_transport_rts_compat PROPERTIES LINKER_LANGUAGE CXX)

add_library(nr2003_recovered STATIC EXCLUDE_FROM_ALL
    $<TARGET_OBJECTS:rendserv_objects>
    src/menus/paintkit_script_strings.cpp
    ${NR2003_PLAY50_SOURCES}
    src/menus/paintkit_sprstuff_pixels.cpp
    src/menus/paintkit_sprstuff_registration.cpp
    ${NR2003_SPRITEENG_SOURCES}
    src/menus/paintkit_vectorgfx_state.cpp
    src/core/track_reset_range_data.cpp
    src/graphics/ogl_gamma_control.cpp
    src/graphics/ogl_gamma_control_data.cpp
    src/graphics/main_renderer_gamma.cpp
    src/physics/rts_file_scalar_read.cpp
    src/menus/layout_file_list_selection.cpp
    src/graphics/ogl_pow_kernel.cpp
    src/graphics/ogl_pow_support.cpp
    src/graphics/ogl_pow_special.cpp
    src/graphics/ogl_pow_data.cpp
    src/menus/layout_file_list_observers.cpp
    src/core/crt_thread_shutdown.cpp
    src/graphics/ogl_pow_errors.cpp
    src/graphics/ogl_pow_exception.cpp
    src/graphics/ogl_pow_exception_math.cpp
    src/graphics/ogl_pow_errors_data.cpp
    src/menus/layout_file_list_lifecycle.cpp
    src/physics/rts_persistent_service_startup.cpp
    src/core/game_server_track_frame_finish.cpp
    src/core/game_server_track_frame_bank.cpp
    src/core/game_server_track_frame_spacing.cpp
    src/graphics/ogl_convex_region.cpp
    src/graphics/ogl_convex_region_data.cpp
    src/graphics/main_renderer_convex_region.cpp
    src/physics/rts_cache_profile_startup.cpp
    src/physics/rts_cache_profile_values.cpp
    src/physics/rts_archive_manager_startup.cpp
    src/menus/layout_file_list_input.cpp
    src/core/game_server_track_controller.cpp
    src/core/game_server_track_controller_query.cpp
    src/graphics/ogl_texture_dimensions.cpp
    src/graphics/main_renderer_texture_dimensions.cpp
    src/physics/rts_custom_region_startup.cpp
    src/menus/layout_row_list_construction.cpp
    src/core/game_server_track_state.cpp
    src/core/game_server_track_state_frames.cpp
    src/graphics/ogl_window_minimize.cpp
    src/physics/rts_memory_profile_startup.cpp
    src/physics/rts_memory_profile_values.cpp
    src/network/rts_program_profile_startup.cpp
    src/menus/layout_file_list_construction.cpp
    src/core/game_server_track_step.cpp
    src/graphics/ogl_perspective_math.cpp
    src/graphics/ogl_perspective_values.cpp
    src/graphics/main_renderer_perspective.cpp
    src/physics/rts_boolean_profile_startup.cpp
    src/physics/rts_boolean_profile_values.cpp
    src/network/rts_profile_collection.cpp
    src/menus/layout_row_pointer_events.cpp
    src/core/game_server_track_dependency_values.cpp
    src/graphics/ogl_perspective_projection_math.cpp
    src/graphics/ogl_perspective_projection_values.cpp
    src/physics/rts_typed_profile_constructors.cpp
    src/graphics/main_model_render_selection.cpp
    src/graphics/main_model_render_selection_frames.asm
    src/menus/layout_row_append.cpp
    src/core/model_frame_lookups.cpp
    src/core/crt_class_registration.cpp
    src/core/crt_progressive_descriptor_startup.cpp
    src/core/crt_sort.cpp
    src/core/crt_wide_copy.cpp
    src/core/startup_ratios.cpp
    src/core/vehicle_state_startup.cpp
    src/graphics/ogl_perspective_apply.cpp
    src/graphics/ogl_perspective_matrix_math.cpp
    src/graphics/ogl_perspective_matrix_copy.cpp
    src/graphics/ogl_perspective_apply_data.cpp
    src/physics/rts_profile_default_set.cpp
    src/core/crt_binary_dispatch.asm
    src/core/crt_binary_dispatch_constants.cpp
    src/menus/layout_row_visibility.cpp
    src/core/model_row_refresh.cpp
    src/core/model_row_condition_values.cpp
    src/core/model_row_force.cpp
    src/core/model_row_wear.cpp
    src/graphics/ogl_perspective_region.cpp
    src/core/game_server_view_transfer.cpp
    src/menus/layout_row_drawing.cpp
    src/core/model_row_constants.cpp
    src/graphics/ogl_frustum_planes.cpp
    src/graphics/ogl_frustum_plane_math.cpp
    src/core/game_server_model_receive_data.cpp
    src/core/game_server_model_receive_frames.asm
    src/menus/layout_file_list_animation.cpp
    src/menus/layout_file_list_animation_data.cpp
    src/graphics/ogl_frustum_stack.cpp
    src/graphics/ogl_frustum_stack_math.cpp
    src/graphics/ogl_frustum_stack_values.cpp
    src/core/game_server_status_update_frames.asm
    src/menus/layout_file_list_interface.cpp
    src/menus/layout_file_list_interface_tables.cpp
    src/physics/model_material_force_data.cpp
    src/graphics/ogl_material_light.cpp
    src/graphics/ogl_material_light_values.cpp
    src/graphics/dxg_renderer_module.cpp
    src/graphics/dxg_crt_failure.cpp
    src/graphics/dxg_crt_thread.cpp
    src/graphics/dxg_crt_stdio.cpp
    src/graphics/dxg_crt_scan.cpp
    src/graphics/dxg_crt_format.cpp
    src/graphics/dxg_crt_locale.cpp
    src/graphics/dxg_crt_descriptors.cpp
    src/graphics/dxg_crt_heap.cpp
    src/graphics/dxg_crt_small_heap.cpp
    src/graphics/dxg_crt_arguments.cpp
    src/graphics/dxg_crt_multibyte.cpp
    src/graphics/dxg_crt_float_startup.cpp
    src/graphics/dxg_crt_startup.cpp
    src/graphics/dxg_cpp_startup_data.cpp
    src/graphics/dxg_scene_startup_table.cpp
    src/graphics/dxg_scene_effect_load.cpp
    src/graphics/dxg_profile_exports.cpp
    src/graphics/dxg_renderer_lifetime.cpp
    src/graphics/dxg_renderer_tables.cpp
    src/graphics/dxg_renderer_aux.cpp
    src/graphics/dxg_renderer_context.cpp
    src/graphics/dxg_context_reset_child.cpp
    src/graphics/dxg_device_resources.cpp
    src/graphics/dxg_shader_parser.cpp
    src/graphics/dxg_effect_object.cpp
    src/graphics/dxg_generated_texture.cpp
    src/graphics/dxg_context_device.cpp
    src/graphics/dxg_texture_upload.cpp
    src/graphics/dxg_surface_copy.cpp
    src/graphics/dxg_compiled_empty_node.cpp
    src/graphics/dxg_compiled_application_node.cpp
    src/graphics/dxg_archive_lifecycle.cpp
    src/graphics/dxg_resource_reader_lifetime.cpp
    src/core/game_view_address_lifetime.cpp
    src/core/session_object_holder_startup.cpp
    src/core/game_view_chat_prefix.cpp
    src/core/game_server_view_selection.cpp
    src/core/server_game_view_endpoint.cpp
    src/core/server_native_view_strings.cpp
    src/menus/layout_scroll_interface.cpp
    src/menus/layout_scroll_interface_tables.cpp
    src/core/track_graphics_profile.cpp
    src/core/track_graphics_distance.cpp
    src/core/track_graphics_profile_data.cpp
    src/graphics/ogl_material_resource.cpp
    src/graphics/ogl_material_effects.cpp
    src/graphics/ogl_material_resource_tables.cpp
    src/core/game_server_chat_target_frames.asm
    src/core/game_server_chat_target_data.cpp
    src/menus/layout_column_cells.cpp
    src/core/track_graphics_profile_lifetime.cpp
    src/graphics/ogl_material_build.cpp
    src/core/game_server_discovery_advertisement_frames.asm
    src/core/game_server_discovery_advertisement_data.cpp
    src/core/game_server_discovery_advertisement_limits.cpp
    src/physics/model_lap_discovery_value.cpp
    src/menus/layout_column_row_remove.cpp
    src/physics/float_profile_format.cpp
    src/graphics/ogl_material_orchestrator.cpp
    src/menus/layout_column_row_selection.cpp
    src/graphics/ogl_material_factory.cpp
    src/graphics/ogl_material_cache.cpp
    src/graphics/ogl_material_choices.cpp
    src/graphics/ogl_material_construct.cpp
    src/menus/layout_column_row_insert.cpp
    src/physics/category_profile_filename.cpp
    src/graphics/ogl_material_lifetime.cpp
    src/graphics/ogl_material_lifetime_values.cpp
    src/network/protocol_buffer_reader_frames.cpp
    src/core/native_protocol_string_frames.cpp
    src/core/native_protocol_exception_frames.cpp
    src/menus/audio_object_allocate.cpp
    src/menus/layout_column_byte_text.cpp
    src/physics/ai_coefficient_strings.cpp
    src/graphics/ogl_shader_cache.cpp
    src/graphics/ogl_shader_cache_values.cpp
    src/network/worker_packet_decode_frames.cpp
    src/network/worker_packet_protocol_frames.cpp
    src/menus/layout_column_selection.cpp
    src/physics/pit_lane_strings.cpp
    src/network/worker_backend_frames.cpp
    src/network/worker_channel_status_frames.cpp
    src/menus/layout_column_hover.cpp
    src/physics/track_path_file.cpp
    src/core/crt_floor.cpp
    src/graphics/ogl_material_passes.cpp
    src/graphics/ogl_material_passes_values.cpp
    src/menus/layout_column_style.cpp
    src/physics/rts_temporary_memory.cpp
    src/network/protocol_stream_frames.cpp
    src/network/protocol_stream_result_frames.cpp
    src/physics/track_paths.cpp
    src/physics/track_path_scratch.cpp
    src/physics/track_path_spline_lifetime.cpp
    src/graphics/ogl_scene_light_math.cpp
    src/graphics/ogl_scene_light_math_runtime.cpp
    src/graphics/ogl_scene_lighting.cpp
    src/menus/menu_column_commands.cpp
    src/physics/track_path_sample_density.cpp
    src/physics/track_section_profiles.cpp
    src/physics/track_section_lifetime.cpp
    src/physics/track_section_load.cpp
    src/physics/track_section_callbacks.cpp
    src/network/protocol_cipher_key_frames.cpp
    src/core/native_protocol_key_string_frames.cpp
    src/graphics/ogl_material_draw_dispatch.cpp
    src/graphics/ogl_material_draw_environment.cpp
    src/graphics/ogl_material_draw_geometry.cpp
    src/graphics/ogl_material_draw_multitexture.cpp
    src/graphics/ogl_material_draw_tessellation.cpp
    src/menus/lap_time_menu.cpp
    src/menus/lap_time_format.cpp
    src/menus/lap_time_localization.cpp
    src/physics/rts_file_short_name.cpp
    src/core/car_packet_query_abi.cpp
    src/core/car_packet_query_values.cpp
    src/core/car_packet_query_data.cpp
    src/graphics/ogl_texture_budget_data.cpp
    src/graphics/main_renderer_texture_budget.cpp
    src/network/rts_file_pool_startup.cpp
    src/menus/layout_scroll_notifications.cpp
    src/core/embedded_car_abi.cpp
    src/core/embedded_car_values.cpp
    src/graphics/ogl_basic_adapter.cpp
    src/graphics/ogl_basic_adapter_data.cpp
    src/graphics/main_renderer_basic_adapter.cpp
    src/menus/layout_scroll_values.cpp
    src/menus/layout_scroll_values_abi.cpp
    src/core/background_snapshot_objects.cpp
    src/core/background_double_initialize.cpp
    src/core/background_double_pool_initialize.cpp
    src/core/svcar_descriptor_abi.cpp
    src/core/svcar_descriptor_data.cpp
    src/core/background_car_tree.cpp
    src/runtime/rts_timestamp.cpp
    src/runtime/bink_state.cpp
    src/runtime/bink_buffer_lifetime.cpp
    src/runtime/bink_buffer_present.cpp
    src/runtime/bink_movie_lifetime.cpp
    src/runtime/bink_movie_frame.cpp
    src/runtime/bink_crt_heap.cpp
    src/runtime/bink_sound_directsound.cpp
    src/runtime/bink_sound_miles.cpp
    src/runtime/bink_sound_waveout.cpp
    src/runtime/bink_video_plane.cpp
    src/runtime/bink_movie_timing.cpp
    src/runtime/bink_yuv_setup.cpp
    src/runtime/bink_yuv_packed.cpp
    src/runtime/bink_yuv_rgb32.cpp
    src/runtime/bink_yuv_interpolation.cpp
    src/runtime/sierrapt_browse.cpp
    src/runtime/sierrapt_config.cpp
    src/runtime/sierrapt_patch_file.cpp
    src/runtime/sierrapt_message_dialog.cpp
    src/runtime/sierrapt_startup.cpp
    src/runtime/sierraup_startup.cpp
    src/runtime/sierraup_crt_initializers.cpp
    src/runtime/sierraup_crt_heap.cpp
    src/graphics/main_renderer_noise_overlay.cpp
    src/physics/track_model_spanning.cpp
    src/physics/track_model_spanning_archive.cpp
    src/physics/track_model_spanning_copy.cpp
    src/physics/track_model_spanning_data.cpp
    src/physics/track_model_spanning_graph.cpp
    src/physics/track_model_spanning_startup.cpp
    src/physics/rts_directory_enumeration.cpp
    src/menus/layout_scroll_group.cpp
    src/core/background_snapshot_abi.cpp
    src/core/background_snapshot_data.cpp
    src/core/background_snapshot_compare.cpp
    src/core/background_double_pool_return.cpp
    src/physics/track_model_state_morph.cpp
    src/physics/track_model_state_morph_data.cpp
    src/physics/track_model_state_morph_startup.cpp
    src/menus/layout_repeat_values.cpp
    src/network/rts_pdevice.cpp
    src/network/rts_wdevice.cpp
    src/network/rts_pdevice_import_bindings.asm
    src/physics/rts_piff_read.cpp
    src/physics/rts_piff_read_dispatch.cpp
    src/core/application.cpp
    src/core/random_data.cpp
    src/core/crt_alpha_digit.cpp
    src/core/game_main.cpp
    src/core/server_game_main.cpp
    src/core/server_background_startup_providers.cpp
    src/core/server_background_state_service.cpp
    src/core/server_track_session_snapshots.cpp
    src/core/server_car_snapshot_descriptor.cpp
    src/core/server_game_race_task.cpp
    src/core/server_race_phase_operations.cpp
    src/core/server_startup_text.cpp
    src/core/server_tapi_call_state.cpp
    src/graphics/server_startup_window.cpp
    src/graphics/server_startup_video.cpp
    src/core/server_task_scheduler.cpp
    src/core/game_startup_text.cpp
    src/core/game_startup_profile_state.cpp
    src/core/crt_format_wide.cpp
    src/core/crt_wide_format_engine.cpp
    src/core/crt_wide_format_helpers.cpp
    src/core/game_main_values.cpp
    src/core/bgcar_loading_init.cpp
    src/core/window_input_lifecycle.cpp
    src/core/server_window_input_lifecycle.cpp
    src/core/keyboard_input_lifecycle.cpp
    src/core/keyboard_input_messages.cpp
    src/core/window_input_messages.cpp
    src/core/server_window_input_messages.cpp
    src/core/input_key_state.cpp
    src/core/interface_publish.cpp
    src/core/server_interface_publish.cpp
    src/core/interface_model.cpp
    src/core/filter_begin.cpp
    src/core/filter_end.cpp
    src/core/filter_load.cpp
    src/core/filter_allocate.cpp
    src/core/filter_free.cpp
    src/core/filter_release.cpp
    src/core/filter_pointer.cpp
    src/core/filter_file_read.cpp
    src/core/filter_file_write.cpp
    src/core/filter_file_size.cpp
    src/core/season_startup.cpp
    src/core/season_startup_data.cpp
    src/core/season_static_startup.cpp
    src/core/season_initialize.cpp
    src/core/season_register.cpp
    src/core/season_destroy.cpp
    src/core/season_name_methods.cpp
    src/core/season_event_methods.cpp
    src/core/season_lifetime_data.cpp
    src/core/crt_modf.cpp
    src/core/crt_ceil.cpp
    src/core/crt_curve_math_primitives.cpp
    src/core/crt_curve_math_errors.cpp
    src/core/crt_curve_math_data.cpp
    src/core/crt_pow_bridge.cpp
    src/core/crt_pow_data.cpp
    src/core/crt_pow_special.cpp
    src/core/crt_pow_kernel.cpp
    src/core/crt_pow_edges.cpp
    src/core/crt_scan_data.cpp
    src/core/crt_scan_primitives.cpp
    src/core/crt_scan_string.cpp
    src/core/crt_scan_stream.cpp
    src/core/crt_input_stream.cpp
    src/core/crt_multibyte_character.cpp
    src/core/crt_descriptor_read.cpp
    src/core/crt_shift_left.cpp
    src/core/crt_shift_right.cpp
    src/graphics/startup_graphics_options.cpp
    src/graphics/startup_graphics_options_data.cpp
    src/graphics/startup_graphics_options_tables.cpp
    src/graphics/startup_graphics_options_lifetime.cpp
    src/graphics/bool_profile_input.cpp
    src/graphics/ogl_archive_mip_flag.cpp
    src/graphics/ogl_profile_export_leaves.cpp
    src/graphics/profile_format_address.cpp
    src/graphics/ogl_reset_window.cpp
    src/graphics/ogl_restore_display.cpp
    src/graphics/ogl_window_display.cpp
    src/graphics/ogl_display_modes.cpp
    src/graphics/ogl_display_modes_data.cpp
    src/graphics/ogl_display_adapter.cpp
    src/graphics/ogl_display_adapter_data.cpp
    src/graphics/ogl_display_transition.cpp
    src/graphics/ogl_infinite_light.cpp
    src/graphics/ogl_infinite_light_data.cpp
    src/graphics/ogl_point_light.cpp
    src/graphics/ogl_light_descriptor_factories.cpp
    src/graphics/ogl_light_registration.cpp
    src/graphics/ogl_light_registration_data.cpp
    src/graphics/main_model_render_state.cpp
    src/graphics/main_model_render_adjustment.cpp
    src/graphics/main_model_render_particles.cpp
    src/graphics/main_model_render_particle_spawn.cpp
    src/graphics/main_model_render_particle_pool.cpp
    src/graphics/main_model_render_preparation_helpers.cpp
    src/graphics/main_model_render_preparation.cpp
    src/graphics/main_model_render_quad_codec.cpp
    src/graphics/main_model_render_quad_queue.cpp
    src/graphics/main_model_draw_bank_parents.cpp
    src/graphics/main_model_draw_bank_pool.cpp
    src/graphics/main_model_draw_bank_data.cpp
    src/graphics/main_model_draw_voice.cpp
    src/graphics/main_model_draw_queries.cpp
    src/graphics/main_model_draw_record.cpp
    src/graphics/ogl_renderer_module.cpp
    src/graphics/ogl_renderer_base_table.cpp
    src/graphics/ogl_renderer_table.cpp
    src/graphics/ogl_renderer_factories.cpp
    src/graphics/ogl_track_prepare.cpp
    src/graphics/ogl_track_mesh.cpp
    src/graphics/ogl_renderer_frame_slots.cpp
    src/graphics/ogl_archive_profile_exports.cpp
    src/graphics/ogl_renderer_module_allocate.cpp
    src/graphics/ogl_renderer_module_construct.cpp
    src/graphics/ogl_renderer_module_data.cpp
    src/graphics/ogl_renderer_module_lifetime.cpp
    src/graphics/ogl_renderer_module_pools.cpp
    src/graphics/ogl_renderer_module_primitives.cpp
    src/graphics/ogl_byte_10015790.cpp
    src/graphics/ogl_byte_store_10015890.cpp
    src/graphics/ogl_resource_factory_lists.cpp
    src/graphics/ogl_resource_hierarchy.cpp
    src/graphics/ogl_resource_hierarchy_node.cpp
    src/graphics/ogl_resource_partition.cpp
    src/graphics/ogl_resource_partition_rebuild.cpp
    src/graphics/ogl_resource_bounds.cpp
    src/graphics/ogl_track_strip_indexes.cpp
    src/graphics/ogl_scene_resource_teardown.cpp
    src/graphics/ogl_scene_resource_records.cpp
    src/graphics/ogl_renderer_module_seed.cpp
    src/graphics/ogl_renderer_defaults.cpp
    src/graphics/ogl_compiled_state_values.cpp
    src/graphics/ogl_compiled_state_lifetime.cpp
    src/graphics/ogl_compiled_state_error.cpp
    src/graphics/ogl_compiled_state_data.cpp
    src/graphics/ogl_crt_error.cpp
    src/graphics/ogl_crt_error_data.cpp
    src/graphics/ogl_crt_error_state.cpp
    src/graphics/ogl_crt_terminate.cpp
    src/graphics/ogl_crt_strings.cpp
    src/graphics/ogl_crt_stream_data.cpp
    src/graphics/ogl_crt_stream_locks.cpp
    src/graphics/ogl_crt_stream_flush.cpp
    src/graphics/ogl_crt_stream_close.cpp
    src/graphics/ogl_crt_lowio_data.cpp
    src/graphics/ogl_crt_lowio_error.cpp
    src/graphics/ogl_crt_lowio_locks.cpp
    src/graphics/ogl_crt_lowio_handle.cpp
    src/graphics/ogl_crt_lowio_commit.cpp
    src/graphics/ogl_crt_lowio_close.cpp
    src/graphics/ogl_crt_lowio_write.cpp
    src/graphics/ogl_crt_output.cpp
    src/graphics/ogl_crt_input_unget.cpp
    src/graphics/ogl_crt_input_read.cpp
    src/graphics/ogl_crt_input_refill.cpp
    src/graphics/ogl_crt_input_character.cpp
    src/graphics/ogl_crt_input_multibyte.cpp
    src/graphics/ogl_crt_input_stream.cpp
    src/graphics/ogl_crt_input_string.cpp
    src/graphics/ogl_crt_input_data.cpp
    src/graphics/ogl_crt_character_flush.cpp
    src/graphics/ogl_crt_format.cpp
    src/graphics/ogl_crt_format_arguments.cpp
    src/graphics/ogl_crt_format_wide.cpp
    src/graphics/ogl_crt_format_arithmetic.cpp
    src/graphics/ogl_crt_tls.cpp
    src/graphics/ogl_crt_tls_data.cpp
    src/graphics/ogl_crt_calloc.cpp
    src/graphics/ogl_heap_producers_initialize.cpp
    src/graphics/ogl_heap_producers_lifetime.cpp
    src/graphics/ogl_heap_producers_data.cpp
    src/graphics/ogl_legacy_page_run.cpp
    src/graphics/ogl_small_allocate.cpp
    src/graphics/ogl_small_region.cpp
    src/graphics/ogl_small_allocation_data.cpp
    src/graphics/ogl_small_free.cpp
    src/graphics/ogl_small_resize.cpp
    src/graphics/ogl_memory_move.cpp
    src/graphics/ogl_memory_copy.cpp
    src/graphics/ogl_heap_realloc.cpp
    src/graphics/ogl_heap_size.cpp
    src/graphics/ogl_descriptor_startup.cpp
    src/graphics/ogl_environment_native.cpp
    src/graphics/ogl_environment_initialize.cpp
    src/graphics/ogl_environment_data.cpp
    src/graphics/ogl_codepage.cpp
    src/graphics/ogl_codepage_case.cpp
    src/graphics/ogl_codepage_resolve.cpp
    src/graphics/ogl_codepage_data.cpp
    src/graphics/ogl_arguments_parse.cpp
    src/graphics/ogl_arguments_initialize.cpp
    src/graphics/ogl_crt_dispatcher.cpp
    src/graphics/ogl_fp_startup.cpp
    src/graphics/ogl_fp_control_mapping.cpp
    src/graphics/ogl_fp_control_native.cpp
    src/graphics/ogl_fp_startup_data.cpp
    src/graphics/ogl_float_callbacks.cpp
    src/graphics/ogl_float_trim.cpp
    src/graphics/ogl_float_format.cpp
    src/graphics/ogl_float_digits.cpp
    src/graphics/ogl_float_parse.cpp
    src/graphics/ogl_float_lower.cpp
    src/graphics/ogl_float_conversion_data.cpp
    src/graphics/ogl_numeric_binary.cpp
    src/graphics/ogl_numeric_words.cpp
    src/graphics/ogl_numeric_decimal_words.cpp
    src/graphics/ogl_numeric_scale.cpp
    src/graphics/ogl_numeric_digits.cpp
    src/graphics/ogl_numeric_parse.cpp
    src/graphics/ogl_numeric_data.cpp
    src/graphics/ogl_dll_entry.cpp
    src/graphics/ogl_dll_entry_data.cpp
    src/graphics/ogl_immediate_clear.cpp
    src/graphics/ogl_immediate_lines.cpp
    src/graphics/ogl_immediate_data.cpp
    src/graphics/ogl_context_refresh.cpp
    src/graphics/ogl_framebuffer_bindings.cpp
    src/graphics/ogl_window_state.cpp
    src/graphics/ogl_session_resource.cpp
    src/graphics/ogl_session_resource_data.cpp
    src/graphics/ogl_screenshot.cpp
    src/graphics/main_screenshot.cpp
    src/graphics/ogl_texture_unit_reset.cpp
    src/graphics/ogl_framebuffer_data.cpp
    src/graphics/ogl_drawable_lifetime.cpp
    src/graphics/ogl_drawable_registry.cpp
    src/graphics/ogl_drawable_texture_teardown.cpp
    src/graphics/ogl_crt_initializers.cpp
    src/graphics/ogl_crt_initializer_data.cpp
    src/graphics/ogl_cpp_initializers.cpp
    src/graphics/ogl_scratch_startup.cpp
    src/graphics/ogl_arguments_data.cpp
    src/graphics/ogl_legacy_resize.cpp
    src/graphics/ogl_legacy_blocks_find_free.cpp
    src/graphics/ogl_legacy_blocks_allocate.cpp
    src/physics/rts_profile_map_text.cpp
    src/physics/rts_profile_string_type.cpp
    src/physics/rts_profile_strncnt.cpp
    src/physics/rts_profile_locale_wrappers_data.cpp
    src/physics/rts_profile_construct.cpp
    src/physics/rts_profile_node_allocation.cpp
    src/physics/rts_profile_insertion.cpp
    src/physics/rts_custom_memory_allocate.cpp
    src/physics/rts_custom_memory_allocate_region.cpp
    src/physics/rts_custom_region_create.cpp
    src/physics/rts_custom_block_allocate.cpp
    src/physics/rts_custom_block_split.cpp
    src/physics/rts_custom_memory_large_allocate.cpp
    src/physics/rts_custom_memory_backends.cpp
    src/physics/rts_heap_lifecycle.cpp
    src/physics/rts_memory_touch.cpp
    src/physics/rts_startup_directory.cpp
    src/physics/rts_startup_profile_load.cpp
    src/physics/rts_profile_restore_defaults.cpp
    src/physics/rts_profile_command_line.cpp
    src/physics/rts_profile_command_option.cpp
    src/physics/rts_profile_command_strings.cpp
    src/physics/rts_profile_file_dispatch.cpp
    src/physics/rts_profile_file_direct.cpp
    src/physics/rts_profile_file_open.cpp
    src/physics/rts_archive_explode.cpp
    src/physics/rts_public_compressed_read.cpp
    src/physics/rts_public_compressed_size.cpp
    src/physics/rts_public_compressed_write.cpp
    src/physics/rts_public_scalar_write.cpp
    src/physics/rts_piff_write.cpp
    src/physics/rts_implode_initialize.cpp
    src/physics/rts_implode_encode.cpp
    src/physics/rts_implode_match.cpp
    src/physics/rts_implode_output.cpp
    src/physics/rts_archive_cache_pool.cpp
    src/physics/rts_archive_cache_tree.cpp
    src/physics/rts_archive_compressed_read.cpp
    src/physics/rts_archive_file_open.cpp
    src/physics/rts_archive_file_read.cpp
    src/physics/rts_archive_exists.cpp
    src/physics/rts_archive_cache_lifecycle.cpp
    src/physics/rts_archive_lifecycle.cpp
    src/physics/rts_archive_read_dispatch.cpp
    src/physics/rts_archive_key_compare.cpp
    src/physics/rts_archive_key_storage.cpp
    src/physics/rts_archive_key_tree.cpp
    src/physics/rts_archive_support.cpp
    src/physics/rts_archive_file_dispatch.cpp
    src/physics/rts_archive_manager_lifecycle.cpp
    src/physics/rts_archive_manager_lookup.cpp
    src/physics/rts_archive_manager_register.cpp
    src/physics/rts_archive_parser.cpp
    src/physics/rts_archive_enumeration.cpp
    src/physics/rts_concrete_file_construct.cpp
    src/physics/rts_file_create.cpp
    src/physics/rts_file_dispatch_closure.cpp
    src/physics/rts_file_registry.cpp
    src/physics/rts_concrete_file_stream.cpp
    src/physics/rts_concrete_file_operations.cpp
    src/physics/rts_raw_file_buffer.cpp
    src/physics/rts_concrete_file_tables.cpp
    src/physics/rts_native_stream_position.cpp
    src/physics/rts_native_stream_write.cpp
    src/physics/rts_file_operation_dispatch.cpp
    src/physics/rts_native_stream_read.cpp
    src/physics/rts_native_stream_open.cpp
    src/physics/rts_native_descriptor_open.cpp
    src/physics/rts_native_descriptor_allocate.cpp
    src/physics/rts_native_descriptor_resize.cpp
    src/physics/rts_directory_dispatch.cpp
    src/physics/rts_directory_state.cpp
    src/physics/rts_directory_crt.cpp
    src/physics/rts_directory_crt_path.cpp
    src/physics/rts_directory_operation.cpp
    src/physics/rts_file_mutations.cpp
    src/physics/rts_file_mutations_crt.cpp
    src/physics/rts_directory_find.cpp
    src/physics/rts_finder_lifecycle.cpp
    src/physics/rts_directory_find_handle.cpp
    src/physics/rts_directory_find_object.cpp
    src/physics/rts_directory_remove.cpp
    src/physics/rts_directory_change.cpp
    src/physics/rts_directory_change_crt.cpp
    src/physics/rts_startup_peak_report.cpp
    src/physics/rts_custom_memory_visit.cpp
    src/physics/rts_memory_capacity.cpp
    src/physics/mem_total_physical.cpp
    src/physics/mem_current_allocated.cpp
    src/physics/rts_cpu_capability_exports.cpp
    src/physics/rts_memory_windows_query.cpp
    src/physics/rts_system_profile_exports.cpp
    src/physics/rts_profile_default_construct.cpp
    src/physics/rts_profile_manager_begin.cpp
    src/physics/rts_profile_construction_check.cpp
    src/physics/rts_profile_value_setters.cpp
    src/physics/rts_profile_value_delete.cpp
    src/physics/rts_native_fatal.cpp
    src/physics/rts_native_exit.cpp
    src/physics/rts_native_strings.cpp
    src/physics/rts_native_message.cpp
    src/physics/rts_native_error_data.cpp
    src/physics/rts_custom_memory_defaults.cpp
    src/physics/rts_custom_memory_free.cpp
    src/physics/rts_custom_memory_coalesce.cpp
    src/physics/rts_native_stdio_flush.cpp
    src/physics/rts_public_error_exports.cpp
    src/physics/rts_native_stdio_lock.cpp
    src/physics/rts_native_stdio_close.cpp
    src/physics/rts_native_stdio_lowio.cpp
    src/physics/rts_native_lowio_error.cpp
    src/physics/rts_native_lowio_handle.cpp
    src/physics/rts_native_lowio_lock.cpp
    src/physics/rts_native_lowio_write.cpp
    src/physics/rts_native_io_initialize.cpp
    src/physics/rts_native_io_terminate.cpp
    src/physics/rts_native_stdio_initialize.cpp
    src/physics/rts_native_tls_initialize.cpp
    src/physics/rts_native_tls_terminate.cpp
    src/physics/rts_native_thread_release.cpp
    src/physics/rts_native_crt_initialize.cpp
    src/physics/rts_native_environment.cpp
    src/physics/rts_native_arguments.cpp
    src/physics/rts_native_multibyte.cpp
    src/physics/rts_native_onexit_initialize.cpp
    src/physics/rts_native_copy.cpp
    src/physics/rts_native_float_startup_data.cpp
    src/physics/rts_native_float_control.cpp
    src/physics/rts_native_float_conversion_data.cpp
    src/physics/rts_native_tolower.cpp
    src/physics/rts_native_cropzeros.cpp
    src/physics/rts_native_float_vector.cpp
    src/physics/rts_native_float_format.cpp
    src/physics/rts_native_float_digits.cpp
    src/physics/rts_native_float_parse.cpp
    src/physics/rts_native_float_binary.cpp
    src/physics/rts_native_decimal_words.cpp
    src/physics/rts_native_decimal_scale.cpp
    src/physics/rts_native_ldtoa.cpp
    src/physics/rts_native_extended_convert.cpp
    src/physics/rts_native_onexit.cpp
    src/physics/rts_native_reallocate.cpp
    src/physics/rts_native_heap_size.cpp
    src/physics/rts_native_small_heap_resize.cpp
    src/physics/rts_native_old_small_heap_resize.cpp
    src/physics/rts_native_heap_resize_data.cpp
    src/physics/rts_deferred_lookup.cpp
    src/physics/rts_deferred_parse.cpp
    src/physics/rts_initialized_lookup.cpp
    src/physics/rts_initialized_value_lookup.cpp
    src/physics/rts_initialized_parse.cpp
    src/physics/rts_initialized_assignment.cpp
    src/physics/rts_loading_head.cpp
    src/physics/rts_tree_leftmost.cpp
    src/physics/rts_loading_registry.cpp
    src/physics/rts_loading_abort_state.cpp
    src/physics/rts_persistent_archive_lifecycle.cpp
    src/physics/rts_archive_open_name.cpp
    src/physics/rts_archive_pointer_storage.cpp
    src/physics/track_model_pointer_archive.cpp
    src/physics/track_model_grouping_node.cpp
    src/physics/track_model_grouping_node_data.cpp
    src/physics/track_model_group.cpp
    src/physics/track_model_group_data.cpp
    src/physics/track_model_lod.cpp
    src/physics/track_model_lod_data.cpp
    src/physics/track_model_descriptor_startup.cpp
    src/physics/track_model_app_node_descriptor.cpp
    src/physics/track_model_light_descriptor.cpp
    src/physics/track_model_portal_descriptor.cpp
    src/physics/track_model_track_segment_descriptors.cpp
    src/physics/track_model_state_switch.cpp
    src/physics/track_model_state_switch_archive.cpp
    src/physics/track_model_state_switch_data.cpp
    src/physics/track_model_state_switch_startup.cpp
    src/physics/track_model_transform.cpp
    src/physics/track_model_transform_archive.cpp
    src/physics/track_model_transform_data.cpp
    src/physics/track_model_transform_startup.cpp
    src/physics/track_model_animated_transform.cpp
    src/physics/track_model_animated_transform_archive.cpp
    src/physics/track_model_animated_transform_data.cpp
    src/physics/track_model_animated_transform_startup.cpp
    src/physics/track_model_billboard.cpp
    src/physics/track_model_billboard_archive.cpp
    src/physics/track_model_billboard_data.cpp
    src/physics/track_model_billboard_startup.cpp
    src/physics/track_model_self_lighting.cpp
    src/physics/track_model_self_lighting_archive.cpp
    src/physics/track_model_self_lighting_data.cpp
    src/physics/track_model_self_lighting_startup.cpp
    src/physics/track_model_texture_coordinates.cpp
    src/physics/track_model_texture_coordinates_archive.cpp
    src/physics/track_model_texture_coordinates_data.cpp
    src/physics/track_model_texture_coordinates_startup.cpp
    src/physics/track_model_morph_vertices.cpp
    src/physics/track_model_morph_vertices_archive.cpp
    src/physics/track_model_morph_vertices_data.cpp
    src/physics/track_model_morph_vertices_startup.cpp
    src/physics/track_model_morph_vertices_copy.cpp
    src/physics/track_model_morph_vertices_graph.cpp
    src/physics/track_model_morph_vertices_virtual_data.cpp
    src/physics/track_model_region_morph.cpp
    src/physics/track_model_region_morph_archive.cpp
    src/physics/track_model_region_morph_copy.cpp
    src/physics/track_model_region_morph_data.cpp
    src/physics/track_model_region_morph_graph.cpp
    src/physics/track_model_region_morph_records.cpp
    src/physics/track_model_region_morph_startup.cpp
    src/physics/track_model_lod_morph.cpp
    src/physics/track_model_lod_morph_data.cpp
    src/physics/track_model_lod_morph_startup.cpp
    src/physics/track_model_descriptor_startup_data.cpp
    src/physics/rts_archive_class_release.cpp
    src/physics/rts_archive_hash_release.cpp
    src/physics/rts_persistent_release.cpp
    src/physics/rts_tree_lifecycle.cpp
    src/physics/rts_tree_keys.cpp
    src/physics/rts_tree_erase.cpp
    src/physics/rts_native_tokenize.cpp
    src/physics/rts_profile_name_classifiers.cpp
    src/physics/rts_native_scan_string.cpp
    src/physics/rts_native_scan_primitives.cpp
    src/physics/rts_native_scan_integer.cpp
    src/physics/rts_native_scan_stream.cpp
    src/physics/rts_native_input_stream.cpp
    src/physics/rts_native_input_read.cpp
    src/physics/rts_native_multibyte_character.cpp
    src/physics/rts_native_strgtold.cpp
    src/physics/rts_native_decimal_diagnostics.cpp
    src/physics/rts_native_float_words.cpp
    src/network/record_bank_trim_bridge.cpp
    src/network/record_bank_trim_dispatch.cpp
    src/network/record_bank_priority_four.cpp
    src/network/record_bank_trim.cpp
    src/network/record_bank_query_validate.cpp
    src/network/record_bank_query_exists.cpp
    src/network/record_bank_query_methods.cpp
    src/network/record_validation.cpp
    src/network/record_bank_validation.cpp
    src/network/record_entry_move.cpp
    src/network/record_entry_write.cpp
    src/network/record_bank_insertion.cpp
    src/network/record_bank_startup.cpp
    src/network/record_controller.cpp
    src/network/record_controller_phase.cpp
    src/network/record_controller_finish.cpp
    src/network/record_controller_model_notice.cpp
    src/network/recording_event_begin.cpp
    src/network/recording_event_allocate.cpp
    src/network/recording_event_wrap.cpp
    src/network/recording_playback_dispatch.cpp
    src/network/recording_playback_clock.cpp
    src/network/recording_playback_cycles.cpp
    src/network/recording_playback_reset.cpp
    src/network/recording_playback_reset_tables.cpp
    src/network/recording_grid_queries.cpp
    src/network/recording_grid_cache.cpp
    src/network/recording_grid_cached.cpp
    src/network/recording_result_dispatch.cpp
    src/network/recording_result_state.cpp
    src/network/recording_playback_results.cpp
    src/network/recording_grid_copy.cpp
    src/network/recording_grid_initialize.cpp
    src/network/recording_session_results.cpp
    src/network/recording_session_finalize_entries.cpp
    src/network/session_results_initialization.cpp
    src/network/session_results_transfer_update.cpp
    src/network/session_results_table_methods.cpp
    src/network/session_result_native_construction.cpp
    src/network/session_result_interface_copy.cpp
    src/network/session_result_base_methods.cpp
    src/core/session_result_native_startup.cpp
    src/core/server_default_results.cpp
    src/menus/session_result_base_empty.cpp
    src/network/session_result_archive.cpp
    src/core/background_state_acquire.cpp
    src/core/recorded_model_startup.cpp
    src/core/recorded_model_lifetime.cpp
    src/core/server_recorded_model_startup.cpp
    src/core/session_model_lifetime.cpp
    src/core/session_model_bounds.cpp
    src/core/session_model_geometry.cpp
    src/core/session_model_selected.cpp
    src/core/session_model_generic.cpp
    src/core/physical_model_startup.cpp
    src/core/physical_model_bank_startup.cpp
    src/core/physical_model_tree_cleanup.cpp
    src/core/physical_model_bank_visit.cpp
    src/core/physical_model_bank_shared.cpp
    src/core/physical_model_tree_pool_access.cpp
    src/core/physical_model_tree_operations.cpp
    src/core/recorded_model_activation.cpp
    src/core/recorded_bank_startup.cpp
    src/core/recorded_bank_configuration.cpp
    src/core/background_state_update.cpp
    src/core/background_state_archive_update.cpp
    src/core/background_state_archive_trees.cpp
    src/core/background_state_tree_lifecycle.cpp
    src/core/session_result_clock_view.cpp
    src/menus/session_result_empty_slot.cpp
    src/core/session_result_ranks.cpp
    src/menus/default_session_results.cpp
    src/physics/pit_lane_total_entries.cpp
    src/core/session_result_gate.cpp
    src/physics/pit_lane_geometry.cpp
    src/network/recording_result_merge.cpp
    src/network/recording_result_fill.cpp
    src/network/recording_effect_queue.cpp
    src/network/recording_effect_pool.cpp
    src/network/recording_effect_startup.cpp
    src/physics/model_drafting.cpp
    src/network/driving_view_configuration.cpp
    src/network/recording_playback_step.cpp
    src/network/recording_playback_time.cpp
    src/network/race_result_finalize.cpp
    src/core/race_result_retirement.cpp
    src/core/race_result_limits.cpp
    src/menus/race_result_submission.cpp
    src/menus/race_result_submission_data.cpp
    src/physics/model_drafting_interpolate.cpp
    src/physics/model_drafting_table.cpp
    src/network/recording_grid_race.cpp
    src/network/recording_model_activation.cpp
    src/network/recording_model_list.cpp
    src/network/session_reference_pool_publish.cpp
    src/network/tapi_dispatch_apis.cpp
    src/network/tapi_release_apis.cpp
    src/network/tapi_release.cpp
    src/network/tapi_release_data.cpp
    src/network/tapi_teardown.cpp
    src/network/tapi_teardown_apis.cpp
    src/network/tapi_phase.cpp
    src/network/tapi_idle_state.cpp
    src/network/tapi_teardown_data.cpp
    src/network/tapi_phase_service.cpp
    src/network/tapi_answer.cpp
    src/network/tapi_phase_service_data.cpp
    src/network/tapi_shutdown_request.cpp
    src/network/tapi_service.cpp
    src/network/comm_overlapped_poll.cpp
    src/network/tapi_identity.cpp
    src/network/tapi_identity_adapters.cpp
    src/network/comm_read.cpp
    src/network/comm_frame.cpp
    src/network/comm_frame_encode.cpp
    src/network/comm_write.cpp
    src/network/comm_write_data.cpp
    src/network/tapi_ready.cpp
    src/network/tapi_send.cpp
    src/network/tapi_buffers.cpp
    src/network/tapi_completion.cpp
    src/network/tapi_configuration.cpp
    src/network/tapi_header.cpp
    src/network/tapi_dispatch_metadata.cpp
    src/network/tapi_dispatch_metadata_data.cpp
    src/network/tapi_connection_begin.cpp
    src/network/tapi_comm_setup.cpp
    src/network/tapi_dcb.cpp
    src/network/tapi_setup_apis.cpp
    src/network/tapi_setup_data.cpp
    src/network/tapi_devices.cpp
    src/network/tapi_devices_data.cpp
    src/network/tapi_static_data.cpp
    src/network/tapi_static_timing.cpp
    src/network/tapi_static_records.cpp
    src/network/tapi_static_profile.cpp
    src/network/discovery_data.cpp
    src/network/discovery_metadata.cpp
    src/network/discovery_send.cpp
    src/network/discovery_receive.cpp
    src/network/discovery_startup.cpp
    src/network/discovery_configuration_data.cpp
    src/network/discovery_hostname.cpp
    src/network/discovery_port_profile.cpp
    src/network/discovery_timing_profiles.cpp
    src/network/discovery_timing_profiles_data.cpp
    src/network/discovery_target_profile_lifetime.cpp
    src/network/discovery_target_profile_startup.cpp
    src/network/discovery_target_profile_data.cpp
    src/network/discovery_target_profile_table.cpp
    src/network/rts_ring.cpp
    src/network/session_socket_parameters.cpp
    src/network/session_socket_release.cpp
    src/network/session_serial_release.cpp
    src/network/session_transfer_queries.cpp
    src/network/session_transfer_submit.cpp
    src/network/session_transfer_external.cpp
    src/network/session_control_submit.cpp
    src/network/session_chat_format.cpp
    src/network/session_chat_submit.cpp
    src/network/session_transition.cpp
    src/network/session_transition_snapshot.cpp
    src/network/session_transition_reference.cpp
    src/network/session_transition_scalar.cpp
    src/network/loopback_startup.cpp
    src/network/loopback_dispatch.cpp
    src/network/loopback_exchange.cpp
    src/network/loopback_data.cpp
    src/network/serial_dispatch.cpp
    src/network/serial_create.cpp
    src/network/serial_open.cpp
    src/network/serial_probe.cpp
    src/network/serial_startup.cpp
    src/network/serial_exchange.cpp
    src/network/serial_selector.cpp
    src/network/serial_data.cpp
    src/network/discovery_api.cpp
    src/network/session_transfer_match.cpp
    src/network/discovery_startup_data.cpp
    src/network/discovery_add_socket.cpp
    src/network/discovery_socket_create.cpp
    src/network/discovery_close.cpp
    src/network/tapi_device_apis.cpp
    src/network/tapi_device_parameters.cpp
    src/network/tapi_device_query.cpp
    src/network/comm_state.cpp
    src/network/comm_crc16.cpp
    src/network/comm_crc16_data.cpp
    src/network/tapi_pool.cpp
    src/network/tapi_pool_dispatch.cpp
    src/network/tapi_connection_create.cpp
    src/network/tapi_connection_destroy.cpp
    src/core/comm_frame_search.cpp
    src/physics/rts_profile_compare_span.cpp
    src/physics/rts_profile_find_text.cpp
    src/physics/rts_profile_parse_integer.cpp
    src/physics/rts_profile_parse_integer_flags.cpp
    src/physics/rts_profile_toupper.cpp
    src/physics/rts_profile_toupper_locale.cpp
    src/physics/rts_profile_classify.cpp
    src/physics/rts_profile_errno.cpp
    src/physics/rts_profile_get_thread_data.cpp
    src/physics/rts_profile_find_character.cpp
    src/physics/rts_profile_calloc.cpp
    src/physics/rts_profile_initptd.cpp
    src/physics/rts_profile_callnewh.cpp
    src/network/tapi_callback.cpp
    src/network/tapi_call_dispatch.cpp
    src/network/tapi_state.cpp
    src/network/tapi_callback_data.cpp
    src/network/tapi_modem_parameters.cpp
    src/network/tapi_comm_settings.cpp
    src/network/tapi_call_rate.cpp
    src/network/tapi_get_call_info.cpp
    src/network/tapi_modem_data.cpp
    src/menus/worker_join.cpp
    src/menus/worker_stop_event.cpp
    src/menus/diagnostic_configuration.cpp
    src/menus/diagnostic_file_cleanup.cpp
    src/menus/startup_audio.cpp
    src/menus/startup_audio_flags.cpp
    src/menus/startup_audio_banks.cpp
    src/menus/startup_audio_data.cpp
    src/menus/startup_audio_initialize.cpp
    src/menus/startup_audio_bank_readers.cpp
    src/menus/startup_audio_vector.cpp
    src/menus/sound_curve_callbacks.cpp
    src/menus/sound_curve_linear.cpp
    src/menus/sound_curve_parameters.cpp
    src/menus/sound_curve_evaluate.cpp
    src/menus/sound_curve_tables.cpp
    src/menus/sound_curve_initialization_check.cpp
    src/physics/rts_profile_create_small_region.cpp
    src/physics/rts_profile_commit_small_group.cpp
    src/physics/rts_profile_allocate_old_slot.cpp
    src/physics/rts_profile_collect_old_pages.cpp
    src/physics/rts_profile_release_old_region.cpp
    src/physics/rts_profile_move_bytes.cpp
    src/graphics/startup_video_loop.cpp
    src/graphics/startup_video_frame.cpp
    src/graphics/startup_video_pace.cpp
    src/graphics/startup_video_window.cpp
    src/graphics/startup_video_data.cpp
    src/graphics/startup_video_native.cpp
    src/core/filter_startup_data.cpp
    src/core/game_startup_jumps.cpp
    src/graphics/startup_window.cpp
    src/graphics/startup_window_color.cpp
    src/graphics/startup_dib_destroy.cpp
    src/graphics/startup_window_native.cpp
    src/graphics/startup_window_data.cpp
    src/core/platform_begin.cpp
    src/core/platform_end.cpp
    src/core/platform_input_initialize.cpp
    src/core/platform_input_query.cpp
    src/core/platform_input_option.cpp
    src/core/platform_input_context.cpp
    src/core/platform_input_devices.cpp
    src/core/platform_input_context_query.cpp
    src/core/platform_input_device_query.cpp
    src/core/platform_input_enumeration.cpp
    src/core/platform_input_enumeration_data.cpp
    src/core/platform_input_format.cpp
    src/core/platform_input_sample_data.cpp
    src/core/platform_input_calibration.cpp
    src/core/platform_input_calibration_data.cpp
    src/core/platform_input_lifetime.cpp
    src/core/platform_input_delete.cpp
    src/core/platform_input_tables.cpp
    src/core/platform_input_context_buttons.cpp
    src/core/platform_input_device_buttons.cpp
    src/core/platform_input_button_query.cpp
    src/core/platform_input_effects.cpp
    src/graphics/startup_dib_create.cpp
    src/graphics/startup_dib_present.cpp
    src/graphics/startup_dib_clear.cpp
    src/network/tapi_begin.cpp
    src/network/tapi_end.cpp
    src/network/tapi_loader.cpp
    src/network/tapi_initialize.cpp
    src/network/tapi_shutdown.cpp
    src/network/tapi_loader_data.cpp
    src/physics/rts_profile_destroy_heap.cpp
    src/physics/rts_profile_fill_bytes.cpp
    src/physics/rts_profile_heap_image_version.cpp
    src/physics/rts_profile_heap_startup_data.cpp
    src/physics/rts_profile_initialize_heap.cpp
    src/physics/rts_profile_initialize_old_region.cpp
    src/physics/rts_profile_initialize_small_heap.cpp
    src/physics/rts_profile_select_heap.cpp
    src/physics/rts_profile_stack_probe.cpp
    src/physics/rts_profile_small_heap_allocate.cpp
    src/physics/rts_profile_old_heap_allocate.cpp
    src/physics/rts_profile_small_heap_find.cpp
    src/physics/rts_profile_small_heap_free.cpp
    src/physics/rts_profile_old_heap_find.cpp
    src/physics/rts_profile_old_heap_free.cpp
    src/core/category_points.cpp
    src/core/command_line.cpp
    src/core/category_state.cpp
    src/core/car_cleanup.cpp
    src/core/car_resources.cpp
    src/core/resource_release.cpp
    src/core/series_loader.cpp
    src/core/series_profile_startup.cpp
    src/core/series_flag.cpp
    src/core/series_selection.cpp
    src/core/profile_series.cpp
    src/core/profile_methods.cpp
    src/core/profile_tables.cpp
    src/core/task_scheduler.cpp
    src/core/task_bootstrap.cpp
    src/core/task_state.cpp
    src/core/parent_record_pool_publish.cpp
    src/core/parent_record_return.cpp
    src/core/task_state_registration.cpp
    src/core/task_state_exchange.cpp
    src/core/task_state_exchange_data.cpp
    src/core/game_foreground.cpp
    src/core/game_foreground_input.cpp
    src/core/game_session_lifecycle.cpp
    src/core/session_profile_defaults.cpp
    src/core/session_voice_lifecycle.cpp
    src/core/session_voice_load.cpp
    src/core/session_voice_decode.cpp
    src/core/session_voice_factories.cpp
    src/core/session_voice_source_lifetime.cpp
    src/core/session_voice_source_read.cpp
    src/core/session_voice_source_playback.cpp
    src/core/session_voice_source_tables.cpp
    src/core/session_resource_close.cpp
    src/core/session_race_cleanup.cpp
    src/core/player_directory.cpp
    src/core/main_player_control_flags.cpp
    src/core/session_model_lifecycle.cpp
    src/core/session_model_services.cpp
    src/core/session_renderer_resources.cpp
    src/core/session_window_lifecycle.cpp
    src/core/session_window_mode.cpp
    src/core/session_window_images.cpp
    src/core/game_state_registration.cpp
    src/core/game_state_read_providers.cpp
    src/core/game_state_replay_edits.cpp
    src/core/game_background.cpp
    src/core/game_background_assist_callbacks.cpp
    src/core/game_current_view_rate.cpp
    src/core/game_client_transfer.cpp
    src/core/game_background_startup_providers.cpp
    src/core/game_background_input_startup.cpp
    src/core/game_telemetry_view_updates.cpp
    src/core/game_telemetry_view_rows.cpp
    src/core/game_background_signals.cpp
    src/core/game_background_control.cpp
    src/core/background_task_dispatch.cpp
    src/core/background_state_release.cpp
    src/core/background_task_update_detach.cpp
    src/core/game_server.cpp
    src/core/game_view_pending.cpp
    src/core/game_server_view_queries.cpp
    src/core/game_server_contexts.cpp
    src/core/game_server_state.cpp
    src/core/game_server_accept.cpp
    src/core/game_server_context_updates.cpp
    src/core/game_server_close_socket.cpp
    src/core/game_server_report.cpp
    src/core/game_server_record_state.cpp
    src/core/game_server_report_data.cpp
    src/core/game_server_phases.cpp
    src/core/game_server_phase_visitors.cpp
    src/core/game_server_session_state.cpp
    src/core/game_server_transfer.cpp
    src/core/game_server_transfer_dispatch.cpp
    src/core/game_server_configuration.cpp
    src/core/game_server_configuration_limits.cpp
    src/core/game_server_lobby.cpp
    src/core/game_server_lobby_limits.cpp
    src/core/game_server_model_install.cpp
    src/core/game_server_model_profile.cpp
    src/core/game_server_model_activation.cpp
    src/core/session_model_type_tree.cpp
    src/core/session_model_type_tree_load.cpp
    src/core/session_model_type_tree_startup.cpp
    src/core/game_server_session_control.cpp
    src/core/game_server_session_clock.cpp
    src/core/game_server_session_requests.cpp
    src/core/game_server_chat.cpp
    src/core/game_server_chat_data.cpp
    src/core/game_server_command_registry.cpp
    src/core/game_server_command_pool.cpp
    src/core/game_server_command_list.cpp
    src/core/game_server_command_startup.cpp
    src/core/game_server_command_list_data.cpp
    src/core/game_server_phase_service_state.cpp
    src/core/game_server_phase_service_poll.cpp
    src/core/game_server_phase_service_data.cpp
    src/core/game_server_status_packet_build.cpp
    src/core/game_server_status_packet_select.cpp
    src/core/game_server_status_packet_contexts.cpp
    src/core/game_server_model_context.cpp
    src/core/game_server_model_release.cpp
    src/core/game_server_session_queries.cpp
    src/core/game_server_receive_state.cpp
    src/core/game_server_receive_packets.cpp
    src/core/game_server_receive_short.cpp
    src/core/short_model_reset.cpp
    src/core/short_model_reset_publish.cpp
    src/core/game_server_receive_messages.cpp
    src/core/game_server_transfer_accept.cpp
    src/core/game_server_session_contexts.cpp
    src/core/game_server_session_models.cpp
    src/core/game_server_session_select.cpp
    src/core/game_server_session_engine.cpp
    src/core/game_server_session_engine_values.cpp
    src/core/game_server_session_level.cpp
    src/core/game_server_session_direction.cpp
    src/core/game_server_session_advance.cpp
    src/core/game_server_session_configure.cpp
    src/core/game_server_session_configure_values.cpp
    src/core/game_server_session_float_initialize.cpp
    src/core/game_server_session_initialize.cpp
    src/core/game_server_session_shutdown.cpp
    src/core/game_server_session_float_release.cpp
    src/core/protected_integer_pool.cpp
    src/core/protected_integer_store.cpp
    src/core/protected_integer_lifecycle.cpp
    src/core/protected_integer_get.cpp
    src/core/protected_integer_fields_release.cpp
    src/core/game_server_session_timing.cpp
    src/core/game_server_session_bank.cpp
    src/core/game_server_session_defaults.cpp
    src/core/game_server_session_interfaces.cpp
    src/core/server_session_lane.cpp
    src/core/game_server_step_models.cpp
    src/core/game_server_session_step.cpp
    src/core/session_model_advance.cpp
    src/menus/session_ready.cpp
    src/menus/player_target_reset.cpp
    src/menus/player_target_release.cpp
    src/menus/player_target_save.cpp
    src/menus/rts_profile_save.cpp
    src/menus/rts_profile_serialize.cpp
    src/menus/rts_profile_defaults.cpp
    src/menus/session_topics.cpp
    src/menus/session_topics_data.cpp
    src/menus/session_renderer_queries.cpp
    src/menus/session_profile.cpp
    src/menus/session_profile_memory.cpp
    src/menus/window_services.cpp
    src/menus/window_input_object.cpp
    src/menus/window_dialog_lifecycle.cpp
    src/menus/window_dialog_create.cpp
    src/menus/window_dialog_lookup.cpp
    src/menus/window_dialog_session.cpp
    src/menus/window_dialog_virtual.cpp
    src/menus/window_dialog_lifetime.cpp
    src/menus/window_dialog_listener.cpp
    src/menus/window_dialog_show.cpp
    src/menus/window_dialog_tables.cpp
    src/menus/window_dialog_data.cpp
    src/menus/window_dialog_bindings.cpp
    src/menus/window_dialog_events.cpp
    src/menus/window_dialog_action.cpp
    src/menus/window_dialog_button_state.cpp
    src/menus/window_dialog_commands.cpp
    src/menus/layout_layered_text.cpp
    src/menus/layout_label_button.cpp
    src/menus/layout_layered_state.cpp
    src/menus/window_dialog_state_setter.cpp
    src/menus/layout_layered_methods.cpp
    src/menus/layout_layered_lifetime.cpp
    src/menus/layout_layered_draw.cpp
    src/menus/layout_layered_table.cpp
    src/menus/layout_button_shared.cpp
    src/menus/layout_button_tables.cpp
    src/menus/layout_composite_sprite.cpp
    src/menus/layout_composite_sprite_methods.cpp
    src/menus/layout_composite_sprite_table.cpp
    src/menus/layout_selection_group.cpp
    src/menus/layout_selection_group_abi.cpp
    src/menus/layout_selection_group_table.cpp
    src/menus/layout_slider.cpp
    src/menus/layout_slider_sprite.cpp
    src/menus/layout_slider_events.cpp
    src/menus/layout_slider_abi.cpp
    src/menus/layout_slider_tables.cpp
    src/menus/layout_repeat_button.cpp
    src/menus/layout_repeat_button_abi.cpp
    src/menus/layout_repeat_button_tables.cpp
    src/menus/layout_repeat_group.cpp
    src/menus/layout_repeat_group_abi.cpp
    src/menus/layout_repeat_group_tables.cpp
    src/menus/layout_composite_button.cpp
    src/menus/layout_composite_button_state.cpp
    src/menus/layout_composite_button_table.cpp
    src/menus/layout_tiled_button.cpp
    src/menus/layout_bitmap_observer.cpp
    src/menus/layout_bitmap_observer_events.cpp
    src/menus/layout_bitmap_observer_lifetime.cpp
    src/menus/layout_bitmap_observer_routes.cpp
    src/menus/layout_bitmap_observer_tables.cpp
    src/menus/layout_tiled_sprite.cpp
    src/menus/layout_tiled_button_state.cpp
    src/menus/layout_tiled_draw.cpp
    src/menus/layout_tiled_tables.cpp
    src/menus/layout_control_list.cpp
    src/menus/layout_control_lifetime.cpp
    src/menus/layout_button_lifetime.cpp
    src/menus/layout_control_state.cpp
    src/menus/layout_control_configuration.cpp
    src/menus/menu_voice_factory.cpp
    src/menus/menu_voice_lifetime.cpp
    src/menus/menu_voice_pool.cpp
    src/menus/menu_voice_startup.cpp
    src/menus/menu_voice_data.cpp
    src/menus/menu_sound_bridge.cpp
    src/menus/button_input_dispatch.cpp
    src/menus/button_audio_activation.cpp
    src/menus/button_pointer_events.cpp
    src/menus/layout_layered_size.cpp
    src/core/game_server_model_link.cpp
    src/core/game_server_model_prepare.cpp
    src/core/game_server_model_damage_events.cpp
    src/core/game_server_track_dispatch.cpp
    src/core/game_server_track_finish.cpp
    src/core/game_server_track_child_finish.cpp
    src/core/game_server_track_geometry_providers.cpp
    src/core/game_server_track_pair_distance.cpp
    src/core/game_server_track_pair_braking.cpp
    src/core/game_server_track_pair_curve.cpp
    src/core/game_server_track_cache.cpp
    src/core/game_server_track_pit.cpp
    src/core/game_server_track_responses.cpp
    src/core/game_server_track_pair_gate.cpp
    src/core/game_server_track_pair_limit.cpp
    src/core/game_server_track_controls.cpp
    src/core/game_session_stage.cpp
    src/core/game_server_track_configuration.cpp
    src/core/game_server_track_targets.cpp
    src/core/game_server_track_pending.cpp
    src/core/game_server_track_model_update.cpp
    src/core/game_server_track_model_update_values.cpp
    src/core/game_server_track_response_prepare.cpp
    src/core/game_server_track_response_apply.cpp
    src/core/game_server_track_response_deposit.cpp
    src/core/game_server_track_child_rank.cpp
    src/core/game_server_track_child_update.cpp
    src/core/game_server_track_frame.cpp
    src/core/game_server_track_protected_read.cpp
    src/core/game_server_track_reset_receive.cpp
    src/core/game_server_track_reset_startup.cpp
    src/core/game_server_track_reset_startup_data.cpp
    src/core/game_server_receive_extended.cpp
    src/core/game_server_decode_extended.cpp
    src/core/game_server_frame_decode.cpp
    src/core/short_model_decode.cpp
    src/core/short_model_prediction.cpp
    src/core/short_model_angles.cpp
    src/core/short_model_quaternion.cpp
    src/core/game_server_track_extended_packet.cpp
    src/core/game_server_track_frame_damage.cpp
    src/core/game_server_track_notify_gates.cpp
    src/core/game_server_track_response_values.cpp
    src/core/game_server_track_neighbors.cpp
    src/core/game_server_track_input.cpp
    src/core/game_server_track_input_token.cpp
    src/core/game_server_model_initialization.cpp
    src/core/game_server_model_prepare_state.cpp
    src/core/game_server_model_prepare_damage.cpp
    src/core/game_server_model_prepare_sample.cpp
    src/core/game_server_model_prepare_weights.cpp
    src/core/game_server_model_damage_receive.cpp
    src/core/game_server_model_damage_fields.cpp
    src/core/game_server_model_damage_adjust.cpp
    src/core/game_server_model_weight_response.cpp
    src/core/game_server_model_weight_controls.cpp
    src/core/game_server_model_weight_update.cpp
    src/core/game_server_model_weight_initialize.cpp
    src/core/game_server_model_weight_configuration.cpp
    src/core/game_server_packet_values.cpp
    src/network/session_transfer_accept.cpp
    src/network/rts_message_queue.cpp
    src/network/rts_task_callbacks.cpp
    src/network/rts_runtime_startup.cpp
    src/network/rts_runtime_printf.cpp
    src/network/rts_runtime_stdio_buffer.cpp
    src/network/rts_error_console.cpp
    src/network/rts_error_registers.cpp
    src/network/rts_error_numeric.cpp
    src/network/rts_error_formatter.cpp
    src/network/rts_error_output.cpp
    src/network/rts_error_debugger.cpp
    src/network/rts_error_startup.cpp
    src/network/rts_options_profile.cpp
    src/network/rts_runtime_options.cpp
    src/network/rts_runtime_cpu.cpp
    src/network/rts_runtime_memory_lifecycle.cpp
    src/network/rts_runtime_file_lifecycle.cpp
    src/network/rts_runtime_file_helpers.cpp
    src/network/rts_runtime_profile_shutdown.cpp
    src/network/rts_formatter_output.cpp
    src/network/rts_formatter_descriptor.cpp
    src/network/rts_message_queue_lifetime.cpp
    src/network/rts_message_format.cpp
    src/network/rts_stream_formatter.cpp
    src/network/rts_stream_formatter_arguments.cpp
    src/network/rts_stream_formatter_output.cpp
    src/network/rts_stream_formatter_wide.cpp
    src/network/rts_stream_formatter_divide.cpp
    src/network/rts_product_version.cpp
    src/network/rts_product_version_queries.cpp
    src/network/rts_product_version_parse.cpp
    src/network/rts_product_initialize.cpp
    src/network/rts_product_startup.cpp
    src/network/rts_product_number.cpp
    src/graphics/ogl_first_context_data.cpp
    src/graphics/ogl_bitmap_font.cpp
    src/graphics/ogl_capability_startup.cpp
    src/graphics/ogl_pbuffer.cpp
    src/graphics/ogl_resource_constructor.cpp
    src/graphics/ogl_effect_textures.cpp
    src/graphics/ogl_effect_texture_sequence.cpp
    src/graphics/ogl_resource_view.cpp
    src/graphics/ogl_extension_tokens.cpp
    src/graphics/ogl_first_context_textures.cpp
    src/graphics/ogl_multitexture_probe.cpp
    src/graphics/ogl_capability_probe.cpp
    src/graphics/ogl_shared_exit_callback.cpp
    src/graphics/ogl_white_resource_values.cpp
    src/graphics/ogl_white_resource_cache.cpp
    src/graphics/ogl_white_resource_lifetime.cpp
    src/graphics/ogl_texture_construct.cpp
    src/graphics/ogl_texture_alpha.cpp
    src/graphics/ogl_texture_populate.cpp
    src/graphics/ogl_texture_upload_control.cpp
    src/graphics/ogl_texture_upload_format.cpp
    src/graphics/ogl_texture_upload_probe.cpp
    src/graphics/ogl_texture_upload_names.cpp
    src/graphics/ogl_texture_upload_level.cpp
    src/graphics/ogl_texture_upload_accounting.cpp
    src/graphics/ogl_texture_upload_data.cpp
    src/graphics/ogl_texture_convert_surface.cpp
    src/graphics/ogl_texture_convert_tiles.cpp
    src/graphics/ogl_texture_convert_blocks.cpp
    src/graphics/ogl_texture_evict.cpp
    src/graphics/ogl_texture_pressure_data.cpp
    src/graphics/ogl_texture_refresh.cpp
    src/graphics/ogl_texture_refresh_data.cpp
    src/graphics/ogl_image_paths.cpp
    src/graphics/ogl_image_load.cpp
    src/graphics/ogl_image_cache.cpp
    src/graphics/ogl_image_lifetime.cpp
    src/graphics/ogl_image_strings.cpp
    src/graphics/ogl_image_cache_startup.cpp
    src/graphics/ogl_image_cache_teardown.cpp
    src/graphics/ogl_image_cache_allocator.cpp
    src/graphics/ogl_image_acquire.cpp
    src/graphics/ogl_image_surface_upload.cpp
    src/graphics/ogl_named_cache_insert.cpp
    src/graphics/ogl_named_cache_keys.cpp
    src/graphics/ogl_named_resource_acquire.cpp
    src/graphics/ogl_named_resource_shape.cpp
    src/graphics/ogl_named_resource_reference.cpp
    src/graphics/ogl_named_base_tables.cpp
    src/core/crt_multibyte_character_native.cpp
    src/core/crt_wide_output_native.cpp
    src/graphics/ogl_named_resource_populate.cpp
    src/graphics/ogl_named_resource_pixels.cpp
    src/graphics/ogl_named_resource_convert.cpp
    src/graphics/ogl_named_resource_destroy.cpp
    src/graphics/ogl_named_resource_destroy_textures.cpp
    src/graphics/ogl_named_resource_delete.cpp
    src/graphics/ogl_named_resource_regions.cpp
    src/graphics/ogl_named_resource_virtuals.cpp
    src/graphics/ogl_named_region_construct_draw.cpp
    src/graphics/ogl_named_resource_empty.cpp
    src/graphics/ogl_named_resource_draw.cpp
    src/graphics/ogl_named_region_texture.cpp
    src/graphics/ogl_named_resource_split.cpp
    src/graphics/ogl_named_cache_lifecycle.cpp
    src/graphics/ogl_unused_resource_create.cpp
    src/menus/sound_resource_load.cpp
    src/menus/sound_resource_data.cpp
    src/menus/sound_resource_strings.cpp
    src/menus/sound_variant_profile.cpp
    src/menus/sound_variant_profile_data.cpp
    src/menus/environment_volume.cpp
    src/menus/sound_bank_pool_startup.cpp
    src/menus/sound_bank_pool_allocators.cpp
    src/menus/sound_bank_resource_base.cpp
    src/menus/sound_bank_resource_constructors.cpp
    src/menus/sound_bank_resource_lifetime.cpp
    src/menus/sound_bank_resource_scale.cpp
    src/menus/sound_bank_resource_tables.cpp
    src/menus/sound_bank_resource_clone.cpp
    src/menus/sound_bank_resource_control.cpp
    src/menus/sound_bank_finish.cpp
    src/menus/sound_bank_weight_data.cpp
    src/menus/sound_bank_playback_dispatch.cpp
    src/menus/sound_bank_pcm_copy.cpp
    src/menus/sound_bank_pcm_add.cpp
    src/menus/sound_bank_mmx_import.cpp
    src/menus/audio_channel_process.cpp
    src/menus/audio_priority_insert.cpp
    src/menus/audio_voice_update.cpp
    src/menus/audio_voice_vector.cpp
    src/menus/audio_tick_references.cpp
    src/menus/audio_tick_lists.cpp
    src/menus/audio_tick_mode.cpp
    src/menus/audio_registration_lists_startup.cpp
    src/menus/audio_reference_rings_startup.cpp
    src/menus/audio_current_root_startup.cpp
    src/menus/audio_registration_erase.cpp
    src/menus/audio_voice_registration.cpp
    src/menus/audio_queue_control.cpp
    src/menus/audio_device_end.cpp
    src/menus/sound_dispatch.cpp
    src/menus/sound_dispatch_profile.cpp
    src/menus/sound_dispatch_source.cpp
    src/menus/rts_streaming_source_data.cpp
    src/menus/rts_streaming_source_startup.cpp
    src/menus/rts_streaming_source_pool.cpp
    src/menus/rts_streaming_source_control.cpp
    src/menus/rts_streaming_source_lifetime.cpp
    src/menus/rts_streaming_source_segments.cpp
    src/menus/rts_streaming_source_seek.cpp
    src/menus/rts_streaming_source_pump.cpp
    src/menus/rts_streaming_source_read.cpp
    src/menus/callback_voice_pool.cpp
    src/menus/callback_voice_lifetime.cpp
    src/menus/callback_voice_clone.cpp
    src/menus/callback_voice_methods.cpp
    src/core/task_dispatch.cpp
    src/core/task_update_drain.cpp
    src/core/task_update_drain_data.cpp
    src/core/task_feedback.cpp
    src/core/task_feedback_mode.cpp
    src/core/task_foreground.cpp
    src/core/main_task_exports.cpp
    src/core/task_rate_adjust.cpp
    src/core/bounded_copy.cpp
    src/core/exit_registration.cpp
    src/core/string_compare.cpp
    src/core/string_compare_n.cpp
    src/core/string_last_character.cpp
    src/core/string_search.cpp
    src/core/locale_lower.cpp
    src/core/locale_classify.cpp
    src/core/locale_length.cpp
    src/core/locale_map.cpp
    src/core/locale_character_type.cpp
    src/core/locale_native_data.cpp
    src/core/locale_data.cpp
    src/core/crt_lock_data.cpp
    src/core/crt_lock_initialize.cpp
    src/core/crt_lock_acquire.cpp
    src/core/crt_lock_delete.cpp
    src/core/crt_error.cpp
    src/core/crt_strings.cpp
    src/core/crt_error_text_data.cpp
    src/core/crt_error_write.cpp
    src/core/crt_message_box.cpp
    src/core/crt_termination.cpp
    src/core/crt_termination_data.cpp
    src/core/crt_termination_walker.cpp
    src/core/crt_exit_handles.cpp
    src/core/crt_stream_cleanup.cpp
    src/core/crt_stream_flush.cpp
    src/core/crt_stream_close.cpp
    src/core/crt_descriptor_close.cpp
    src/core/crt_descriptor_initialize.cpp
    src/core/crt_descriptor_delete.cpp
    src/core/crt_descriptor_allocate.cpp
    src/core/crt_descriptor_assign.cpp
    src/core/crt_descriptor_adopt.cpp
    src/core/crt_descriptor_commit.cpp
    src/core/crt_descriptor_handle.cpp
    src/core/crt_descriptor_lock.cpp
    src/core/crt_descriptor_seek.cpp
    src/core/crt_descriptor_write.cpp
    src/core/crt_static_stream_data.cpp
    src/core/crt_stream_close_single.cpp
    src/core/crt_stream_lock_pointer.cpp
    src/core/crt_stream_free_buffer.cpp
    src/core/crt_stream_locks.cpp
    src/core/crt_stream_single_flush.cpp
    src/core/crt_stream_buffer_flush.cpp
    src/core/crt_stream_write.cpp
    src/core/crt_stream_select.cpp
    src/core/crt_stream_open.cpp
    src/core/crt_descriptor_open.cpp
    src/core/crt_descriptor_resize.cpp
    src/core/crt_heap_data.cpp
    src/core/crt_new_handler.cpp
    src/core/crt_heap_allocate.cpp
    src/core/crt_heap_free.cpp
    src/core/crt_heap_callocate.cpp
    src/core/crt_fill.cpp
    src/core/crt_seh_handler.cpp
    src/core/crt_seh_guard.cpp
    src/core/crt_seh_local.cpp
    src/core/crt_seh_notify.cpp
    src/core/crt_seh_data.cpp
    src/core/crt_heap_size.cpp
    src/core/crt_heap_resize.cpp
    src/core/crt_heap_resize_data.cpp
    src/core/crt_small_heap_resize.cpp
    src/core/crt_old_small_heap_resize.cpp
    src/core/crt_small_heap_initialize.cpp
    src/core/crt_small_heap_find.cpp
    src/core/crt_small_heap_region.cpp
    src/core/crt_small_heap_group.cpp
    src/core/crt_small_heap_allocate.cpp
    src/core/crt_small_heap_free.cpp
    src/core/crt_old_small_heap_data.cpp
    src/core/crt_old_small_heap_find.cpp
    src/core/crt_old_small_heap_initialize.cpp
    src/core/crt_old_small_heap_release.cpp
    src/core/crt_old_small_heap_trim.cpp
    src/core/crt_old_small_heap_free.cpp
    src/core/crt_old_small_heap_allocate.cpp
    src/core/crt_old_small_heap_page.cpp
    src/core/crt_unsigned_multiply.cpp
    src/core/crt_unsigned_divide.cpp
    src/core/crt_unsigned_remainder.cpp
    src/core/crt_signed_divide.cpp
    src/core/crt_module_linker_version.cpp
    src/core/crt_heap_threshold.cpp
    src/core/crt_stack_probe.cpp
    src/core/crt_heap_startup_data.cpp
    src/core/crt_heap_select.cpp
    src/core/crt_heap_start.cpp
    src/core/crt_heap_destroy.cpp
    src/core/crt_process_fatal.cpp
    src/core/crt_process_initializers.cpp
    src/core/crt_process_argument_tail.cpp
    src/core/crt_process_startup_data.cpp
    src/core/crt_c_initializer_data.cpp
    src/core/crt_stream_initialize.cpp
    src/core/crt_time_initialize.cpp
    src/core/crt_filter_install.cpp
    src/core/crt_unhandled_filter.cpp
    src/core/crt_multiply.cpp
    src/core/crt_environment_capture.cpp
    src/core/crt_environment_initialize.cpp
    src/core/crt_multibyte_initialize.cpp
    src/core/crt_set_multibyte_codepage.cpp
    src/core/crt_multibyte_data.cpp
    src/core/crt_resolve_multibyte_codepage.cpp
    src/core/crt_multibyte_locale.cpp
    src/core/crt_reset_multibyte.cpp
    src/core/crt_build_multibyte_case.cpp
    src/core/crt_initialize_arguments.cpp
    src/core/crt_parse_arguments.cpp
    src/core/crt_is_lead_byte.cpp
    src/core/crt_classify_byte.cpp
    src/core/crt_initialize_math.cpp
    src/core/crt_install_float_entries.cpp
    src/core/crt_processor_fdiv_flag.cpp
    src/core/crt_fdiv_probe.cpp
    src/core/crt_initialize_precision.cpp
    src/core/crt_control_fp.cpp
    src/core/crt_control_x87.cpp
    src/core/crt_decode_x87_control.cpp
    src/core/crt_encode_x87_control.cpp
    src/core/crt_math_probe_data.cpp
    src/core/crt_float_unavailable.cpp
    src/core/crt_float_convert.cpp
    src/core/crt_float_output.cpp
    src/core/crt_float_assign.cpp
    src/core/crt_float_decimal.cpp
    src/core/crt_float_adjust.cpp
    src/core/crt_float_exponential.cpp
    src/core/crt_float_fixed.cpp
    src/core/crt_float_general.cpp
    src/core/crt_scan_double.cpp
    src/core/crt_scan_float.cpp
    src/core/crt_float_decimal_data.cpp
    src/core/crt_float_digits.cpp
    src/core/crt_round_float_digits.cpp
    src/core/crt_write_float_exponent.cpp
    src/core/crt_write_float_fixed.cpp
    src/core/crt_double_to_extended.cpp
    src/core/crt_extended_to_double.cpp
    src/core/crt_extended_to_float.cpp
    src/core/crt_shift_float_text.cpp
    src/core/crt_convert_extended.cpp
    src/core/crt_round_mantissa.cpp
    src/core/crt_copy_mantissa.cpp
    src/core/crt_zero_mantissa.cpp
    src/core/crt_mantissa_is_zero.cpp
    src/core/crt_shift_mantissa.cpp
    src/core/crt_mantissa_tail_zero.cpp
    src/core/crt_increment_mantissa.cpp
    src/core/crt_add_mantissa_word.cpp
    src/core/crt_float_backend_data.cpp
    src/core/crt_format_extended.cpp
    src/core/crt_scan_extended.cpp
    src/core/crt_scale_extended.cpp
    src/core/crt_multiply_extended.cpp
    src/core/crt_shift_extended_left.cpp
    src/core/crt_shift_extended_right.cpp
    src/core/crt_add_extended_words.cpp
    src/core/crt_digits_to_extended.cpp
    src/core/crt_float_producer_data.cpp
    src/core/crt_format.cpp
    src/core/crt_format_stream.cpp
    src/core/crt_diagnostic_output.cpp
    src/core/crt_flush_character.cpp
    src/core/crt_output_character.cpp
    src/core/crt_output_repeated.cpp
    src/core/crt_output_span.cpp
    src/core/crt_format_arguments.cpp
    src/core/crt_wide_character.cpp
    src/core/crt_wide_character_native.cpp
    src/core/crt_unsigned_arithmetic64.cpp
    src/core/crt_descriptor_is_tty.cpp
    src/core/crt_allocate_stream_buffer.cpp
    src/core/crt_seek_descriptor.cpp
    src/core/crt_formatted_output_data.cpp
    src/core/crt_filter_validate.cpp
    src/core/crt_upper.cpp
    src/core/crt_upper_native.cpp
    src/core/crt_strtol.cpp
    src/core/crt_strtoul.cpp
    src/core/crt_integer_parse.cpp
    src/core/crt_x87_classifier.cpp
    src/core/crt_x87_engines.cpp
    src/core/crt_x87_acos.cpp
    src/core/crt_x87_acos_data.cpp
    src/core/crt_x87_support.cpp
    src/core/crt_x87_error_frame.cpp
    src/core/crt_x87_data.cpp
    src/core/crt_x87_error_dispatch.cpp
    src/core/crt_x87_exception_record.cpp
    src/core/crt_x87_masked.cpp
    src/core/crt_x87_mantissa.cpp
    src/core/crt_x87_status.cpp
    src/core/crt_x87_errno.cpp
    src/core/crt_x87_error_data.cpp
    src/core/task_sync.cpp
    src/core/task_data.cpp
    src/core/task_clock.cpp
    src/core/task_timer.cpp
    src/core/task_clock_math.cpp
    src/core/task_services.cpp
    src/core/task_thread.cpp
    src/core/task_thread_start.cpp
    src/graphics/pixels.cpp
    src/graphics/surface_allocation.cpp
    src/graphics/surface_conversion.cpp
    src/graphics/surface_load.cpp
    src/graphics/main_image.cpp
    src/graphics/main_surface.cpp
    src/graphics/main_surface_validation.cpp
    src/graphics/main_bitmap.cpp
    src/graphics/main_renderer.cpp
    src/graphics/main_renderer_surface.cpp
    src/graphics/main_renderer_session_resource.cpp
    src/graphics/main_renderer_window.cpp
    src/graphics/main_image_named_stp.cpp
    src/graphics/renderer_callbacks.cpp
    src/graphics/renderer_clone_objects.cpp
    src/graphics/renderer_clone_copy.cpp
    src/graphics/renderer_clone_lifetime.cpp
    src/graphics/renderer_clone_archive.cpp
    src/graphics/renderer_bicubic_geometry.cpp
    src/graphics/renderer_clone_graph.cpp
    src/graphics/renderer_clone_tables.cpp
    src/graphics/persistent_object.cpp
    src/graphics/renderer_vertices_lifetime.cpp
    src/graphics/renderer_vertices_access.cpp
    src/graphics/renderer_vertices_archive.cpp
    src/graphics/renderer_vertices_copy.cpp
    src/graphics/renderer_vertices_tables.cpp
    src/graphics/renderer_triangles_lifetime.cpp
    src/graphics/renderer_triangles_access.cpp
    src/graphics/renderer_triangles_archive.cpp
    src/graphics/renderer_triangles_mesh.cpp
    src/graphics/renderer_triangles_tables.cpp
    src/graphics/renderer_shape_lifetime.cpp
    src/graphics/renderer_shape_access.cpp
    src/graphics/renderer_shape_archive.cpp
    src/graphics/renderer_shape_graph.cpp
    src/graphics/renderer_shape_tables.cpp
    src/graphics/renderer_appearance_lifetime.cpp
    src/graphics/renderer_appearance_access.cpp
    src/graphics/renderer_appearance_archive.cpp
    src/graphics/renderer_appearance_graph.cpp
    src/graphics/renderer_appearance_tables.cpp
    src/graphics/renderer_texture_lifetime.cpp
    src/graphics/renderer_texture_access.cpp
    src/graphics/renderer_texture_table.cpp
    src/graphics/renderer_texture_copy.cpp
    src/graphics/renderer_texture_load.cpp
    src/graphics/renderer_texture_cache_lookup.cpp
    src/graphics/renderer_texture_cache_data.cpp
    src/graphics/renderer_texture_cache_initialize.cpp
    src/graphics/renderer_texture_cache_startup.cpp
    src/graphics/renderer_texture_cache_clear.cpp
    src/graphics/renderer_texture_cache_nodes.cpp
    src/graphics/renderer_texture_cache_insert.cpp
    src/graphics/renderer_texture_cache_key.cpp
    src/graphics/renderer_texture_cache_allocator.cpp
    src/graphics/renderer_texture_cache_image.cpp
    src/graphics/renderer_texture_image_filename.cpp
    src/graphics/renderer_texture_image_renderer.cpp
    src/graphics/renderer_texture_image_load.cpp
    src/graphics/renderer_texture_image_skip.cpp
    src/graphics/renderer_texture_image_lifetime.cpp
    src/graphics/renderer_texture_image_cache_end.cpp
    src/graphics/renderer_texture_image_cache_erase.cpp
    src/graphics/renderer_texture_caller_path.cpp
    src/graphics/renderer_texture_caller_file.cpp
    src/graphics/renderer_texture_caller_bind.cpp
    src/graphics/renderer_texture_caller_references.cpp
    src/graphics/ogl_texture_bind.cpp
    src/graphics/ogl_texture_lookup.cpp
    src/graphics/ogl_texture_key.cpp
    src/graphics/ogl_native_memory.cpp
    src/graphics/rts_program_profile_native.cpp
    src/graphics/rts_program_profile_native_data.cpp
    src/graphics/rts_program_profile_setters.cpp
    src/graphics/ogl_startup_profile.cpp
    src/graphics/ogl_startup_profile_number.cpp
    src/graphics/ogl_startup_profile_data.cpp
    src/graphics/ogl_startup_fallback.cpp
    src/graphics/ogl_startup_fallback_data.cpp
    src/graphics/ogl_configuration_construct.cpp
    src/graphics/ogl_configuration_construct_data.cpp
    src/graphics/ogl_display_profile.cpp
    src/graphics/ogl_display_profile_data.cpp
    src/graphics/ogl_benchmark_textures.cpp
    src/graphics/ogl_benchmark_texture_data.cpp
    src/graphics/ogl_benchmark_progress.cpp
    src/graphics/ogl_benchmark_progress_data.cpp
    src/graphics/ogl_present.cpp
    src/graphics/ogl_frame_timing.cpp
    src/graphics/ogl_present_timing_data.cpp
    src/graphics/ogl_lod_control.cpp
    src/graphics/ogl_lod_control_data.cpp
    src/graphics/ogl_benchmark_draw.cpp
    src/graphics/ogl_benchmark_draw_data.cpp
    src/graphics/ogl_adaptive_benchmark.cpp
    src/graphics/ogl_adaptive_benchmark_data.cpp
    src/graphics/ogl_configuration_warmup.cpp
    src/graphics/ogl_configuration_filter.cpp
    src/graphics/main_renderer_configuration.cpp
    src/graphics/ogl_configuration_warmup_data.cpp
    src/graphics/main_renderer_texture_warmup.cpp
    src/graphics/ogl_texture_cache_search.cpp
    src/graphics/ogl_texture_cache_insert.cpp
    src/graphics/ogl_resource_reader_cache.cpp
    src/graphics/ogl_resource_reader_data.cpp
    src/graphics/ogl_resource_reader_insert.cpp
    src/graphics/ogl_resource_reader_lifecycle.cpp
    src/graphics/ogl_resource_reader_startup.cpp
    src/graphics/ogl_texture_name_compare.cpp
    src/graphics/ogl_texture_allocator_provider.cpp
    src/graphics/ogl_texture_locale_locks.cpp
    src/graphics/ogl_texture_character_classify.cpp
    src/graphics/ogl_space_bridge_10059edb.cpp
    src/graphics/ogl_text_classify.cpp
    src/graphics/ogl_text_mapping.cpp
    src/graphics/ogl_text_state.cpp
    src/graphics/ogl_lock_state.cpp
    src/graphics/ogl_lock_lifetime.cpp
    src/graphics/ogl_heap_retry.cpp
    src/graphics/ogl_heap_allocate.cpp
    src/graphics/ogl_heap_free.cpp
    src/graphics/ogl_heap_initialize.cpp
    src/graphics/ogl_heap_state.cpp
    src/graphics/ogl_heap_selector.cpp
    src/graphics/ogl_heap_linker_version.cpp
    src/graphics/ogl_heap_selector_strings.cpp
    src/graphics/ogl_heap_integer_entry.cpp
    src/graphics/ogl_integer_parse.cpp
    src/graphics/ogl_integer_upper.cpp
    src/graphics/ogl_integer_error.cpp
    src/graphics/ogl_integer_state.cpp
    src/graphics/ogl_new_handler.cpp
    src/graphics/ogl_text_length.cpp
    src/graphics/ogl_stack_probe.cpp
    src/graphics/ogl_exception_dispatch.cpp
    src/graphics/ogl_exception_unwind.cpp
    src/graphics/ogl_exception_notify.cpp
    src/graphics/ogl_memory_fill.cpp
    src/graphics/ogl_texture_exit_list.cpp
    src/graphics/bmp_headers.cpp
    src/graphics/bmp_uncompressed.cpp
    src/graphics/bmp_rle.cpp
    src/graphics/bmp_pixels.cpp
    src/menus/menu_flag.cpp
    src/menus/series_selection.cpp
    src/menus/resource_manager.cpp
    src/menus/resource_manager_cleanup.cpp
    src/menus/resource_tree_cleanup.cpp
    src/menus/resource_load.cpp
    src/menus/resource_rotations.cpp
    src/menus/resource_remove.cpp
    src/menus/resource_nodes.cpp
    src/menus/resource_insert.cpp
    src/menus/resource_allocator.cpp
    src/menus/resource_objects.cpp
    src/menus/resource_tables.cpp
    src/menus/bff_tree.cpp
    src/menus/bff_cleanup.cpp
    src/menus/resource_read.cpp
    src/menus/bff_input.cpp
    src/menus/bff_input_primitives.cpp
    src/menus/bff_lookup.cpp
    src/menus/bff_metrics.cpp
    src/menus/bff_draw.cpp
    src/menus/wave_buffer_primitives.cpp
    src/menus/wave_mmio.cpp
    src/menus/wave_input.cpp
    src/menus/wave_factory.cpp
    src/menus/wave_voice.cpp
    src/menus/wave_voice_allocator.cpp
    src/menus/wave_voice_pool.cpp
    src/menus/wave_voice_primitives.cpp
    src/menus/wave_voice_lifetime.cpp
    src/menus/wave_compressed_pool.cpp
    src/menus/wave_voice_base_tables.cpp
    src/menus/wave_voice_mono_table.cpp
    src/menus/wave_voice_clone.cpp
    src/menus/wave_voice_mono.cpp
    src/menus/wave_voice_mono_22050_table.cpp
    src/menus/wave_voice_mono_22050_pool.cpp
    src/menus/wave_voice_mono_22050_lifetime.cpp
    src/menus/wave_voice_mono_22050_length.cpp
    src/menus/wave_voice_mono_22050_construct.cpp
    src/menus/wave_voice_mono_5500_construct.cpp
    src/menus/wave_voice_mono_5500_lifetime.cpp
    src/menus/wave_voice_mono_5500_playback.cpp
    src/menus/wave_voice_mono_5500_pool.cpp
    src/menus/wave_voice_mono_5500_table.cpp
    src/menus/wave_voice_mono_22050_clone.cpp
    src/menus/wave_voice_mono_22050_playback.cpp
    src/menus/wave_voice_mono_22050_16_table.cpp
    src/menus/wave_voice_mono_22050_16_pool.cpp
    src/menus/wave_voice_mono_22050_16_lifetime.cpp
    src/menus/wave_voice_mono_22050_16_length.cpp
    src/menus/wave_voice_mono_22050_16_construct.cpp
    src/menus/wave_voice_mono_22050_16_clone.cpp
    src/menus/wave_voice_mono_22050_16_playback.cpp
    src/menus/wave_voice_stereo_22050_16_lifetime.cpp
    src/menus/wave_compressed_callbacks.cpp
    src/menus/wave_compressed_primitives.cpp
    src/menus/wave_compressed_decode.cpp
    src/menus/wave_compressed_decoder_playback.cpp
    src/menus/wave_compressed_lifetime.cpp
    src/menus/wave_compressed_voice_pool.cpp
    src/menus/wave_compressed_state_storage.cpp
    src/menus/wave_compressed_startup.cpp
    src/menus/wave_compressed_voice_table.cpp
    src/menus/wave_compressed_clone.cpp
    src/menus/audio_root_data.cpp
    src/menus/audio_root_pool.cpp
    src/menus/audio_root_voice.cpp
    src/menus/audio_root_spatial.cpp
    src/menus/audio_root_spatial_data.cpp
    src/menus/audio_root_dispatch.cpp
    src/menus/audio_root_reference.cpp
    src/menus/audio_root_registry.cpp
    src/menus/audio_root_registry_pool.cpp
    src/menus/audio_root_registry_startup.cpp
    src/menus/audio_root_registry_data.cpp
    src/menus/audio_root_startup.cpp
    src/menus/audio_root_lifetime.cpp
    src/menus/audio_root_control.cpp
    src/menus/audio_device_begin.cpp
    src/menus/server_audio_device.cpp
    src/menus/server_wave_voice.cpp
    src/menus/audio_startup.cpp
    src/menus/audio_startup_data.cpp
    src/menus/audio_option_getters.cpp
    src/menus/audio_channel_registration.cpp
    src/menus/audio_channel_pool_initialize.cpp
    src/menus/audio_channel_lists_startup.cpp
    src/menus/audio_channel_lists_dispose.cpp
    src/menus/audio_channel_targets.cpp
    src/menus/audio_channel_buffer_allocate.cpp
    src/menus/audio_channel_buffer_trim.cpp
    src/menus/audio_channel_buffer_reconcile.cpp
    src/menus/audio_channel_reconcile_data.cpp
    src/menus/audio_option_bridges.cpp
    src/menus/audio_option_controls.cpp
    src/menus/audio_backend_one_data.cpp
    src/menus/audio_backend_one_pool.cpp
    src/menus/audio_backend_one_startup.cpp
    src/menus/audio_backend_one_factory.cpp
    src/menus/audio_backend_one_lifetime.cpp
    src/menus/audio_backend_one_buffer.cpp
    src/menus/audio_backend_one_native.cpp
    src/menus/audio_backend_one_listener.cpp
    src/menus/audio_backend_three_data.cpp
    src/menus/audio_backend_three_pool.cpp
    src/menus/audio_backend_three_startup.cpp
    src/menus/audio_backend_three_factory.cpp
    src/menus/audio_backend_three_lifetime.cpp
    src/menus/audio_backend_three_buffer.cpp
    src/menus/audio_backend_three_native.cpp
    src/menus/audio_backend_three_listener.cpp
    src/menus/audio_backend_three_properties.cpp
    src/menus/audio_backend_dispatch_data.cpp
    src/menus/audio_backend_buffer.cpp
    src/menus/audio_backend_listener.cpp
    src/menus/audio_direct_sound_create.cpp
    src/menus/audio_direct_sound_import.cpp
    src/menus/audio_object_delete.cpp
    src/menus/audio_rate_limits.cpp
    src/menus/audio_volume.cpp
    src/menus/audio_buffer_data.cpp
    src/menus/audio_buffer_tables.cpp
    src/menus/audio_buffer_constructor.cpp
    src/menus/audio_buffer_native.cpp
    src/menus/audio_buffer_lifetime.cpp
    src/menus/audio_buffer_pool.cpp
    src/menus/audio_buffer_startup.cpp
    src/menus/audio_buffer_zero.cpp
    src/menus/audio_buffer_voice.cpp
    src/menus/audio_buffer_scalar.cpp
    src/menus/audio_buffer_leaf.cpp
    src/menus/audio_buffer_scalar_data.cpp
    src/menus/audio_buffer_spatial.cpp
    src/menus/audio_buffer_restore.cpp
    src/menus/audio_buffer_process.cpp
    src/menus/audio_buffer_process_data.cpp
    src/menus/audio_buffer_update.cpp
    src/menus/audio_buffer_update_data.cpp
    src/menus/audio_listener_transform.cpp
    src/menus/audio_backend_two_tables.cpp
    src/menus/audio_backend_two_pool.cpp
    src/menus/audio_backend_two_startup.cpp
    src/menus/audio_backend_two_factory.cpp
    src/menus/audio_backend_two_lifetime.cpp
    src/menus/audio_backend_two_native.cpp
    src/menus/bff_vertical.cpp
    src/menus/view_primitives.cpp
    src/menus/view_tables.cpp
    src/menus/view_table_primitives.cpp
    src/menus/view_resource_methods.cpp
    src/menus/view_object_initialize.cpp
    src/menus/view_resource_initialize.cpp
    src/menus/view_resource_invalidate.cpp
    src/menus/foreground_view_reset.cpp
    src/menus/view_selection.cpp
    src/menus/view_lifecycle.cpp
    src/menus/view_cleanup.cpp
    src/menus/view_release.cpp
    src/menus/view_resource_notify.cpp
    src/menus/view_registry_lifecycle.cpp
    src/menus/view_registry_remove.cpp
    src/menus/view_registry_insert.cpp
    src/menus/view_registry_bind.cpp
    src/menus/view_registry_child_remove.cpp
    src/menus/view_registry_primary_cleanup.cpp
    src/menus/view_registry_dispose.cpp
    src/menus/view_object_dispose.cpp
    src/menus/view_object_destroy.cpp
    src/menus/view_object_dispatch.cpp
    src/menus/view_registry_attach.cpp
    src/menus/view_registry_rectangle.cpp
    src/menus/view_registry_geometry_refresh.cpp
    src/menus/view_registry_child_initialize.cpp
    src/menus/view_registry_child_create.cpp
    src/menus/view_registry_geometry_data.cpp
    src/menus/view_registry_clock.cpp
    src/menus/view_registry_update.cpp
    src/menus/view_registry_renderer.cpp
    src/menus/view_registry_renderer_text.cpp
    src/menus/view_registry_renderer_fill.cpp
    src/menus/view_registry_finalizers.cpp
    src/menus/view_manager_pump.cpp
    src/menus/view_manager_drag.cpp
    src/menus/view_manager_input.cpp
    src/menus/view_manager_overlay.cpp
    src/menus/view_manager_profile.cpp
    src/menus/application_view_activate.cpp
    src/menus/application_view_surface.cpp
    src/menus/application_view_input.cpp
    src/menus/application_view_routes.cpp
    src/menus/application_view_session.cpp
    src/menus/application_profile.cpp
    src/menus/profile_session.cpp
    src/menus/profile_session_dispatch.cpp
    src/menus/profile_session_tooltip.cpp
    src/menus/profile_session_focus.cpp
    src/menus/profile_layout_lifetime.cpp
    src/menus/profile_layout_load.cpp
    src/menus/profile_layout_events.cpp
    src/menus/profile_layout_position.cpp
    src/menus/profile_layout_factory.cpp
    src/menus/layout_control_base.cpp
    src/menus/layout_control_button.cpp
    src/menus/layout_control_create.cpp
    src/menus/layout_sprite_create.cpp
    src/menus/layout_bitmap_sprite_tiling.cpp
    src/menus/layout_rectangle_sprite.cpp
    src/menus/layout_text_services.cpp
    src/menus/layout_text_sprite.cpp
    src/menus/layout_text_strings.cpp
    src/menus/layout_text_lifetime.cpp
    src/menus/layout_text_draw.cpp
    src/menus/layout_text_methods.cpp
    src/menus/layout_multiline_base.cpp
    src/menus/layout_multiline_create.cpp
    src/menus/layout_multiline_rows.cpp
    src/menus/layout_multiline_draw.cpp
    src/menus/layout_multiline_lifetime.cpp
    src/menus/layout_multiline_wrap.cpp
    src/menus/layout_multiline_control.cpp
    src/menus/layout_multiline_scroll.cpp
    src/menus/layout_multiline_notify.cpp
    src/menus/layout_multiline_geometry.cpp
    src/menus/layout_multiline_group.cpp
    src/menus/layout_editor_control.cpp
    src/menus/layout_editor_text.cpp
    src/menus/layout_editor_text_draw.cpp
    src/menus/layout_group_create.cpp
    src/menus/layout_radio_group.cpp
    src/menus/layout_radio_events.cpp
    src/menus/layout_group_bounds.cpp
    src/menus/layout_radio_tables.cpp
    src/menus/layout_multiline_focus.cpp
    src/menus/layout_multiline_state.cpp
    src/menus/layout_multiline_insert.cpp
    src/menus/profile_child_register.cpp
    src/menus/profile_child_remove.cpp
    src/menus/profile_input.cpp
    src/menus/profile_bitmap_access.cpp
    src/menus/profile_bitmap_load.cpp
    src/menus/profile_cache.cpp
    src/menus/profile_nine_image.cpp
    src/menus/view_registry_timing.cpp
    src/menus/view_registry_draw.cpp
    src/menus/view_event_hit.cpp
    src/menus/view_event_advance.cpp
    src/menus/view_event_dispatch.cpp
    src/menus/view_event_allocations.cpp
    src/menus/view_event_register.cpp
    src/menus/view_registry_transform.cpp
    src/menus/view_registry_sort.cpp
    src/menus/view_registry_sort_allocator.cpp
    src/menus/view_registry_sort_lookup.cpp
    src/menus/view_registry_sort_insert.cpp
    src/network/crc32.cpp
    src/network/socket_packets.cpp
    src/network/socket_state.cpp
    src/network/socket_service.cpp
    src/network/socket_lifecycle_progress.cpp
    src/network/socket_lifecycle_begin.cpp
    src/network/socket_lifecycle_close.cpp
    src/network/socket_lifecycle_primitives.cpp
    src/network/socket_message.cpp
    src/network/socket_message_data.cpp
    src/network/task_rate.cpp
    src/network/socket_open.cpp
    src/network/internet_client.cpp
    src/network/internet_client_state.cpp
    src/network/transport_client.cpp
    src/network/session_activation.cpp
    src/network/session_activation_initialize.cpp
    src/network/session_activation_phase.cpp
    src/network/previous_record.cpp
    src/network/server_adapter_queries.cpp
    src/network/server_transport_attach.cpp
    src/network/session_discovery_events.cpp
    src/network/socket_context.cpp
    src/network/socket_report_queue.cpp
    src/network/icmp_report.cpp
    src/network/icmp_text.cpp
    src/network/socket_port.cpp
    src/network/packet_text.cpp
    src/network/socket_startup.cpp
    src/network/server_socket_startup.cpp
    src/network/server_loopback.cpp
    src/network/server_tapi_devices.cpp
    src/network/socket_startup_primitives.cpp
    src/network/communication.cpp
    src/network/communication_primitives.cpp
    src/network/communication_query.cpp
    src/network/context_protocol_close.cpp
    src/network/context_protocol_connect.cpp
    src/network/context_protocol_primitives.cpp
    src/network/context_protocol_rates.cpp
    src/network/context_protocol_report.cpp
    src/network/context_protocol_send.cpp
    src/network/context_packet_primitives.cpp
    src/network/context_packet_limits.cpp
    src/network/context_packet_process.cpp
    src/network/context_packet_build.cpp
    src/network/context_packet_decode.cpp
    src/network/context_packet_task.cpp
    src/network/context_transfer_primitives.cpp
    src/network/context_transfer_timeout.cpp
    src/network/context_transfer_ack.cpp
    src/network/context_transfer_receive.cpp
    src/network/adapter_ipx.cpp
    src/network/adapter_formatters.cpp
    src/network/adapter_ipv4.cpp
    src/network/adapter_hostname.cpp
    src/network/adapter_ipv4_data.cpp
    src/network/crt_thread_data.cpp
    src/network/crt_thread_init.cpp
    src/network/crt_thread_start.cpp
    src/network/crt_thread_tls.cpp
    src/network/crt_thread_entry.cpp
    src/network/crt_thread_error.cpp
    src/network/crt_exception_filter.cpp
    src/network/crt_exception_action.cpp
    src/network/session_context_primitives.cpp
    src/network/session_context_acquire.cpp
    src/network/session_context_close.cpp
    src/network/session_context_transfers.cpp
    src/network/context_protected_initialize.cpp
    src/network/socket_pool_acquire.cpp
    src/network/socket_pool_predicates.cpp
    src/network/socket_pool_release.cpp
    src/network/socket_factory.cpp
    src/network/socket_factory_availability.cpp
    src/network/socket_factory_dispatch.cpp
    src/network/socket_dispatch_getters.cpp
    src/network/socket_dispatch_headers.cpp
    src/network/socket_tick_first.cpp
    src/network/socket_tick_second.cpp
    src/network/socket_tick_sender.cpp
    src/network/socket_tick_tokens.cpp
    src/network/socket_tick_data.cpp
    src/network/socket_handshake_receive.cpp
    src/network/socket_handshake_poll.cpp
    src/network/socket_handshake_address.cpp
    src/network/socket_handshake_advance.cpp
    src/network/socket_handshake_queue.cpp
    src/network/socket_handshake_data.cpp
    src/network/socket_address_lookup.cpp
    src/network/socket_address_format.cpp
    src/network/socket_address_decode.cpp
    src/network/socket_address_data.cpp
    src/network/context_protected_key.cpp
    src/network/context_protected_relocate.cpp
    src/network/context_protected_store_float.cpp
    src/network/context_protected_lock.cpp
    src/network/session_context_primary.cpp
    src/network/context_protected_pool_initialize.cpp
    src/network/context_protected_pool_allocate.cpp
    src/network/context_protected_pool_free.cpp
    src/network/context_protected_pool_startup.cpp
    src/network/context_protected_producer.cpp
    src/network/context_protected_destroy.cpp
    src/network/context_protected_exit.cpp
    src/network/context_protected_startup.cpp
    src/network/context_protected_xor.cpp
    src/network/context_protected_lock_lifetime.cpp
    src/network/session_protected_double_pool.cpp
    src/network/session_protected_double_cycles.cpp
    src/network/session_protected_double_select.cpp
    src/network/session_start_wrappers.cpp
    src/network/session_queue_primitives.cpp
    src/network/session_queue_send.cpp
    src/network/session_queue_receive.cpp
    src/network/session_queue_report.cpp
    src/network/address_parsers.cpp
    src/network/address_enumeration.cpp
    src/runtime/rts_bindings.cpp
    src/runtime/cpu_counter.cpp
    src/runtime/winsock_bindings.cpp
    src/physics/mechanical_drag.cpp
    src/physics/coefficient_table.cpp
    src/physics/coefficient_aliases.cpp
    src/physics/float_profile.cpp
    src/physics/float_profile_table.cpp
    src/physics/pit_lane_profiles.cpp
    src/physics/pit_lane_query.cpp
    src/physics/pit_lane_population.cpp
    src/physics/pit_lane_table.cpp
    src/physics/pit_lane_refresh.cpp
    src/physics/track_frame_data.cpp
    src/physics/track_surface_population_data.cpp
    src/physics/track_allocation.cpp
    src/physics/track_release.cpp
    src/physics/track_chassis_registry.cpp
    src/physics/track_startup.cpp
    src/physics/track_coordinate_data.cpp
    src/physics/track_surface_free.cpp
    src/physics/track_segment_free.cpp
    src/physics/track_fpu.cpp
    src/physics/track_initialization_data.cpp
    src/physics/track_material.cpp
    src/physics/track_material_record.cpp
    src/physics/track_material_auxiliary.cpp
    src/physics/track_material_data.cpp
    src/physics/track_material_profile_initialize.cpp
    src/physics/track_material_profile_startup.cpp
    src/physics/track_material_profile_register.cpp
    src/physics/track_material_profile_destroy.cpp
    src/physics/rts_profile_initialize.cpp
    src/physics/rts_profile_uninitialize.cpp
    src/physics/rts_profile_destroy.cpp
    src/physics/rts_profile_register.cpp
    src/physics/rts_profile_unregister.cpp
    src/physics/rts_profile_name.cpp
    src/physics/rts_profile_defer.cpp
    src/physics/rts_profile_deferred_head.cpp
    src/physics/race_configuration.cpp
    src/physics/track_directory.cpp
    src/physics/track_directory_data.cpp
    src/physics/track_model_release.cpp
    src/physics/track_model_initialize.cpp
    src/physics/crew_texture_load.cpp
    src/core/track_model_receiver_startup.cpp
    src/physics/track_bump_map.cpp
    src/physics/track_model_group_profile.cpp
    src/physics/track_model_group_profile_startup.cpp
    src/physics/track_model_name_profile.cpp
    src/physics/track_model_name_profile_table.cpp
    src/physics/track_model_binding.cpp
    src/physics/track_model_resource_queries.cpp
    src/physics/track_model_profile_metadata.cpp
    src/physics/rts_archive_hash_insert.cpp
    src/physics/rts_archive_hash_find.cpp
    src/physics/rts_archive_transfer_data.cpp
    src/physics/rts_persistent_transfer.cpp
    src/physics/rts_persistent_class_lookup.cpp
    src/physics/rts_persistent_class_insert.cpp
    src/physics/rts_archive_hash_publish.cpp
    src/physics/track_model_resource_load.cpp
    src/physics/track_model_persistent_load.cpp
    src/physics/track_model_persistent_read.cpp
    src/physics/persistent_archive_tree.cpp
    src/physics/track_model_resource_create.cpp
    src/physics/rts_profile_compare.cpp
    src/physics/rts_profile_lock.cpp
    src/physics/rts_profile_unlock.cpp
    src/physics/rts_profile_locale_data.cpp
    src/physics/rts_profile_lowercase.cpp
    src/physics/rts_profile_malloc.cpp
    src/physics/rts_profile_allocate_retry.cpp
    src/physics/rts_profile_initialize_locks.cpp
    src/physics/rts_profile_destroy_locks.cpp
    src/physics/rts_profile_allocate_heap.cpp
    src/physics/rts_profile_free.cpp
    src/physics/rts_profile_tables.cpp
    src/physics/track_material_arrays_initialize.cpp
    src/physics/track_material_profile_metadata.cpp
    src/physics/track_field_data.cpp
    src/physics/track_edge_data.cpp
    src/physics/track_link_predicates.cpp
    src/physics/track_x87.cpp
    src/physics/track_link_data.cpp
    src/physics/model_select.cpp
    src/physics/profile_dependency_data.cpp
    src/physics/damage_update.cpp
    src/physics/damage_classification.cpp
    src/physics/model_damage_input.cpp
    src/physics/model_iteration.cpp
    src/physics/model_wear_state.cpp
    src/physics/model_damage_totals.cpp
    src/physics/session_collision_helpers.cpp
    src/physics/session_collision_variants.cpp
    src/physics/session_collision_pool_startup.cpp
    src/physics/session_collision_primitive_delete.cpp
    src/physics/session_collision_link_lifetime.cpp
    src/physics/server_session_collision_planes.cpp
    src/physics/session_collision_query.cpp
    src/physics/server_session_collision_primitives.cpp
    src/physics/server_session_collision_solvers.cpp
    src/physics/session_collision_normal_solver.cpp
    src/physics/suspension_condition.cpp
    src/physics/tire_condition.cpp
)
target_sources(nr2003_recovered PRIVATE
    src/menus/lap_time_class_state.cpp
    src/menus/lap_time_class_events.cpp
    src/menus/lap_time_class_reports.cpp
    src/menus/lap_time_class_html.cpp
    src/menus/lap_time_class_formats.cpp
    src/menus/lap_time_class_time.cpp
    src/menus/lap_time_class_grid.cpp
    src/menus/lap_time_class_calendar.cpp
    src/menus/lap_time_class_conversion.cpp
    src/menus/lap_time_class_locale.cpp
    src/menus/lap_time_class_environment.cpp
    src/core/background_configuration_file_frames.cpp
    src/core/game_server_local_configuration_frames.cpp
    src/network/recording_configuration_restore_frames.cpp
    src/network/recording_grid_archive_frames.cpp
    src/physics/rts_piff_read_chunk.cpp)
set_source_files_properties(
    src/menus/lap_time_class_state.cpp
    src/menus/lap_time_class_events.cpp
    src/menus/lap_time_class_reports.cpp
    src/menus/lap_time_class_html.cpp
    src/menus/lap_time_class_formats.cpp
    src/menus/lap_time_class_time.cpp
    src/menus/lap_time_class_grid.cpp
    src/menus/lap_time_class_calendar.cpp
    src/menus/lap_time_class_conversion.cpp
    src/menus/lap_time_class_locale.cpp
    src/menus/lap_time_class_environment.cpp
    src/core/background_configuration_file_frames.cpp
    src/core/game_server_local_configuration_frames.cpp
    src/network/recording_configuration_restore_frames.cpp
    src/network/recording_grid_archive_frames.cpp
    src/physics/rts_piff_read_chunk.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-")

target_include_directories(nr2003_recovered PUBLIC src)
target_compile_features(nr2003_recovered PUBLIC cxx_std_17)
target_compile_definitions(nr2003_recovered PUBLIC WIN32=1 WIN32_LEAN_AND_MEAN)

# Keep Main's startup imports out of the Server audio objects.
add_library(nr2003_server_audio_objects OBJECT
    src/menus/audio_buffer_process.cpp
    src/menus/audio_channel_buffer_allocate.cpp
    src/menus/audio_channel_buffer_reconcile.cpp
    src/menus/audio_channel_buffer_trim.cpp
    src/menus/audio_channel_targets.cpp
    src/menus/audio_backend_three_properties.cpp
    src/menus/audio_channel_process.cpp
    src/menus/audio_tick_mode.cpp
    src/menus/audio_tick_lists.cpp
    src/menus/audio_voice_update.cpp
    src/menus/audio_root_dispatch.cpp
    src/menus/audio_root_spatial.cpp
    src/menus/audio_root_voice.cpp
    src/menus/sound_bank_resource_base.cpp
    src/menus/sound_bank_resource_constructors.cpp
    src/menus/sound_bank_resource_lifetime.cpp
    src/menus/sound_bank_resource_scale.cpp
    src/menus/sound_bank_resource_tables.cpp
    src/menus/sound_bank_resource_clone.cpp
    src/menus/sound_bank_finish.cpp
    src/menus/sound_bank_playback_dispatch.cpp
    src/menus/wave_buffer_primitives.cpp
    src/menus/wave_mmio.cpp
    src/menus/wave_input.cpp
    src/menus/wave_factory.cpp)
target_include_directories(nr2003_server_audio_objects PRIVATE src)
target_compile_features(nr2003_server_audio_objects PRIVATE cxx_std_17)
target_compile_definitions(nr2003_server_audio_objects PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN NR2003_SERVER_AUDIO=1)
target_sources(nr2003_recovered PRIVATE $<TARGET_OBJECTS:nr2003_server_audio_objects>)

add_library(nr2003_server_foreground_objects OBJECT
    src/core/crt_class_registration.cpp
    src/core/crt_progressive_descriptor_startup.cpp
    src/core/crt_sort.cpp
    src/core/crt_wide_copy.cpp
    src/core/crt_x87_status.cpp
    src/core/crt_x87_error_data.cpp
    src/core/crt_x87_mantissa.cpp
    src/core/crt_x87_errno.cpp
    src/core/crt_x87_error_dispatch.cpp
    src/core/crt_x87_error_frame.cpp
    src/core/crt_x87_exception_record.cpp
    src/core/crt_x87_masked.cpp
    src/core/crt_x87_acos.cpp
    src/core/crt_x87_support.cpp
    src/core/crt_curve_math_primitives.cpp
    src/core/crt_pow_special.cpp
    src/core/crt_pow_edges.cpp
    src/core/crt_pow_data.cpp
    src/core/crt_pow_kernel.cpp
    src/core/recorded_bank_configuration.cpp
    src/network/driving_view_configuration.cpp
    src/core/game_server_session_initialize.cpp
    src/core/game_server_session_shutdown.cpp
    src/core/game_server_command_list.cpp
    src/core/game_server_command_startup.cpp
    src/core/background_task_dispatch.cpp
    src/core/game_current_view_rate.cpp
    src/core/game_foreground.cpp
    src/menus/window_input_object.cpp
    src/core/game_background_input_startup.cpp
    src/core/game_telemetry_view_updates.cpp
    src/core/game_server_chat_server.cpp
    src/core/game_telemetry_view_rows.cpp
    src/core/game_server_session_configure_values.cpp
    src/core/game_server_track_configuration.cpp
    src/core/game_server_receive_short.cpp
    src/core/game_server_receive_packets.cpp
    src/core/game_server_receive_extended.cpp
    src/core/server_car_packet_builder.cpp
    src/core/server_car_packet_queries.cpp
    src/core/short_model_quaternion.cpp
    src/core/game_server_track_reset_receive.cpp
    src/core/game_session_lifecycle.cpp
    src/core/session_race_cleanup.cpp
    src/menus/session_profile.cpp
    src/menus/session_renderer_queries.cpp
    src/core/session_model_lifecycle.cpp
    src/core/session_model_services.cpp
    src/core/player_directory.cpp
    src/core/game_state_registration.cpp
    src/core/game_state_read_providers.cpp
    src/core/game_state_replay_edits.cpp
    src/core/session_model_geometry.cpp
    src/core/session_model_selected.cpp
    src/core/session_model_generic.cpp
    src/physics/session_collision_helpers.cpp
    src/physics/session_collision_variants.cpp
    src/physics/session_collision_link_lifetime.cpp
    src/physics/server_session_collision_planes.cpp
    src/physics/server_session_collision_primitives.cpp
    src/physics/server_session_collision_contacts.cpp
    src/physics/server_session_collision_solvers.cpp
    src/physics/session_collision_normal_solver.cpp
    src/physics/server_session_collision_tree.cpp
    src/physics/server_collision_geometry_query.cpp
    src/physics/session_collision_query.cpp
    src/physics/server_session_collision_link_methods.cpp
    src/physics/model_drafting.cpp
    src/physics/model_drafting_interpolate.cpp
    src/physics/model_drafting_table.cpp
    src/core/server_physical_model_bank_startup.cpp
    src/core/server_recorded_bank_startup.cpp
    src/core/server_profile_car.cpp
    src/graphics/server_collision_render_damage.cpp
    src/core/server_voice_effect_startup.cpp
    src/core/session_object_holder_startup.cpp
    src/menus/diagnostic_configuration.cpp
    src/core/category_state.cpp
    src/core/category_points.cpp
    src/core/server_player_profile_controls.cpp
    src/menus/player_target_release.cpp
    src/menus/layout_text_services.cpp
    src/core/game_client_transfer.cpp
    src/core/game_server_transfer_accept.cpp
    src/core/platform_input_sample.cpp
    src/core/platform_input_effects.cpp
    src/core/series_loader.cpp
    src/core/model_row_force.cpp
    src/core/model_row_wear.cpp
    src/core/model_row_refresh.cpp
    src/network/serial_startup.cpp
    src/network/record_controller_phase.cpp
    src/graphics/main_model_draw_queries.cpp
    src/graphics/main_model_draw_voice.cpp
    src/graphics/main_model_draw_record.cpp
    src/graphics/main_model_render_preparation.cpp
    src/graphics/main_model_render_adjustment.cpp
    src/graphics/main_model_render_particles.cpp
    src/graphics/main_model_render_particle_pool.cpp
    src/graphics/main_model_render_particle_spawn.cpp
    src/graphics/main_model_render_selection.cpp
    src/graphics/main_model_render_quad_codec.cpp
    src/graphics/main_model_render_quad_queue.cpp
    src/graphics/main_renderer_window.cpp
    src/network/context_protected_key.cpp
    src/network/context_protected_relocate.cpp
    src/network/context_protected_store_float.cpp
    src/network/session_protected_double_pool.cpp
    src/network/recording_grid_archive_frames.cpp
    src/runtime/cpu_counter.cpp
    src/core/track_graphics_profile.cpp
    src/core/track_graphics_distance.cpp
    src/physics/pit_lane_refresh.cpp
    src/physics/track_startup.cpp
    src/physics/track_bump_map.cpp
    src/physics/track_section_profiles.cpp
    src/physics/track_section_callbacks.cpp
    src/physics/track_section_lifetime.cpp
    src/physics/track_section_load.cpp
    src/physics/track_directory.cpp
    src/physics/track_paths.cpp
    src/physics/track_path_file.cpp
    src/physics/track_path_scratch.cpp
    src/physics/track_release.cpp
    src/physics/track_chassis_registry.cpp
    src/physics/track_allocation.cpp
    src/physics/track_segment_free.cpp
    src/physics/track_surface_free.cpp
    src/physics/track_model_persistent_load.cpp
    src/physics/track_model_persistent_read.cpp
    src/physics/track_model_descriptor_startup.cpp
    src/physics/server_track_model_grouping_node.cpp
    src/physics/server_track_model_group.cpp
    src/physics/server_track_model_lod_switch.cpp
    src/physics/server_track_model_state_switch.cpp
    src/physics/server_track_model_transform.cpp
    src/physics/server_track_model_animated_transform.cpp
    src/physics/server_track_model_billboard.cpp
    src/graphics/server_renderer_vertex_channels.cpp
    src/physics/server_track_model_lighting_coordinates.cpp
    src/graphics/server_renderer_vertex_list.cpp
    src/graphics/server_renderer_vertex_lists.cpp
    src/graphics/server_renderer_vertex_list_copy.cpp
    src/graphics/server_renderer_vertex_list_archive.cpp
    src/graphics/server_renderer_vertex_list_records.cpp
    src/physics/server_track_model_morph_vertices.cpp
    src/physics/server_track_model_state_morph_spanning.cpp
    src/physics/track_model_app_node_descriptor.cpp
    src/physics/track_model_light_descriptor.cpp
    src/physics/track_model_portal_descriptor.cpp
    src/graphics/renderer_appearance_archive.cpp
    src/graphics/renderer_appearance_server.cpp
    src/graphics/renderer_shape_server.cpp
    src/graphics/renderer_triangles_server.cpp
    src/graphics/renderer_bicubic_geometry.cpp
    src/physics/track_model_track_segment_descriptors.cpp
    src/physics/track_model_initialize.cpp
    src/physics/crew_texture_load.cpp
    src/core/track_model_receiver_startup.cpp
    src/physics/track_model_resource_queries.cpp
    src/physics/track_model_group_profile.cpp
    src/physics/track_model_profile_metadata.cpp
    src/physics/track_model_resource_create.cpp
    src/physics/track_model_resource_load.cpp
    src/physics/profile_dependency_data.cpp
    src/physics/persistent_archive_tree.cpp
    src/graphics/renderer_texture_caller_path.cpp
    src/graphics/renderer_texture_caller_file.cpp
    src/graphics/renderer_texture_image_lifetime.cpp
    src/graphics/renderer_texture_lifetime.cpp
    src/graphics/renderer_texture_table.cpp
    src/graphics/renderer_texture_copy.cpp
    src/graphics/renderer_texture_load.cpp
    src/graphics/renderer_texture_cache_image.cpp
    src/graphics/renderer_texture_image_renderer.cpp
    src/graphics/renderer_texture_cache_lookup.cpp
    src/graphics/renderer_texture_cache_key.cpp
    src/graphics/renderer_texture_cache_insert.cpp
    src/graphics/renderer_texture_cache_startup.cpp
    src/graphics/renderer_texture_cache_initialize.cpp
    src/graphics/renderer_texture_cache_clear.cpp
    src/graphics/renderer_texture_cache_nodes.cpp
    src/graphics/renderer_texture_image_cache_erase.cpp
    src/graphics/renderer_texture_image_filename.cpp
    src/graphics/renderer_texture_image_load.cpp
    src/graphics/renderer_texture_image_skip.cpp
    src/graphics/main_surface_validation.cpp
    src/graphics/renderer_texture_caller_bind.cpp
    src/graphics/renderer_texture_caller_references.cpp
    src/core/car_cleanup.cpp
    src/core/car_resources.cpp
    src/core/session_renderer_resources.cpp
    src/core/session_window_lifecycle.cpp)
target_include_directories(nr2003_server_foreground_objects PRIVATE src)
target_compile_features(nr2003_server_foreground_objects PRIVATE cxx_std_17)
target_compile_definitions(nr2003_server_foreground_objects PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN NR2003_SERVER_FOREGROUND=1)
target_sources(nr2003_recovered PRIVATE $<TARGET_OBJECTS:nr2003_server_foreground_objects>)
set_source_files_properties(
    src/graphics/renderer_appearance_server.cpp
    src/physics/track_model_light_descriptor.cpp
    PROPERTIES
    COMPILE_OPTIONS "/arch:IA32;/fp:strict")
set_source_files_properties(
    src/core/server_car_packet_builder.cpp
    src/graphics/main_model_render_adjustment.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-")
add_dependencies(nr2003_recovered wsock32_legacy_imports dinput_legacy_imports msvcrt_legacy_imports)
target_link_libraries(nr2003_recovered PUBLIC
    nr2003_transport_rts_compat
    "${CMAKE_CURRENT_BINARY_DIR}/wsock32_legacy.lib" "${CMAKE_CURRENT_BINARY_DIR}/dinput_legacy.lib"
    "${CMAKE_CURRENT_BINARY_DIR}/msvcrt_legacy.lib"
    "$<IF:$<CONFIG:Debug>,vcruntimed,vcruntime>"
    ws2_32 winmm user32 gdi32 advapi32 ole32 dsound version)
target_link_options(nr2003_recovered INTERFACE "/INCLUDE:_crt_seh_safe_handlers" "/INCLUDE:_ogl_seh_safe_handlers" "/INCREMENTAL:NO" "/OPT:NOICF")
target_link_options(nr2003_recovered INTERFACE "/alternatename:__imp__DirectInputCreateA@16=__imp__DirectInputCreateA")

# Reuse the Main import boundary without pulling in its local RTS provider.
add_library(nr2003_main_timestamp_boundary OBJECT EXCLUDE_FROM_ALL src/runtime/cpu_counter.cpp)
target_include_directories(nr2003_main_timestamp_boundary PRIVATE src)
target_compile_features(nr2003_main_timestamp_boundary PRIVATE cxx_std_17)
target_compile_definitions(nr2003_main_timestamp_boundary PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN)

add_library(nr2003_main_loading_head_boundary OBJECT EXCLUDE_FROM_ALL src/runtime/main_loading_head.cpp)
target_include_directories(nr2003_main_loading_head_boundary PRIVATE src)
target_compile_features(nr2003_main_loading_head_boundary PRIVATE cxx_std_17)
target_compile_definitions(nr2003_main_loading_head_boundary PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN)
target_sources(nr2003_recovered PRIVATE "$<TARGET_OBJECTS:nr2003_main_loading_head_boundary>"
    src/network/recording_handler_startup.cpp)
# Keep the qualified native registry free of added Debug runtime hooks.
set_source_files_properties(src/network/recording_handler_startup.cpp PROPERTIES
    VS_SETTINGS "BasicRuntimeChecks=Default")
set_source_files_properties(
    src/core/crt_progressive_descriptor_startup.cpp
    src/graphics/renderer_appearance_server.cpp
    src/graphics/renderer_shape_server.cpp
    src/graphics/renderer_triangles_server.cpp
    src/graphics/renderer_bicubic_geometry.cpp
    src/physics/server_track_model_group.cpp
    src/physics/server_track_model_grouping_node.cpp
    src/physics/server_track_model_lod_switch.cpp
    src/physics/server_track_model_state_switch.cpp
    src/physics/server_track_model_transform.cpp
    src/physics/server_track_model_animated_transform.cpp
    src/physics/server_track_model_billboard.cpp
    src/graphics/server_renderer_vertex_channels.cpp
    src/physics/server_track_model_lighting_coordinates.cpp
    src/graphics/server_renderer_vertex_list.cpp
    src/graphics/server_renderer_vertex_lists.cpp
    src/graphics/server_renderer_vertex_list_copy.cpp
    src/graphics/server_renderer_vertex_list_archive.cpp
    src/graphics/server_renderer_vertex_list_records.cpp
    src/physics/server_track_model_morph_vertices.cpp
    src/physics/server_track_model_state_morph_spanning.cpp
    src/physics/track_model_app_node_descriptor.cpp
    src/physics/track_model_light_descriptor.cpp
    src/physics/track_model_portal_descriptor.cpp
    PROPERTIES VS_SETTINGS "BasicRuntimeChecks=Default")
set_source_files_properties(src/physics/rts_native_onexit.cpp src/graphics/rendserv_crt_exit.cpp
    PROPERTIES VS_SETTINGS "BasicRuntimeChecks=Default;Optimization=MaxSpeed;InlineFunctionExpansion=AnySuitable")

# Keep guards free of compiler frames.
set_source_files_properties(
    src/core/crt_seh_guard.cpp
    src/graphics/ogl_exception_unwind.cpp
    PROPERTIES
    VS_SETTINGS "BasicRuntimeChecks=Default;Optimization=MaxSpeed;OmitFramePointers=true")

add_library(nr2003_ogl_loading_head_boundary OBJECT EXCLUDE_FROM_ALL src/graphics/ogl_loading_head.cpp)
target_include_directories(nr2003_ogl_loading_head_boundary PRIVATE src)
target_compile_features(nr2003_ogl_loading_head_boundary PRIVATE cxx_std_17)
target_compile_definitions(nr2003_ogl_loading_head_boundary PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN)

add_library(nr2003_ogl_archive_close_boundary OBJECT EXCLUDE_FROM_ALL src/graphics/ogl_archive_close.cpp)
target_include_directories(nr2003_ogl_archive_close_boundary PRIVATE src)
target_compile_features(nr2003_ogl_archive_close_boundary PRIVATE cxx_std_17)
target_compile_definitions(nr2003_ogl_archive_close_boundary PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN)

add_library(nr2003_ogl_archive_free_table_boundary OBJECT EXCLUDE_FROM_ALL src/graphics/ogl_archive_free_table.cpp)
target_include_directories(nr2003_ogl_archive_free_table_boundary PRIVATE src)
target_compile_features(nr2003_ogl_archive_free_table_boundary PRIVATE cxx_std_17)
target_compile_definitions(nr2003_ogl_archive_free_table_boundary PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN)
target_sources(nr2003_recovered PRIVATE
    "$<TARGET_OBJECTS:nr2003_ogl_archive_close_boundary>"
    "$<TARGET_OBJECTS:nr2003_ogl_archive_free_table_boundary>")

add_executable(pixels_check EXCLUDE_FROM_ALL tools/graphics/pixels_check.cpp)
add_dependencies(pixels_check rts rts_named_imports)
target_link_libraries(pixels_check PRIVATE nr2003_recovered "${NR2003_RTS_IMPORTS}")

add_executable(recovery_check EXCLUDE_FROM_ALL
    tools/recovery_check.cpp
    src/core/series_flag_check.cpp
    src/core/command_line_check.cpp
    src/core/category_points_check.cpp
    src/core/task_sync_check.cpp
    src/core/task_clock_check.cpp
    src/core/task_thread_check.cpp
    src/core/task_feedback_check.cpp
    src/core/bounded_copy_check.cpp
    src/core/crt_string_check.cpp
    src/core/filter_pointer_check.cpp
    src/core/season_profile_fields_check.cpp
    src/core/crt_curve_math_check.cpp
    src/core/crt_pow_check.cpp
    src/core/crt_scan_check.cpp
    src/graphics/startup_graphics_options_check.cpp
    src/graphics/ogl_renderer_module_check.cpp
    src/graphics/ogl_crt_strings_check.cpp
    src/graphics/ogl_legacy_page_run_check.cpp
    src/graphics/ogl_memory_move_check.cpp
    src/graphics/ogl_memory_copy_check.cpp
    src/physics/rts_profile_locale_wrappers_check.cpp
    src/core/locale_data_check.cpp
    src/core/locale_native_check.cpp
    src/core/crt_locks_check.cpp
    src/core/crt_termination_check.cpp
    src/core/crt_exit_handles_check.cpp
    src/core/crt_stream_data_check.cpp
    src/core/crt_descriptor_data_check.cpp
    src/core/crt_descriptor_native_check.cpp
    src/core/crt_stream_open_native_check.cpp
    src/core/platform_input_devices_check.cpp
    src/core/platform_input_buttons_check.cpp
    src/core/platform_input_sample_check.cpp
    src/core/platform_input_calibration_check.cpp
    src/graphics/ogl_codepage_check.cpp
    src/graphics/ogl_arguments_check.cpp
    src/graphics/ogl_fp_control_mapping_check.cpp
    src/graphics/ogl_float_providers_check.cpp
    src/core/task_state_registration_check.cpp
    src/core/game_background_signals_check.cpp
    src/core/game_server_contexts_check.cpp
    src/core/crt_c_initializer_check.cpp
    src/core/crt_environment_check.cpp
    src/graphics/ogl_text_length_check.cpp
    src/graphics/startup_video_pace_check.cpp
    src/core/crt_multibyte_check.cpp
    src/core/crt_arguments_check.cpp
    src/core/crt_math_control_check.cpp
    src/core/crt_float_entries_check.cpp
    src/core/crt_float_backends_check.cpp
    src/core/crt_float_producer_check.cpp
    src/core/crt_formatted_output_check.cpp
    src/graphics/ogl_memory_fill_check.cpp
    src/graphics/ogl_exception_guard_check.cpp
    src/graphics/ogl_native_text_check.cpp
    src/graphics/ogl_lock_state_check.cpp
    src/graphics/ogl_heap_selector_check.cpp
    src/core/crt_heap_check.cpp
    src/core/crt_move_check.cpp
    src/core/crt_small_heap_check.cpp
    src/core/crt_old_small_heap_check.cpp
    src/core/crt_old_small_heap_regions_check.cpp
    src/core/crt_unsigned_multiply_check.cpp
    src/core/crt_unsigned_divide_check.cpp
    src/core/crt_unsigned_remainder_check.cpp
    src/core/crt_signed_divide_check.cpp
    src/core/crt_heap_threshold_check.cpp
    src/core/crt_heap_resize_check.cpp
    src/core/crt_seh_check.cpp
    src/core/crt_error_text_check.cpp
    src/core/crt_stack_probe_check.cpp
    src/core/crt_x87_classifier_check.cpp
    src/core/crt_x87_error_primitives_check.cpp
    src/menus/menu_flag_check.cpp
    src/menus/resource_tree_check.cpp
    src/menus/bff_tree_check.cpp
    src/menus/bff_input_check.cpp
    src/menus/bff_lookup_check.cpp
    src/menus/bff_metrics_check.cpp
    src/menus/bff_vertical_check.cpp
    src/menus/wave_input_check.cpp
    src/menus/startup_audio_vector_check.cpp
    src/menus/sound_curve_callbacks_check.cpp
    src/menus/wave_voice_check.cpp
    src/menus/wave_voice_pool_check.cpp
    src/menus/wave_voice_primitives_check.cpp
    src/menus/wave_voice_mono_check.cpp
    src/menus/wave_voice_mono_22050_check.cpp
    src/menus/wave_voice_mono_22050_playback_check.cpp
    src/menus/wave_voice_mono_5500_playback_check.cpp
    src/menus/wave_voice_mono_22050_16_check.cpp
    src/menus/wave_voice_mono_22050_16_playback_check.cpp
    src/menus/wave_compressed_primitives_check.cpp
    src/menus/wave_compressed_voice_metrics_check.cpp
    src/menus/wave_compressed_state_storage_check.cpp
    src/menus/audio_root_pool_check.cpp
    src/menus/audio_root_voice_check.cpp
    src/menus/audio_root_registry_check.cpp
    src/menus/audio_backend_two_pool_check.cpp
    src/menus/audio_volume_check.cpp
    src/menus/audio_buffer_check.cpp
    src/menus/audio_buffer_leaf_check.cpp
    src/menus/view_primitives_check.cpp
    src/menus/view_selection_check.cpp
    src/menus/view_registry_check.cpp
    src/menus/view_registry_registration_check.cpp
    src/menus/view_registry_geometry_check.cpp
    src/graphics/bmp_pixels_check.cpp
    src/graphics/renderer_vertices_check.cpp
    src/graphics/renderer_triangles_check.cpp
    src/graphics/renderer_shape_check.cpp
    src/graphics/renderer_appearance_check.cpp
    src/graphics/renderer_texture_check.cpp
    src/graphics/renderer_texture_cache_check.cpp
    src/graphics/renderer_texture_references_check.cpp
    src/network/crc32_check.cpp
    src/network/socket_service_check.cpp
    src/network/socket_lifecycle_check.cpp
    src/network/icmp_text_check.cpp
    src/network/socket_startup_check.cpp
    src/network/communication_check.cpp
    src/network/context_protocol_check.cpp
    src/network/context_packet_check.cpp
    src/network/context_transfer_check.cpp
    src/network/adapter_formatters_check.cpp
    src/network/adapter_ipv4_data_check.cpp
    src/network/crt_thread_check.cpp
    src/network/crt_exception_action_check.cpp
    src/network/session_context_check.cpp
    src/network/context_protected_data_check.cpp
    src/network/context_protected_pool_check.cpp
    src/network/context_protected_xor_check.cpp
    src/network/context_protected_values_check.cpp
    src/network/socket_pool_check.cpp
    src/network/socket_factory_availability_check.cpp
    src/network/socket_dispatch_check.cpp
    src/network/socket_tick_tokens_check.cpp
    src/network/socket_handshake_check.cpp
    src/network/socket_address_check.cpp
    src/network/tapi_state_check.cpp
    src/network/comm_frame_check.cpp
    src/network/tapi_pool_check.cpp
    src/network/tapi_dcb_check.cpp
    src/network/tapi_cached_failure_check.cpp
    src/network/tapi_device_parameters_check.cpp
    src/network/tapi_static_startup_check.cpp
    src/network/discovery_metadata_check.cpp
    src/network/discovery_startup_check.cpp
    src/network/discovery_configuration_check.cpp
    src/network/discovery_target_profile_check.cpp
    src/network/rts_ring_check.cpp
    src/network/tapi_transfer_window_check.cpp
    src/network/session_queue_data_check.cpp
    src/physics/mechanical_drag_check.cpp
    src/physics/rts_profile_thread_allocation_check.cpp
    src/physics/rts_native_pure_methods_check.cpp
    src/physics/rts_native_copy_check.cpp
    src/physics/rts_native_cropzeros_check.cpp
    src/physics/rts_native_float_binary_check.cpp
    src/physics/rts_native_decimal_words_check.cpp
    src/physics/rts_native_decimal_scale_check.cpp
    src/physics/rts_native_decimal_providers_check.cpp
    src/physics/rts_native_move_closure_check.cpp
    src/physics/rts_custom_memory_pure_check.cpp
    src/physics/coefficient_table_check.cpp
    src/physics/profile_dependency_check.cpp
    src/physics/pit_lane_query_check.cpp
    src/physics/track_frame_check.cpp
    src/physics/track_coordinates_check.cpp
    src/physics/track_fpu_check.cpp
    src/physics/track_x87_runtime_check.cpp
    src/physics/track_surface_population_check.cpp
    src/physics/track_material_check.cpp
    src/physics/track_material_profile_check.cpp
    src/physics/track_link_math_check.cpp
    src/physics/damage_classification_check.cpp
    src/physics/damage_condition_input_check.cpp
    src/physics/model_iteration_check.cpp
    src/physics/model_damage_totals_check.cpp
    src/physics/model_initialize_check.cpp
    src/physics/suspension_condition_check.cpp
    src/physics/tire_condition_check.cpp
)

set_source_files_properties(
    src/core/physical_model_tree_pool_access.cpp
    src/core/physical_model_tree_operations.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/Gw-;$<$<CONFIG:Debug>:/Gy->;$<$<CONFIG:Release>:/Gy>"
)

set_source_files_properties(
    src/menus/foreground_view_reset.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-"
    VS_SETTINGS "BasicRuntimeChecks=Default"
)

target_sources(nr2003_recovered PRIVATE
    src/graphics/ogl_depth_atlas_capture.cpp
    src/graphics/ogl_depth_atlas_compiled.cpp
    src/graphics/ogl_depth_atlas_curves.cpp
    src/graphics/ogl_depth_atlas_geometry.cpp
    src/graphics/ogl_depth_atlas_math.cpp
    src/graphics/ogl_depth_atlas_matrix.cpp
    src/graphics/ogl_depth_atlas_model.cpp
    src/graphics/ogl_depth_atlas_passes.cpp
    src/graphics/ogl_depth_atlas_pbuffer.cpp
    src/graphics/ogl_depth_atlas_primitives.cpp
)
set_source_files_properties(
    src/graphics/ogl_depth_atlas_capture.cpp
    src/graphics/ogl_depth_atlas_compiled.cpp
    src/graphics/ogl_depth_atlas_curves.cpp
    src/graphics/ogl_depth_atlas_geometry.cpp
    src/graphics/ogl_depth_atlas_math.cpp
    src/graphics/ogl_depth_atlas_matrix.cpp
    src/graphics/ogl_depth_atlas_model.cpp
    src/graphics/ogl_depth_atlas_passes.cpp
    src/graphics/ogl_depth_atlas_pbuffer.cpp
    src/graphics/ogl_depth_atlas_primitives.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-"
)

add_dependencies(recovery_check rts rts_named_imports)
target_link_libraries(recovery_check PRIVATE nr2003_recovered "${NR2003_RTS_IMPORTS}")
add_executable(server_discovery_limits_check EXCLUDE_FROM_ALL
    tools/server_discovery_limits_check.cpp
    src/core/game_server_discovery_advertisement_limits_check.cpp
)
target_link_libraries(server_discovery_limits_check PRIVATE nr2003_recovered)
target_sources(nr2003_recovered PRIVATE src/core/physical_model_contact_pass.cpp)
set_source_files_properties(src/core/physical_model_contact_pass.cpp PROPERTIES COMPILE_OPTIONS "/Oy-;/arch:IA32;/fp:precise")
set_source_files_properties(src/core/physical_model_bank_visit.cpp PROPERTIES COMPILE_OPTIONS "/Oy-;/arch:IA32;/fp:precise")
set_source_files_properties(src/core/physical_model_bank_shared.cpp PROPERTIES COMPILE_OPTIONS "/Oy-;/Gy-;/arch:IA32;/fp:precise")
set_source_files_properties(src/core/game_server_session_step.cpp PROPERTIES COMPILE_OPTIONS "/Oy-;/arch:IA32;/fp:precise")
set_source_files_properties(src/physics/float_profile.cpp PROPERTIES COMPILE_OPTIONS "/arch:IA32;/fp:strict")
set_source_files_properties(src/physics/pit_lane_profiles.cpp PROPERTIES COMPILE_OPTIONS "/arch:IA32;/fp:strict")
set_source_files_properties(src/network/context_protected_store_float.cpp PROPERTIES COMPILE_OPTIONS "/Oy-;/arch:IA32;/fp:precise")
set_source_files_properties(src/core/game_server_session_configure_values.cpp PROPERTIES COMPILE_OPTIONS "/Oy-;/arch:IA32;/fp:precise")
find_program(NR2003_X87_CXX NAMES clang++ REQUIRED)

foreach(wear_unit IN ITEMS model_wear damage_condition_input model_initialize pit_lane_map_dispatch)
set(wear_source "src/physics/${wear_unit}.cpp")
set(wear_object "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/${wear_unit}.obj")
add_custom_command(OUTPUT "${wear_object}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
        -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
        -fno-omit-frame-pointer -fno-delete-null-pointer-checks
        -mlong-double-80 -mno-sse -mno-sse2 -mfpmath=387 -fno-fast-math -fno-math-errno
        -ffp-contract=off -frounding-math -ffp-exception-behavior=strict
        -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX
        "-O$<IF:$<CONFIG:Debug>,0,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
        "$<$<CONFIG:Debug>:-g;-gcodeview>" -Wall -Wextra -Werror "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
        -MD -MF "${wear_object}.d" -c "${CMAKE_CURRENT_SOURCE_DIR}/${wear_source}" -o "${wear_object}"
    DEPENDS "${wear_source}" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${wear_object}.d"
    COMMAND_EXPAND_LISTS VERBATIM)
set_source_files_properties("${wear_object}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${wear_object}")
endforeach()

find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(NR2003_RTS_DATA_OBJECT "${CMAKE_CURRENT_SOURCE_DIR}/.local/rts-build/$<CONFIG>/rts-image-data.views.obj")
set(NR2003_RTS_FACTS "${CMAKE_CURRENT_SOURCE_DIR}/.local/physics/rts-module-data-manifest-v1")
add_custom_command(OUTPUT "${NR2003_RTS_DATA_OBJECT}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-rts-image-data.py" build
        --compiler "${NR2003_X87_CXX}" --output "${NR2003_RTS_DATA_OBJECT}"
    DEPENDS tools/make-rts-image-data.py tools/publish-coff-views.py "${NR2003_X87_CXX}"
        "${NR2003_RTS_FACTS}/manifest.json"
        "${NR2003_RTS_FACTS}/source-recipe.json"
        "${NR2003_RTS_FACTS}/pointer-initializers.json"
        "${NR2003_RTS_FACTS}/typed-initializers.json"
        "${NR2003_RTS_FACTS}/exact-owner-spans.json"
        .local/physics/rts-whole-data-owner-cutover-v1/retained-pre-cutover-coff-archive.json
        .local/physics/rts-native-locale-initializers-v1/object-archive.json
        .local/physics/rts-native-module-initializers-v1/object-archive.json
        .local/physics/rts-loader-entry-v1/qualified-view-map.json
        "NR_stock/Papyrus/NASCAR Racing 2003 Season/rts.dll"
        "${CMAKE_CURRENT_LIST_FILE}"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    VERBATIM)
set_source_files_properties("${NR2003_RTS_DATA_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_RTS_DATA_OBJECT}" src/physics/rts_native_return_callbacks.cpp)
set(NR2003_RTS_INITIALIZERS_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>/rts_native_module_initializers.obj")
add_custom_command(OUTPUT "${NR2003_RTS_INITIALIZERS_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -fms-extensions
        -fno-exceptions -fno-rtti -fno-addrsig -fno-omit-frame-pointer -fno-delete-null-pointer-checks
        -DWIN32=1 -DWIN32_LEAN_AND_MEAN -Werror=section
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
        "-O$<IF:$<CONFIG:Debug>,0,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
        -MMD -MF "${NR2003_RTS_INITIALIZERS_OBJECT}.d"
        -c "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/rts_native_module_initializers.cpp"
        -o "${NR2003_RTS_INITIALIZERS_OBJECT}"
    DEPENDS src/physics/rts_native_module_initializers.cpp "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_RTS_INITIALIZERS_OBJECT}.d"
    VERBATIM)
set_source_files_properties("${NR2003_RTS_INITIALIZERS_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_RTS_INITIALIZERS_OBJECT}")
foreach(NR2003_RTS_STRING_UNIT IN ITEMS rts_string_profiles rts_cstring64)
    set(NR2003_RTS_STRING_SOURCE "src/physics/${NR2003_RTS_STRING_UNIT}.cpp")
    set(NR2003_RTS_STRING_DEFINE)
    if(NR2003_RTS_STRING_UNIT STREQUAL "rts_string_profiles")
        set(NR2003_RTS_STRING_SOURCE src/physics/rts_native_module_initializers.cpp)
        set(NR2003_RTS_STRING_DEFINE -DNR2003_RTS_STRING_PROFILES_ONLY=1)
    endif()
    set(NR2003_RTS_STRING_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>/${NR2003_RTS_STRING_UNIT}.obj")
    add_custom_command(OUTPUT "${NR2003_RTS_STRING_OBJECT}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -fms-extensions
            -fno-exceptions -fno-rtti -fno-addrsig -fomit-frame-pointer -fno-delete-null-pointer-checks
            -DWIN32=1 -DWIN32_LEAN_AND_MEAN ${NR2003_RTS_STRING_DEFINE}
            "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
            "-O$<IF:$<CONFIG:Debug>,1,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
            "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
            -MMD -MF "${NR2003_RTS_STRING_OBJECT}.d"
            -c "${CMAKE_CURRENT_SOURCE_DIR}/${NR2003_RTS_STRING_SOURCE}" -o "${NR2003_RTS_STRING_OBJECT}"
        DEPENDS "${NR2003_RTS_STRING_SOURCE}" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
        DEPFILE "${NR2003_RTS_STRING_OBJECT}.d"
        VERBATIM)
    set_source_files_properties("${NR2003_RTS_STRING_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    target_sources(nr2003_recovered PRIVATE "${NR2003_RTS_STRING_OBJECT}")
endforeach()
foreach(NR2003_RTS_DIRECTORY_UNIT IN ITEMS rts_directory_frames rts_public_file_operations
        rts_profile_file_open_dispatch rts_public_profile_io rts_conventional_memory
        rts_streaming_source_single rts_archive_bindings rts_session_token transport_file_bindings)
    set(NR2003_RTS_DIRECTORY_SOURCE "src/physics/${NR2003_RTS_DIRECTORY_UNIT}.cpp")
    if(NR2003_RTS_DIRECTORY_UNIT STREQUAL "rts_directory_frames")
        set(NR2003_RTS_DIRECTORY_SOURCE src/physics/rts_directory_operation.cpp)
    elseif(NR2003_RTS_DIRECTORY_UNIT STREQUAL "rts_streaming_source_single")
        set(NR2003_RTS_DIRECTORY_SOURCE src/menus/rts_streaming_source_single.cpp)
    elseif(NR2003_RTS_DIRECTORY_UNIT STREQUAL "transport_file_bindings")
        set(NR2003_RTS_DIRECTORY_SOURCE src/network/transport_file_bindings.cpp)
    endif()
    set(NR2003_RTS_DIRECTORY_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>/${NR2003_RTS_DIRECTORY_UNIT}.obj")
    set(NR2003_RTS_DIRECTORY_IR "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>/${NR2003_RTS_DIRECTORY_UNIT}.ll")
    add_custom_command(OUTPUT "${NR2003_RTS_DIRECTORY_OBJECT}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -fms-extensions
            -fno-exceptions -fno-rtti -fno-addrsig -fno-stack-protector
            -fomit-frame-pointer -fno-delete-null-pointer-checks -ffunction-sections
            -ftrivial-auto-var-init=uninitialized
            -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX -D_MT -D_DLL
            -DNR2003_RTS_DIRECTORY_FRAMES=1
            "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
            "-O$<IF:$<CONFIG:Debug>,1,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
            "$<$<CONFIG:Debug>:-g;-gcodeview>"
            "-I${CMAKE_CURRENT_SOURCE_DIR}/src" "-I${CMAKE_CURRENT_SOURCE_DIR}/src/physics"
            -MD -MF "${NR2003_RTS_DIRECTORY_OBJECT}.d"
            -S -emit-llvm "${CMAKE_CURRENT_SOURCE_DIR}/${NR2003_RTS_DIRECTORY_SOURCE}" -o "${NR2003_RTS_DIRECTORY_IR}"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -fno-addrsig -fomit-frame-pointer
            "-O$<IF:$<CONFIG:Debug>,1,2>" -c "${NR2003_RTS_DIRECTORY_IR}" -o "${NR2003_RTS_DIRECTORY_OBJECT}"
        DEPENDS "${NR2003_RTS_DIRECTORY_SOURCE}" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
        DEPFILE "${NR2003_RTS_DIRECTORY_OBJECT}.d"
        BYPRODUCTS "${NR2003_RTS_DIRECTORY_IR}"
        COMMAND_EXPAND_LISTS VERBATIM)
    set_source_files_properties("${NR2003_RTS_DIRECTORY_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    if(NR2003_RTS_DIRECTORY_UNIT STREQUAL "transport_file_bindings")
        target_sources(nr2003_transport_rts_compat PRIVATE "${NR2003_RTS_DIRECTORY_OBJECT}")
    elseif(NR2003_RTS_DIRECTORY_UNIT STREQUAL "rts_archive_bindings")
        set(NR2003_RTS_ARCHIVE_BINDINGS_OBJECT "${NR2003_RTS_DIRECTORY_OBJECT}")
    else()
        target_sources(nr2003_recovered PRIVATE "${NR2003_RTS_DIRECTORY_OBJECT}")
    endif()
endforeach()
set(NR2003_WORKER_REFERENCE_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/worker_reference_lifetime.obj")
add_custom_command(OUTPUT "${NR2003_WORKER_REFERENCE_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -fms-extensions
        -fno-exceptions -fno-rtti -fno-addrsig -fno-stack-protector
        -fno-omit-frame-pointer -fno-delete-null-pointer-checks
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
        "-O$<IF:$<CONFIG:Debug>,1,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "$<$<CONFIG:Debug>:-g;-gcodeview>"
        -MMD -MF "${NR2003_WORKER_REFERENCE_OBJECT}.d"
        -c "${CMAKE_CURRENT_SOURCE_DIR}/src/network/worker_reference_lifetime.cpp"
        -o "${NR2003_WORKER_REFERENCE_OBJECT}"
    DEPENDS src/network/worker_reference_lifetime.cpp src/network/worker_reference_lifetime.h
        "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_WORKER_REFERENCE_OBJECT}.d"
    COMMAND_EXPAND_LISTS VERBATIM)
set_source_files_properties("${NR2003_WORKER_REFERENCE_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_WORKER_REFERENCE_OBJECT}")
set(NR2003_RTS_FLOAT_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>/rts_native_float_startup.obj")
add_custom_command(OUTPUT "${NR2003_RTS_FLOAT_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
        -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
        -fno-omit-frame-pointer -fno-delete-null-pointer-checks
        -mlong-double-80 -mno-sse -mno-sse2 -mfpmath=387 -mfxsr
        -fno-fast-math -ffp-contract=off -ffp-exception-behavior=ignore
        -DWIN32=1 -DWIN32_LEAN_AND_MEAN -D_MT -D_DLL -Werror=section
        "-O$<IF:$<CONFIG:Debug>,0,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
        -MMD -MF "${NR2003_RTS_FLOAT_OBJECT}.d"
        -c "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/rts_native_float_startup.cpp"
        -o "${NR2003_RTS_FLOAT_OBJECT}"
    DEPENDS src/physics/rts_native_float_startup.cpp "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_RTS_FLOAT_OBJECT}.d"
    VERBATIM)
set_source_files_properties("${NR2003_RTS_FLOAT_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_RTS_FLOAT_OBJECT}")
foreach(NR2003_EXTENDED_SOURCE IN ITEMS
        src/core/task_clock_math.cpp
        src/core/platform_input_calibration_math.cpp
        src/graphics/dxg_surface_filter_math.cpp
        src/menus/sound_bank_resource_metrics.cpp
        src/menus/sound_bank_playback_bridge.cpp
        src/menus/sound_bank_transition.cpp
        src/menus/sound_bank_transition_children.cpp
        src/menus/sound_bank_weights.cpp
        server_sound_bank_playback_bridge
        server_sound_bank_transition
        server_sound_bank_weights
        src/network/recording_ambient.cpp
        src/menus/audio_tick.cpp
        server_audio_tick
        src/menus/audio_buffer_scalar_math.cpp
        server_audio_buffer_scalar_math
        src/menus/sound_bank_primary_mix.cpp
        src/menus/sound_bank_secondary_mix.cpp
        src/menus/sound_bank_zero_render.cpp
        server_sound_bank_primary_mix
        server_sound_bank_secondary_mix
        server_sound_bank_zero_render)
    get_filename_component(NR2003_EXTENDED_UNIT "${NR2003_EXTENDED_SOURCE}" NAME_WE)
    string(REGEX REPLACE "^server_" "" NR2003_EXTENDED_PROFILE_UNIT "${NR2003_EXTENDED_UNIT}")
    if(NOT NR2003_EXTENDED_PROFILE_UNIT STREQUAL NR2003_EXTENDED_UNIT)
        set(NR2003_EXTENDED_SOURCE "src/menus/${NR2003_EXTENDED_PROFILE_UNIT}.cpp")
    endif()
    set(NR2003_EXTENDED_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/${NR2003_EXTENDED_UNIT}.obj")
    if(NR2003_EXTENDED_UNIT STREQUAL "task_clock_math")
        set(NR2003_EXTENDED_DEFINE -DNR2003_TASK_CLOCK_ARITHMETIC=1)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "platform_input_calibration_math")
        set(NR2003_EXTENDED_DEFINE -DNR2003_INPUT_CALIBRATION_X87=1)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "dxg_surface_filter_math")
        set(NR2003_EXTENDED_DEFINE -DNR2003_DXG_EXTENDED_FILTER_MATH=1)
    elseif(NR2003_EXTENDED_PROFILE_UNIT STREQUAL "sound_bank_playback_bridge")
        set(NR2003_EXTENDED_DEFINE -fomit-frame-pointer -fno-rounding-math -ffp-exception-behavior=ignore)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "recording_ambient")
        set(NR2003_EXTENDED_DEFINE -DNR2003_EXTENDED_X87=1 "-I${CMAKE_CURRENT_SOURCE_DIR}/src")
    elseif(NR2003_EXTENDED_PROFILE_UNIT STREQUAL "sound_bank_weights" OR NR2003_EXTENDED_PROFILE_UNIT STREQUAL "audio_tick"
            OR NR2003_EXTENDED_PROFILE_UNIT STREQUAL "audio_buffer_scalar_math")
        set(NR2003_EXTENDED_DEFINE -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX "-I${CMAKE_CURRENT_SOURCE_DIR}/src")
    else()
        unset(NR2003_EXTENDED_DEFINE)
    endif()
    if(NOT NR2003_EXTENDED_PROFILE_UNIT STREQUAL NR2003_EXTENDED_UNIT)
        list(APPEND NR2003_EXTENDED_DEFINE -DNR2003_SERVER_AUDIO=1)
    endif()
    add_custom_command(OUTPUT "${NR2003_EXTENDED_OBJECT}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
            -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig -fno-omit-frame-pointer
            -mlong-double-80 -mno-sse -mno-sse2 -mfpmath=387 -fno-fast-math -fno-math-errno
            -ffp-contract=off -frounding-math -ffp-exception-behavior=strict
            ${NR2003_EXTENDED_DEFINE} -Wall -Wextra -Werror
            "-O$<IF:$<CONFIG:Debug>,0,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
            "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
            "$<$<CONFIG:Debug>:-g;-gcodeview>"
            "-I${CMAKE_CURRENT_SOURCE_DIR}/src/core"
            -MMD -MF "${NR2003_EXTENDED_OBJECT}.d"
            -c "${CMAKE_CURRENT_SOURCE_DIR}/${NR2003_EXTENDED_SOURCE}"
            -o "${NR2003_EXTENDED_OBJECT}"
        DEPENDS "${NR2003_EXTENDED_SOURCE}" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
        DEPFILE "${NR2003_EXTENDED_OBJECT}.d"
        COMMAND_EXPAND_LISTS VERBATIM)
    set_source_files_properties("${NR2003_EXTENDED_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    target_sources(nr2003_recovered PRIVATE "${NR2003_EXTENDED_OBJECT}")
endforeach()
set(NR2003_TASK_FEEDBACK_RESET_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/task_feedback_reset.cpp")
set(NR2003_TASK_FEEDBACK_RESET_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/task_feedback_reset.obj")
set(NR2003_TASK_FEEDBACK_RESET_IR "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/task_feedback_reset.ll")
add_custom_command(OUTPUT "${NR2003_TASK_FEEDBACK_RESET_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
        -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
        -fomit-frame-pointer -fno-delete-null-pointer-checks
        -mlong-double-80 -mno-sse -mno-sse2 -mfpmath=387
        -fno-fast-math -fno-math-errno -ffp-contract=off
        -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX -D_MT -D_DLL
        -Wall -Wextra -Werror
        "-O$<IF:$<CONFIG:Debug>,1,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
        "$<$<CONFIG:Debug>:-g;-gcodeview>"
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
        -MD -MF "${NR2003_TASK_FEEDBACK_RESET_OBJECT}.d"
        -S -emit-llvm "${NR2003_TASK_FEEDBACK_RESET_SOURCE}"
        -o "${NR2003_TASK_FEEDBACK_RESET_IR}"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc
        "-O$<IF:$<CONFIG:Debug>,1,2>" -fno-addrsig
        -c "${NR2003_TASK_FEEDBACK_RESET_IR}" -o "${NR2003_TASK_FEEDBACK_RESET_OBJECT}"
    DEPENDS "${NR2003_TASK_FEEDBACK_RESET_SOURCE}" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_TASK_FEEDBACK_RESET_OBJECT}.d"
    BYPRODUCTS "${NR2003_TASK_FEEDBACK_RESET_IR}"
    COMMAND_EXPAND_LISTS VERBATIM)
set_source_files_properties("${NR2003_TASK_FEEDBACK_RESET_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_TASK_FEEDBACK_RESET_OBJECT}")
# Keep physical caller homes opaque to cross-module argument elimination.
set(NR2003_LAYOUT_PRIMITIVES_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/menus/layout_primitives.cpp")
set(NR2003_LAYOUT_PRIMITIVES_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/layout_primitives.obj")
set(NR2003_LAYOUT_PRIMITIVES_IR "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/layout_primitives.ll")
add_custom_command(OUTPUT "${NR2003_LAYOUT_PRIMITIVES_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
        -fno-lto -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
        -fno-omit-frame-pointer -fno-delete-null-pointer-checks
        -mlong-double-80 -mno-sse -mfpmath=387 -fno-fast-math -ffp-contract=off
        -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX -D_MT -D_DLL
        "-O$<IF:$<CONFIG:Debug>,1,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
        "$<$<CONFIG:Debug>:-g;-gcodeview>"
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src" "-I${CMAKE_CURRENT_SOURCE_DIR}/src/graphics"
        -MD -MF "${NR2003_LAYOUT_PRIMITIVES_OBJECT}.d"
        -S -emit-llvm "${NR2003_LAYOUT_PRIMITIVES_SOURCE}" -o "${NR2003_LAYOUT_PRIMITIVES_IR}"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc
        -fno-lto "-O$<IF:$<CONFIG:Debug>,1,2>" -fno-addrsig
        -c "${NR2003_LAYOUT_PRIMITIVES_IR}" -o "${NR2003_LAYOUT_PRIMITIVES_OBJECT}"
    DEPENDS "${NR2003_LAYOUT_PRIMITIVES_SOURCE}" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_LAYOUT_PRIMITIVES_OBJECT}.d"
    BYPRODUCTS "${NR2003_LAYOUT_PRIMITIVES_IR}"
    COMMAND_EXPAND_LISTS VERBATIM)
set_source_files_properties("${NR2003_LAYOUT_PRIMITIVES_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_LAYOUT_PRIMITIVES_OBJECT}")
# O1 keeps the setter's argument read after EnterCriticalSection.
set(NR2003_GAME_VIEW_NATIVE_CLOSE_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/game_server_view_transfer.obj")
add_custom_command(OUTPUT "${NR2003_GAME_VIEW_NATIVE_CLOSE_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
        -fms-extensions -fexceptions -fcxx-exceptions -fno-addrsig
        -fno-omit-frame-pointer -DWIN32=1 -DWIN32_LEAN_AND_MEAN
        -DNR2003_GAME_VIEW_NATIVE_CLOSE=1 -Wall -Wextra -H
        "-O$<IF:$<CONFIG:Debug>,1,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
        "$<$<CONFIG:Debug>:-g;-gcodeview>"
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src/core"
        -MMD -MF "${NR2003_GAME_VIEW_NATIVE_CLOSE_OBJECT}.d"
        -c "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_view_transfer.cpp"
        -o "${NR2003_GAME_VIEW_NATIVE_CLOSE_OBJECT}"
    DEPENDS src/core/game_server_view_transfer.cpp "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_GAME_VIEW_NATIVE_CLOSE_OBJECT}.d"
    COMMAND_EXPAND_LISTS
    VERBATIM)
set_source_files_properties("${NR2003_GAME_VIEW_NATIVE_CLOSE_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_GAME_VIEW_NATIVE_CLOSE_OBJECT}")
# Clang keeps the nine native-thiscall entries in one readable source unit.
set(NR2003_OGL_RESOURCE_RECORDS_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/ogl_resource_records.obj")
set(NR2003_OGL_RESOURCE_RECORDS_IR "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/ogl_resource_records.ll")
add_custom_command(OUTPUT "${NR2003_OGL_RESOURCE_RECORDS_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
        -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
        -fno-omit-frame-pointer -fno-delete-null-pointer-checks
        -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX -D_MT -D_DLL
        "-O$<IF:$<CONFIG:Debug>,0,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
        "$<$<CONFIG:Debug>:-g;-gcodeview>"
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src/graphics"
        -MD -MF "${NR2003_OGL_RESOURCE_RECORDS_OBJECT}.d"
        -S -emit-llvm "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/ogl_resource_records.cpp"
        -o "${NR2003_OGL_RESOURCE_RECORDS_IR}"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc
        "-O$<IF:$<CONFIG:Debug>,0,2>" -fno-addrsig
        -c "${NR2003_OGL_RESOURCE_RECORDS_IR}" -o "${NR2003_OGL_RESOURCE_RECORDS_OBJECT}"
    DEPENDS src/graphics/ogl_resource_records.cpp "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_OGL_RESOURCE_RECORDS_OBJECT}.d"
    BYPRODUCTS "${NR2003_OGL_RESOURCE_RECORDS_IR}"
    COMMAND_EXPAND_LISTS
    VERBATIM)
set_source_files_properties("${NR2003_OGL_RESOURCE_RECORDS_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_OGL_RESOURCE_RECORDS_OBJECT}")
set(NR2003_OGL_NATIVE_OBJECTS "${NR2003_OGL_RESOURCE_RECORDS_OBJECT}")
foreach(NR2003_OGL_NATIVE_UNIT IN ITEMS
        ogl_base_three_word_leaf ogl_auxiliary_vector ogl_transform_delete ogl_character_search ogl_compiled_state_check
        ogl_compiled_state_tables ogl_node_descriptor_factories ogl_point_light_data
        ogl_white_resource_data ogl_material_lifetime_table)
    set(NR2003_OGL_NATIVE_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/${NR2003_OGL_NATIVE_UNIT}.cpp")
    set(NR2003_OGL_NATIVE_DEBUG_OPT 0)
    set(NR2003_OGL_NATIVE_FRAME_FLAG -fno-omit-frame-pointer)
    set(NR2003_OGL_NATIVE_DEFINES -Werror=section)
    if(NR2003_OGL_NATIVE_UNIT STREQUAL "ogl_base_three_word_leaf")
        set(NR2003_OGL_NATIVE_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/ogl_compiled_state_values.cpp")
        set(NR2003_OGL_NATIVE_DEBUG_OPT 1)
        set(NR2003_OGL_NATIVE_FRAME_FLAG -fomit-frame-pointer)
        set(NR2003_OGL_NATIVE_DEFINES -DNR2003_OGL_BASE_THREE_WORD_LEAF=1)
    endif()
    if(NR2003_OGL_NATIVE_UNIT STREQUAL "ogl_material_lifetime_table")
        set(NR2003_OGL_NATIVE_DEBUG_OPT 1)
        set(NR2003_OGL_NATIVE_FRAME_FLAG -fomit-frame-pointer)
    endif()
    if(NR2003_OGL_NATIVE_UNIT STREQUAL "ogl_auxiliary_vector")
        set(NR2003_OGL_NATIVE_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/ogl_resource_view.cpp")
        set(NR2003_OGL_NATIVE_DEBUG_OPT 1)
        set(NR2003_OGL_NATIVE_FRAME_FLAG -fomit-frame-pointer)
        set(NR2003_OGL_NATIVE_DEFINES -DNR2003_OGL_AUXILIARY_VECTOR_ONLY=1)
    endif()
    if(NR2003_OGL_NATIVE_UNIT STREQUAL "ogl_transform_delete")
        set(NR2003_OGL_NATIVE_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/ogl_resource_view.cpp")
        set(NR2003_OGL_NATIVE_DEBUG_OPT 1)
        set(NR2003_OGL_NATIVE_FRAME_FLAG -fomit-frame-pointer)
        set(NR2003_OGL_NATIVE_DEFINES -DNR2003_OGL_TRANSFORM_DELETE_ONLY=1)
    endif()
    if(NR2003_OGL_NATIVE_UNIT STREQUAL "ogl_character_search")
        set(NR2003_OGL_NATIVE_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/ogl_crt_strings.cpp")
        set(NR2003_OGL_NATIVE_DEBUG_OPT 1)
        set(NR2003_OGL_NATIVE_FRAME_FLAG -fomit-frame-pointer)
        set(NR2003_OGL_NATIVE_DEFINES -DNR2003_OGL_CHARACTER_ONLY=1)
    endif()
    set(NR2003_OGL_NATIVE_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/${NR2003_OGL_NATIVE_UNIT}.obj")
    set(NR2003_OGL_NATIVE_IR "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/${NR2003_OGL_NATIVE_UNIT}.ll")
    set(NR2003_OGL_NATIVE_COMPILED_OBJECT "${NR2003_OGL_NATIVE_OBJECT}")
    if(NR2003_OGL_NATIVE_UNIT STREQUAL "ogl_compiled_state_tables")
        set(NR2003_OGL_NATIVE_COMPILED_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/${NR2003_OGL_NATIVE_UNIT}.raw.obj")
    endif()
    add_custom_command(OUTPUT "${NR2003_OGL_NATIVE_COMPILED_OBJECT}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
            -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
            "${NR2003_OGL_NATIVE_FRAME_FLAG}" -fno-delete-null-pointer-checks
            -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX -D_MT -D_DLL
            "-O$<IF:$<CONFIG:Debug>,${NR2003_OGL_NATIVE_DEBUG_OPT},2>"
            "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
            "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
            "$<$<CONFIG:Debug>:-g;-gcodeview>"
            ${NR2003_OGL_NATIVE_DEFINES}
            "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
            "-I${CMAKE_CURRENT_SOURCE_DIR}/src/graphics"
            -MD -MF "${NR2003_OGL_NATIVE_OBJECT}.d"
            -S -emit-llvm "${NR2003_OGL_NATIVE_SOURCE}"
            -o "${NR2003_OGL_NATIVE_IR}"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc
            "-O$<IF:$<CONFIG:Debug>,${NR2003_OGL_NATIVE_DEBUG_OPT},2>" -fno-addrsig
            -c "${NR2003_OGL_NATIVE_IR}" -o "${NR2003_OGL_NATIVE_COMPILED_OBJECT}"
        DEPENDS "${NR2003_OGL_NATIVE_SOURCE}" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
        DEPFILE "${NR2003_OGL_NATIVE_OBJECT}.d"
        BYPRODUCTS "${NR2003_OGL_NATIVE_IR}"
        COMMAND_EXPAND_LISTS
        VERBATIM)
    if(NR2003_OGL_NATIVE_UNIT STREQUAL "ogl_compiled_state_tables")
        add_custom_command(OUTPUT "${NR2003_OGL_NATIVE_OBJECT}"
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-ogl-interface-data.py"
                --object "${NR2003_OGL_NATIVE_COMPILED_OBJECT}" --output "${NR2003_OGL_NATIVE_OBJECT}"
            DEPENDS "${NR2003_OGL_NATIVE_COMPILED_OBJECT}" tools/make-ogl-interface-data.py
                tools/publish-coff-views.py "NR_stock/Papyrus/NASCAR Racing 2003 Season/rend_ogl.dll"
            BYPRODUCTS "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/${NR2003_OGL_NATIVE_UNIT}.recipe.json"
                "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/${NR2003_OGL_NATIVE_UNIT}.layout.json"
                "${NR2003_OGL_NATIVE_OBJECT}.views.json"
            WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
            VERBATIM)
    endif()
    set_source_files_properties("${NR2003_OGL_NATIVE_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    if(NR2003_OGL_NATIVE_UNIT STREQUAL "ogl_compiled_state_check")
        target_sources(recovery_check PRIVATE "${NR2003_OGL_NATIVE_OBJECT}")
    else()
        target_sources(nr2003_recovered PRIVATE "${NR2003_OGL_NATIVE_OBJECT}")
    endif()
    list(APPEND NR2003_OGL_NATIVE_OBJECTS "${NR2003_OGL_NATIVE_OBJECT}")
endforeach()
add_custom_target(nr2003_ogl_native_objects DEPENDS ${NR2003_OGL_NATIVE_OBJECTS})
add_dependencies(nr2003_ogl_native_objects nr2003_recovered)
set(NR2003_RTS_FILE_TAIL_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/rts_file_dispatch_closure.cpp")
set(NR2003_RTS_FILE_TAIL_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>/rts_file_tail_leaves.obj")
set(NR2003_RTS_FILE_TAIL_IR "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>/rts_file_tail_leaves.ll")
add_custom_command(OUTPUT "${NR2003_RTS_FILE_TAIL_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
        -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
        -fomit-frame-pointer -fno-delete-null-pointer-checks -ffunction-sections
        -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX -D_MT -D_DLL
        -DNR2003_RTS_FILE_TAIL_LEAVES=1
        "-O$<IF:$<CONFIG:Debug>,1,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
        "$<$<CONFIG:Debug>:-g;-gcodeview>"
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src" "-I${CMAKE_CURRENT_SOURCE_DIR}/src/physics"
        -MD -MF "${NR2003_RTS_FILE_TAIL_OBJECT}.d"
        -S -emit-llvm "${NR2003_RTS_FILE_TAIL_SOURCE}" -o "${NR2003_RTS_FILE_TAIL_IR}"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc
        "-O$<IF:$<CONFIG:Debug>,1,2>" -fno-addrsig
        -c "${NR2003_RTS_FILE_TAIL_IR}" -o "${NR2003_RTS_FILE_TAIL_OBJECT}"
    DEPENDS "${NR2003_RTS_FILE_TAIL_SOURCE}" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_RTS_FILE_TAIL_OBJECT}.d"
    BYPRODUCTS "${NR2003_RTS_FILE_TAIL_IR}"
    COMMAND_EXPAND_LISTS VERBATIM)
set_source_files_properties("${NR2003_RTS_FILE_TAIL_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_RTS_FILE_TAIL_OBJECT}")
add_custom_target(nr2003_rts_native_objects DEPENDS "${NR2003_RTS_FILE_TAIL_OBJECT}")
add_dependencies(nr2003_rts_native_objects nr2003_recovered)
set(NR2003_OGL_RESOURCE_MATRIX_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/ogl_resource_matrix.obj")
set(NR2003_OGL_RESOURCE_MATRIX_IR "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/ogl_resource_matrix.ll")
add_custom_command(OUTPUT "${NR2003_OGL_RESOURCE_MATRIX_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
        -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
        -fno-omit-frame-pointer -fno-delete-null-pointer-checks
        -mlong-double-80 -mno-sse -mno-sse2 -mfpmath=387
        -fno-fast-math -ffp-contract=off -frounding-math -ffp-exception-behavior=strict
        -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX -D_MT -D_DLL -Werror=section
        -DNR2003_EXTENDED_X87=1
        "-O$<IF:$<CONFIG:Debug>,0,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
        "$<$<CONFIG:Debug>:-g;-gcodeview>"
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
        -MMD -MF "${NR2003_OGL_RESOURCE_MATRIX_OBJECT}.d"
        -S -emit-llvm "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/ogl_resource_matrix.cpp"
        -o "${NR2003_OGL_RESOURCE_MATRIX_IR}"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc
        "-O$<IF:$<CONFIG:Debug>,0,2>" -fno-addrsig
        -c "${NR2003_OGL_RESOURCE_MATRIX_IR}" -o "${NR2003_OGL_RESOURCE_MATRIX_OBJECT}"
    DEPENDS src/graphics/ogl_resource_matrix.cpp "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_OGL_RESOURCE_MATRIX_OBJECT}.d"
    BYPRODUCTS "${NR2003_OGL_RESOURCE_MATRIX_IR}"
    COMMAND_EXPAND_LISTS
    VERBATIM)
set_source_files_properties("${NR2003_OGL_RESOURCE_MATRIX_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_OGL_RESOURCE_MATRIX_OBJECT}")
set(NR2003_MAIN_DATA_OBJECT "${CMAKE_CURRENT_SOURCE_DIR}/.local/main-build/$<CONFIG>/main-data.views.obj")
add_custom_command(OUTPUT "${NR2003_MAIN_DATA_OBJECT}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-main-data.py"
        --build --compiler "${NR2003_X87_CXX}" --output "${NR2003_MAIN_DATA_OBJECT}"
    DEPENDS tools/make-main-data.py tools/publish-coff-views.py "${NR2003_X87_CXX}"
        "NR_stock/Papyrus/NASCAR Racing 2003 Season/NR2003.exe" "${CMAKE_CURRENT_LIST_FILE}"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    VERBATIM)
set_source_files_properties("${NR2003_MAIN_DATA_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_MAIN_DATA_OBJECT}")
set(NR2003_SERVER_STARTUP_DATA "${CMAKE_CURRENT_SOURCE_DIR}/.local/server-build/$<CONFIG>/server-startup-data.obj")
set(NR2003_SERVER_STOCK "NR_stock/Papyrus/NASCAR Racing 2003 Season/server.exe")
add_custom_command(OUTPUT "${NR2003_SERVER_STARTUP_DATA}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-main-data.py"
        --module server --stock "${NR2003_SERVER_STOCK}" --build --compiler "${NR2003_X87_CXX}"
        --output "${NR2003_SERVER_STARTUP_DATA}"
    DEPENDS tools/make-main-data.py tools/publish-coff-views.py "${NR2003_X87_CXX}"
        "${NR2003_SERVER_STOCK}" "${CMAKE_CURRENT_LIST_FILE}"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    VERBATIM)
set_source_files_properties("${NR2003_SERVER_STARTUP_DATA}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_SERVER_STARTUP_DATA}")
set(NR2003_main_ZERO_STOCK NR2003.exe)
set(NR2003_server_ZERO_STOCK server.exe)
foreach(module IN ITEMS main server)
    set(zero_stock "NR_stock/Papyrus/NASCAR Racing 2003 Season/${NR2003_${module}_ZERO_STOCK}")
    set(zero_source "src/runtime/${module}_image_data.cpp")
    set(zero_views "${CMAKE_CURRENT_SOURCE_DIR}/tools/${module}-data-views.json")
    set(zero_object "${CMAKE_CURRENT_SOURCE_DIR}/.local/${module}-build/$<CONFIG>/${module}-zero.views.obj")
    add_custom_command(OUTPUT "${zero_object}"
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-main-data.py"
            --build --compiler "${CMAKE_CXX_COMPILER}" --zero-views "${zero_views}"
            --zero-module "${module}" --stock "${zero_stock}" --output "${zero_object}"
        DEPENDS "${zero_source}" tools/make-main-data.py tools/publish-coff-views.py
            "${zero_views}" "${CMAKE_CXX_COMPILER}" "${zero_stock}" "${CMAKE_CURRENT_LIST_FILE}"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        VERBATIM)
    set_source_files_properties("${zero_object}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    target_sources(nr2003_recovered PRIVATE "${zero_object}")
endforeach()

# Keep the native entry's SEH3 frame ABI and recovered dispatcher.
get_filename_component(NR2003_LLVM_DIRECTORY "${NR2003_X87_CXX}" DIRECTORY)
find_program(NR2003_COFF_COPY NAMES llvm-objcopy HINTS "${NR2003_LLVM_DIRECTORY}" REQUIRED)
find_program(NR2003_DLLTOOL NAMES llvm-dlltool HINTS "${NR2003_LLVM_DIRECTORY}" REQUIRED)
set(NR2003_D3D8_IMPORTS "${CMAKE_CURRENT_BINARY_DIR}/d3d8_legacy.lib")
add_custom_command(OUTPUT "${NR2003_D3D8_IMPORTS}"
    COMMAND "${NR2003_DLLTOOL}" -m i386 -k
        -d "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/d3d8_legacy.def" -l "${NR2003_D3D8_IMPORTS}"
    DEPENDS src/runtime/d3d8_legacy.def
    VERBATIM)
add_custom_target(d3d8_legacy_imports DEPENDS "${NR2003_D3D8_IMPORTS}")
set(NR2003_main_ENTRY_SOURCE src/core/crt_process_entry.cpp)
set(NR2003_server_ENTRY_SOURCE src/core/server_process_entry.cpp)
foreach(module IN ITEMS main server)
    set(entry_target "nr2003_${module}_entry_source")
    set(entry_directory "${CMAKE_CURRENT_SOURCE_DIR}/.local/${module}-build/$<CONFIG>")
    set(entry_object "${entry_directory}/${module}-entry.obj")
    add_library(${entry_target} OBJECT EXCLUDE_FROM_ALL "${NR2003_${module}_ENTRY_SOURCE}")
    target_include_directories(${entry_target} PRIVATE src)
    target_compile_features(${entry_target} PRIVATE cxx_std_17)
    target_compile_definitions(${entry_target} PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN NOMINMAX)
    target_compile_options(${entry_target} PRIVATE /W4 /WX /EHsc /Oy- /GS- /Gy)
    set_property(TARGET ${entry_target} PROPERTY INTERPROCEDURAL_OPTIMIZATION FALSE)
    add_custom_command(OUTPUT "${entry_object}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${entry_directory}"
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-main-entry.py"
            --module "${module}" --object "$<TARGET_OBJECTS:${entry_target}>"
            --objcopy "${NR2003_COFF_COPY}" --output "${entry_object}"
        DEPENDS ${entry_target} "$<TARGET_OBJECTS:${entry_target}>"
            tools/make-main-entry.py tools/publish-coff-views.py "${NR2003_COFF_COPY}"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        VERBATIM)
    set_source_files_properties("${entry_object}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    target_sources(nr2003_recovered PRIVATE "${entry_object}")
    add_dependencies(nr2003_recovered ${entry_target})

    # The EXEs use the same public names but different CRT and table owners.
    set(export_defines)
    if(module STREQUAL "server")
        set(export_defines -DNR2003_BUILD_SERVER_INITIALIZERS=1)
    endif()
    foreach(unit IN ITEMS profile_cstring_exports profile_single_value_exports
            autochat_profile_startup big_integer_startup native_class_exports)
        set(export_source "${CMAKE_CURRENT_SOURCE_DIR}/src/core/${unit}.cpp")
        set(export_object "${entry_directory}/${module}-${unit}.obj")
        add_custom_command(OUTPUT "${export_object}"
            COMMAND "${CMAKE_COMMAND}" -E make_directory "${entry_directory}"
            COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
                -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig -fno-strict-aliasing
                -ffunction-sections -fno-omit-frame-pointer
                -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX ${export_defines}
                "-O$<IF:$<CONFIG:Debug>,0,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
                "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
                "$<$<CONFIG:Debug>:-g;-gcodeview>"
                -Wall -Wextra -Werror "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
                -MD -MF "${export_object}.d" -c "${export_source}" -o "${export_object}"
            DEPENDS "${export_source}" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
            DEPFILE "${export_object}.d"
            COMMAND_EXPAND_LISTS VERBATIM)
        set_source_files_properties("${export_object}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
        if(unit STREQUAL "native_class_exports")
            set(NR2003_${module}_CLASS_EXPORT_OBJECT "${export_object}")
        else()
            target_sources(nr2003_recovered PRIVATE "${export_object}")
        endif()
    endforeach()
endforeach()

add_library(nr2003_server_crt_support OBJECT src/core/server_startup.cpp src/core/server_startup_data.cpp)
target_include_directories(nr2003_server_crt_support PRIVATE src)
target_compile_features(nr2003_server_crt_support PRIVATE cxx_std_17)
target_compile_definitions(nr2003_server_crt_support PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN NOMINMAX)
target_compile_options(nr2003_server_crt_support PRIVATE /W4 /WX /EHsc /Oy- /GS- /Gy)
set_property(TARGET nr2003_server_crt_support PROPERTY INTERPROCEDURAL_OPTIMIZATION FALSE)
target_sources(nr2003_recovered PRIVATE $<TARGET_OBJECTS:nr2003_server_crt_support>)

# Keep Config objects separate from Main and its notification storage.
add_library(nr2003_config_source OBJECT EXCLUDE_FROM_ALL src/menus/config_application.cpp)
add_library(nr2003_config_entry_source OBJECT EXCLUDE_FROM_ALL src/menus/config_application.cpp)
add_library(nr2003_config_seh_source OBJECT EXCLUDE_FROM_ALL
    src/core/crt_seh_handler.cpp src/core/crt_seh_guard.cpp
    src/core/crt_seh_local.cpp src/core/crt_seh_notify.cpp)
add_library(nr2003_config_section_data_source OBJECT EXCLUDE_FROM_ALL
    src/menus/config_section_data.cpp)
add_library(nr2003_config_crt_data_source OBJECT EXCLUDE_FROM_ALL
    src/menus/config_crt_data.cpp)
add_library(nr2003_config_descriptor_source OBJECT EXCLUDE_FROM_ALL
    src/menus/config_object_descriptors.cpp src/menus/config_track_descriptors.cpp
    src/menus/config_scene_descriptors.cpp src/menus/config_material_descriptors.cpp
    src/menus/config_stamp_callbacks.cpp
    src/menus/config_primitive_descriptors.cpp src/menus/config_vertex_descriptors.cpp)
add_library(nr2003_config_float_engine OBJECT EXCLUDE_FROM_ALL
    src/menus/config_float_conversion.cpp
    src/graphics/ogl_float_format.cpp src/graphics/ogl_float_digits.cpp
    src/graphics/ogl_float_parse.cpp src/graphics/ogl_numeric_binary.cpp
    src/graphics/ogl_numeric_words.cpp src/graphics/ogl_numeric_decimal_words.cpp
    src/graphics/ogl_numeric_scale.cpp src/graphics/ogl_numeric_digits.cpp
    src/graphics/ogl_numeric_parse.cpp src/graphics/ogl_numeric_data.cpp)
foreach(target nr2003_config_source nr2003_config_entry_source nr2003_config_seh_source
        nr2003_config_section_data_source nr2003_config_crt_data_source
        nr2003_config_descriptor_source nr2003_config_float_engine)
    target_include_directories(${target} PRIVATE src src/menus)
    target_compile_features(${target} PRIVATE cxx_std_17)
    target_compile_definitions(${target} PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN)
    set_target_properties(${target} PROPERTIES
        MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
        INTERPROCEDURAL_OPTIMIZATION FALSE)
endforeach()
foreach(target nr2003_config_source nr2003_config_entry_source nr2003_config_section_data_source
        nr2003_config_crt_data_source nr2003_config_descriptor_source nr2003_config_float_engine)
    target_compile_options(${target} PRIVATE /W4 /WX /EHsc /arch:IA32 /fp:strict /Oy-)
endforeach()
target_compile_options(nr2003_config_seh_source PRIVATE /W1 /WX- /EHsc /Oy-)
target_compile_definitions(nr2003_config_entry_source PRIVATE NR2003_CONFIG_ENTRY_ONLY=1)
target_compile_options(nr2003_config_entry_source PRIVATE /GS-)
set(NR2003_CONFIG_BOUND_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/.local/config-build/$<CONFIG>")
set(NR2003_CONFIG_SECTION_DATA_OBJECT "${NR2003_CONFIG_BOUND_DIRECTORY}/config-section-data.obj")
add_custom_command(OUTPUT "${NR2003_CONFIG_SECTION_DATA_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${NR2003_CONFIG_BOUND_DIRECTORY}"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "$<TARGET_OBJECTS:nr2003_config_section_data_source>" "${NR2003_CONFIG_SECTION_DATA_OBJECT}"
    DEPENDS nr2003_config_section_data_source "$<TARGET_OBJECTS:nr2003_config_section_data_source>"
    COMMAND_EXPAND_LISTS
    VERBATIM)
add_custom_target(nr2003_config_section_data DEPENDS "${NR2003_CONFIG_SECTION_DATA_OBJECT}")
set(NR2003_CONFIG_ENTRY_OBJECT "${NR2003_CONFIG_BOUND_DIRECTORY}/config-entry.obj")
set(NR2003_CONFIG_BOUND_OBJECTS "${NR2003_CONFIG_ENTRY_OBJECT}")
foreach(role handler guard local_unwind notify)
    list(APPEND NR2003_CONFIG_BOUND_OBJECTS "${NR2003_CONFIG_BOUND_DIRECTORY}/seh/${role}.obj")
endforeach()
set(NR2003_CONFIG_FLOAT_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/menus/config_application.cpp")
set(NR2003_CONFIG_FLOAT_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/config_float_initializer.obj")
set(NR2003_CONFIG_FLOAT_IR "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/config_float_initializer.ll")
add_custom_command(OUTPUT "${NR2003_CONFIG_FLOAT_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
        -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
        -fomit-frame-pointer -ffunction-sections -fno-stack-protector
        -mlong-double-80 -mno-sse -mno-sse2 -mfpmath=387
        -fno-fast-math -ffp-contract=off -frounding-math -ffp-exception-behavior=strict
        -DNR2003_CONFIG_FLOAT_INITIALIZER_ONLY=1
        -O2 "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
        "$<$<CONFIG:Debug>:-g;-gcodeview>"
        -MMD -MF "${NR2003_CONFIG_FLOAT_OBJECT}.d"
        -S -emit-llvm "${NR2003_CONFIG_FLOAT_SOURCE}" -o "${NR2003_CONFIG_FLOAT_IR}"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -O2 -fno-addrsig
        -c "${NR2003_CONFIG_FLOAT_IR}" -o "${NR2003_CONFIG_FLOAT_OBJECT}"
    DEPENDS "${NR2003_CONFIG_FLOAT_SOURCE}" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_CONFIG_FLOAT_OBJECT}.d"
    BYPRODUCTS "${NR2003_CONFIG_FLOAT_IR}"
    COMMAND_EXPAND_LISTS VERBATIM)
set(NR2003_CONFIG_HEAP_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/config/$<CONFIG>/config_heap_resize.obj")
set(NR2003_CONFIG_HEAP_IR "${CMAKE_CURRENT_BINARY_DIR}/config/$<CONFIG>/config_heap_resize.ll")
add_custom_command(OUTPUT "${NR2003_CONFIG_HEAP_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/config/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
        -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
        -fomit-frame-pointer -ffunction-sections -fno-stack-protector
        -mno-sse -mno-sse2 -DNR2003_CONFIG_HEAP_RESIZE_ONLY=1
        -O2 "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
        "$<$<CONFIG:Debug>:-g;-gcodeview>"
        -MMD -MF "${NR2003_CONFIG_HEAP_OBJECT}.d"
        -S -emit-llvm "${NR2003_CONFIG_FLOAT_SOURCE}" -o "${NR2003_CONFIG_HEAP_IR}"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -O2 -fno-addrsig
        -c "${NR2003_CONFIG_HEAP_IR}" -o "${NR2003_CONFIG_HEAP_OBJECT}"
    DEPENDS "${NR2003_CONFIG_FLOAT_SOURCE}" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_CONFIG_HEAP_OBJECT}.d"
    BYPRODUCTS "${NR2003_CONFIG_HEAP_IR}"
    COMMAND_EXPAND_LISTS VERBATIM)
set(NR2003_CONFIG_STRICT_OBJECTS)
foreach(unit config_descriptor_math config_native_exports config_float_startup)
    set(object "${CMAKE_CURRENT_BINARY_DIR}/config/$<CONFIG>/${unit}.obj")
    list(APPEND NR2003_CONFIG_STRICT_OBJECTS "${object}")
    add_custom_command(OUTPUT "${object}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/config/$<CONFIG>"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
            -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig -ffunction-sections
            -DNR2003_EXTENDED_X87=1 -DWIN32_LEAN_AND_MEAN -DWIN32=1 -D_MT -D_DLL
            -mlong-double-80 -mno-sse -mno-sse2 -mfpmath=387
            -fno-fast-math -ffp-contract=off -frounding-math -ffp-exception-behavior=strict
            -O2 "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
            "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
            "$<$<CONFIG:Debug>:-g;-gcodeview>"
        -MMD -MF "${object}.d"
        -c "${CMAKE_CURRENT_SOURCE_DIR}/src/menus/${unit}.cpp"
        -o "${object}"
        DEPENDS "src/menus/${unit}.cpp" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
        DEPFILE "${object}.d"
        COMMAND_EXPAND_LISTS VERBATIM)
endforeach()
add_custom_command(OUTPUT ${NR2003_CONFIG_BOUND_OBJECTS}
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-main-entry.py"
        --module config --object "$<TARGET_OBJECTS:nr2003_config_entry_source>"
        --provider-object "$<TARGET_OBJECTS:nr2003_config_source>"
        --helper-objects "$<TARGET_OBJECTS:nr2003_config_seh_source>"
        --objcopy "${NR2003_COFF_COPY}" --output "${NR2003_CONFIG_ENTRY_OBJECT}"
    DEPENDS nr2003_config_source nr2003_config_entry_source nr2003_config_seh_source
        "$<TARGET_OBJECTS:nr2003_config_source>" "$<TARGET_OBJECTS:nr2003_config_entry_source>"
        "$<TARGET_OBJECTS:nr2003_config_seh_source>" tools/make-main-entry.py
        "${NR2003_COFF_COPY}" "${CMAKE_CURRENT_LIST_FILE}"
    BYPRODUCTS "${NR2003_CONFIG_BOUND_DIRECTORY}/config-entry.abi.obj"
        "${NR2003_CONFIG_BOUND_DIRECTORY}/config-entry.binding.json"
        "${NR2003_CONFIG_BOUND_DIRECTORY}/module.binding.json"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    COMMAND_EXPAND_LISTS
    VERBATIM)
set(NR2003_CONFIG_DATA_OBJECT "${NR2003_CONFIG_BOUND_DIRECTORY}/config-image-data.views.obj")
set(NR2003_CONFIG_DATA_VIEWS "${CMAKE_CURRENT_SOURCE_DIR}/tools/config-data-views.json")
add_custom_command(OUTPUT "${NR2003_CONFIG_DATA_OBJECT}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-config-data.py"
        --compiler "${CMAKE_CXX_COMPILER}" --views "${NR2003_CONFIG_DATA_VIEWS}"
        --output "${NR2003_CONFIG_DATA_OBJECT}"
    DEPENDS src/menus/config_image_data.cpp src/menus/config_descriptors.inc
        tools/make-config-data.py tools/publish-coff-views.py
        "${NR2003_CONFIG_DATA_VIEWS}" "${CMAKE_CXX_COMPILER}"
        "NR_stock/Papyrus/NASCAR Racing 2003 Season/config.exe"
    BYPRODUCTS "${NR2003_CONFIG_BOUND_DIRECTORY}/config-image-data.views.recipe.json"
        "${NR2003_CONFIG_BOUND_DIRECTORY}/config-image-data.views.layout.json"
        "${NR2003_CONFIG_BOUND_DIRECTORY}/config-image-data.views.obj.views.json"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    VERBATIM)
add_custom_target(nr2003_config_recovered_objects
    DEPENDS ${NR2003_CONFIG_BOUND_OBJECTS} "${NR2003_CONFIG_DATA_OBJECT}"
        "${NR2003_CONFIG_SECTION_DATA_OBJECT}" "${NR2003_CONFIG_FLOAT_OBJECT}"
        "${NR2003_CONFIG_HEAP_OBJECT}" ${NR2003_CONFIG_STRICT_OBJECTS})
add_dependencies(nr2003_config_recovered_objects
    nr2003_config_descriptor_source nr2003_config_crt_data_source nr2003_config_float_engine)

set(NR2003_CONFIG_RESOURCES "${CMAKE_CURRENT_SOURCE_DIR}/.local/config-build/config.res")
add_custom_command(OUTPUT "${NR2003_CONFIG_RESOURCES}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-component-resources.py"
        "${CMAKE_CURRENT_SOURCE_DIR}/NR_stock/Papyrus/NASCAR Racing 2003 Season/config.exe"
        "${NR2003_CONFIG_RESOURCES}"
    DEPENDS tools/make-component-resources.py
        "NR_stock/Papyrus/NASCAR Racing 2003 Season/config.exe"
    BYPRODUCTS "${NR2003_CONFIG_RESOURCES}.json"
    VERBATIM)
add_custom_target(nr2003_config_resources DEPENDS "${NR2003_CONFIG_RESOURCES}")

set(NR2003_CONFIG_LINK_OBJECTS ${NR2003_CONFIG_BOUND_OBJECTS} ${NR2003_CONFIG_STRICT_OBJECTS}
    "${NR2003_CONFIG_DATA_OBJECT}" "${NR2003_CONFIG_SECTION_DATA_OBJECT}"
    "${NR2003_CONFIG_FLOAT_OBJECT}" "${NR2003_CONFIG_HEAP_OBJECT}")
set_source_files_properties(${NR2003_CONFIG_LINK_OBJECTS} PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
add_executable(nr2003_config WIN32
    ${NR2003_CONFIG_LINK_OBJECTS}
    $<TARGET_OBJECTS:nr2003_config_source>
    $<TARGET_OBJECTS:nr2003_config_crt_data_source>
    $<TARGET_OBJECTS:nr2003_config_descriptor_source>
    $<TARGET_OBJECTS:nr2003_config_float_engine>
    src/menus/config_exports.def)
add_dependencies(nr2003_config nr2003_config_recovered_objects
    nr2003_config_resources msvcrt_legacy_imports rts rts_named_imports)
target_link_options(nr2003_config PRIVATE
    "/ENTRY:?config_process_entry_00424e82@@YAXXZ"
    "/DEF:${CMAKE_CURRENT_SOURCE_DIR}/src/menus/config_exports.def"
    /MANIFEST:NO /INCREMENTAL:NO)
target_link_libraries(nr2003_config PRIVATE "${NR2003_RTS_IMPORTS}"
    "${CMAKE_CURRENT_BINARY_DIR}/msvcrt_legacy.lib"
    "${NR2003_CONFIG_RESOURCES}"
    kernel32 user32 gdi32 version comctl32
    "ucrt$<$<CONFIG:Debug>:d>" "vcruntime$<$<CONFIG:Debug>:d>")
set_target_properties(nr2003_config PROPERTIES
    OUTPUT_NAME config LINKER_LANGUAGE CXX
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    ARCHIVE_OUTPUT_DIRECTORY "${NR2003_CONFIG_BOUND_DIRECTORY}"
    PDB_OUTPUT_DIRECTORY "${NR2003_CONFIG_BOUND_DIRECTORY}")

set(NR2003_X87_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/session_engine_polynomial_005a3be0.obj")
add_custom_command(OUTPUT "${NR2003_X87_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
        -DNR2003_EXTENDED_X87=1 -mlong-double-80 -fno-fast-math -ffp-contract=off
        -fno-omit-frame-pointer -mno-sse -mfpmath=387 -fno-addrsig -O2
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>" -Wall -Wextra -Werror
        -c "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_session_response.cpp"
        -o "${NR2003_X87_OBJECT}"
    DEPENDS src/core/game_server_session_response.cpp
    VERBATIM)
set_source_files_properties("${NR2003_X87_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_X87_OBJECT}")
set(NR2003_UNIFORM_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/random_uniform_extended.obj")
add_custom_command(OUTPUT "${NR2003_UNIFORM_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
        -DNR2003_EXTENDED_X87=1 -mlong-double-80 -fno-fast-math -ffp-contract=off
        -fno-omit-frame-pointer -mno-sse -mfpmath=387 -fno-addrsig -O2
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>" -Wall -Wextra -Werror
        -c "${CMAKE_CURRENT_SOURCE_DIR}/src/core/random_uniform.cpp"
        -o "${NR2003_UNIFORM_OBJECT}"
    DEPENDS src/core/random_uniform.cpp
    VERBATIM)
set_source_files_properties("${NR2003_UNIFORM_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_UNIFORM_OBJECT}")
foreach(part IN ITEMS random control_services)
    set(source "src/graphics/rendserv_${part}.cpp")
    set(object "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/rendserv_${part}.obj")
    add_custom_command(OUTPUT "${object}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
            -DNR2003_EXTENDED_X87=1 -mlong-double-80 -fno-fast-math -ffp-contract=off
            -frounding-math -ffp-exception-behavior=strict
            -mno-sse -mfpmath=387 -fno-addrsig -O2
            "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>" -Wall -Wextra -Werror
            -MMD -MF "${object}.d"
            -c "${CMAKE_CURRENT_SOURCE_DIR}/${source}" -o "${object}"
        DEPENDS "${source}"
        DEPFILE "${object}.d"
        VERBATIM)
    set_source_files_properties("${object}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    list(APPEND NR2003_RENDSERV_X87_OBJECTS "${object}")
endforeach()
set(NR2003_VEHICLE_STATE_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/vehicle_state_extended.obj")
add_custom_command(OUTPUT "${NR2003_VEHICLE_STATE_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
        -DNR2003_EXTENDED_X87=1 -DWIN32=1 -mlong-double-80 -fno-fast-math -ffp-contract=off
        -fno-omit-frame-pointer -mno-sse -mfpmath=387 -fno-addrsig -O2
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>" -Wall -Wextra -Werror
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
        -MMD -MF "${NR2003_VEHICLE_STATE_OBJECT}.d"
        -c "${CMAKE_CURRENT_SOURCE_DIR}/src/core/vehicle_state_extended.cpp"
        -o "${NR2003_VEHICLE_STATE_OBJECT}"
    DEPENDS src/core/vehicle_state_extended.cpp src/core/vehicle_state_startup.h src/core/x87_trig.h
    DEPFILE "${NR2003_VEHICLE_STATE_OBJECT}.d"
    VERBATIM)
set_source_files_properties("${NR2003_VEHICLE_STATE_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_VEHICLE_STATE_OBJECT}")
foreach(recording_unit IN ITEMS recording_playback recording_replay_effects)
    set(recording_source "${CMAKE_CURRENT_SOURCE_DIR}/src/network/${recording_unit}.cpp")
    set(recording_headers "${CMAKE_CURRENT_SOURCE_DIR}/src/network/${recording_unit}.h")
    if(recording_unit STREQUAL "recording_playback")
        list(APPEND recording_headers
            "${CMAKE_CURRENT_SOURCE_DIR}/src/network/driving_view_configuration.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/network/replay_observer_shared.h")
    endif()
    set(recording_object "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/${recording_unit}_extended.obj")
    add_custom_command(OUTPUT "${recording_object}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -fasm-blocks
            -DNR2003_EXTENDED_X87=1 -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX
            -mlong-double-80 -fno-fast-math -ffp-contract=off
            -frounding-math -ffp-exception-behavior=strict
            -fno-omit-frame-pointer -msse2 -mfpmath=sse -fno-addrsig -O2
            "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>" -Wall -Wextra -Werror
            "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
            -MMD -MF "${recording_object}.d"
            -c "${recording_source}" -o "${recording_object}"
        DEPENDS "${recording_source}" ${recording_headers}
        DEPFILE "${recording_object}.d"
        VERBATIM)
    set_source_files_properties("${recording_object}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    target_sources(nr2003_recovered PRIVATE "${recording_object}")
endforeach()
set(NR2003_RECORDING_LIFECYCLE_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/recording_lifecycle_extended.obj")
add_custom_command(OUTPUT "${NR2003_RECORDING_LIFECYCLE_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
        -DNR2003_EXTENDED_X87=1 -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX
        -mlong-double-80 -fno-fast-math -ffp-contract=off
        -frounding-math -ffp-exception-behavior=strict
        -fno-omit-frame-pointer -msse2 -mfpmath=sse -fno-addrsig -O2
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>" -Wall -Wextra -Werror
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
        -MMD -MF "${NR2003_RECORDING_LIFECYCLE_OBJECT}.d"
        -c "${CMAKE_CURRENT_SOURCE_DIR}/src/network/recording_lifecycle.cpp"
        -o "${NR2003_RECORDING_LIFECYCLE_OBJECT}"
    DEPENDS src/network/recording_lifecycle.cpp "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_RECORDING_LIFECYCLE_OBJECT}.d"
    VERBATIM)
set_source_files_properties("${NR2003_RECORDING_LIFECYCLE_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_RECORDING_LIFECYCLE_OBJECT}")
set_property(TARGET nr2003_recovered PROPERTY INTERPROCEDURAL_OPTIMIZATION FALSE)
set(NR2003_GRAPHICS_X87_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/ogl_material_draw_extended.obj")
add_custom_command(OUTPUT "${NR2003_GRAPHICS_X87_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
        -DNR2003_EXTENDED_X87=1 -mlong-double-80 -fno-fast-math -ffp-contract=off
        -fno-omit-frame-pointer -mno-sse -mfpmath=387 -fno-addrsig -O2
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>" -Wall -Wextra -Werror
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
        -MMD -MF "${NR2003_GRAPHICS_X87_OBJECT}.d"
        -c "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/ogl_material_draw_extended.cpp"
        -o "${NR2003_GRAPHICS_X87_OBJECT}"
    DEPENDS src/graphics/ogl_material_draw_extended.cpp src/graphics/ogl_material_draw.h
    DEPFILE "${NR2003_GRAPHICS_X87_OBJECT}.d"
    VERBATIM)
set_source_files_properties("${NR2003_GRAPHICS_X87_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_GRAPHICS_X87_OBJECT}")
set(NR2003_MAIN_MODEL_X87_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/main_model_render_state_x87.obj")
add_custom_command(OUTPUT "${NR2003_MAIN_MODEL_X87_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
        -DNR2003_EXTENDED_X87=1 -mlong-double-80 -fno-fast-math -ffp-contract=off
        -fno-omit-frame-pointer -mno-sse -mfpmath=387 -fno-addrsig -O2
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>" -Wall -Wextra -Werror
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
        -MMD -MF "${NR2003_MAIN_MODEL_X87_OBJECT}.d"
        -c "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/main_model_render_state.cpp"
        -o "${NR2003_MAIN_MODEL_X87_OBJECT}"
    DEPENDS src/graphics/main_model_render_state.cpp src/graphics/main_model_render_update.h
    DEPFILE "${NR2003_MAIN_MODEL_X87_OBJECT}.d"
    VERBATIM)
set_source_files_properties("${NR2003_MAIN_MODEL_X87_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_MAIN_MODEL_X87_OBJECT}")
set(NR2003_PHYSICS_X87_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/damage_extended.obj")
add_custom_command(OUTPUT "${NR2003_PHYSICS_X87_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
        -DNR2003_EXTENDED_X87=1 -mlong-double-80 -fno-fast-math -ffp-contract=off
        -fno-omit-frame-pointer -mno-sse -mfpmath=387 -fno-addrsig -O2
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>" -Wall -Wextra -Werror
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
        -MMD -MF "${NR2003_PHYSICS_X87_OBJECT}.d"
        -c "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/damage_extended.cpp"
        -o "${NR2003_PHYSICS_X87_OBJECT}"
    DEPENDS src/physics/damage_extended.cpp src/physics/damage_classification.h
        src/physics/mechanical_drag.h src/physics/model_damage_totals.h src/physics/damage_update.h
        src/physics/coefficient_table.h src/physics/tire_condition.h src/physics/suspension_condition.h
    DEPFILE "${NR2003_PHYSICS_X87_OBJECT}.d"
    VERBATIM)
set_source_files_properties("${NR2003_PHYSICS_X87_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)

target_sources(nr2003_recovered PRIVATE "${NR2003_PHYSICS_X87_OBJECT}")

set(bink_stock "${CMAKE_CURRENT_SOURCE_DIR}/NR_stock/Papyrus/NASCAR Racing 2003 Season/binkw32.dll")
set(bink_asset_dir "${CMAKE_CURRENT_SOURCE_DIR}/.local/bink-build")
set(bink_logo "${bink_asset_dir}/bink_logo_bytes.inc")
add_custom_command(OUTPUT "${bink_logo}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-embedded-image.py"
        "${bink_stock}" "${bink_logo}"
    DEPENDS tools/make-embedded-image.py "${bink_stock}"
    VERBATIM)
add_custom_target(bink_logo_asset DEPENDS "${bink_logo}")
add_dependencies(nr2003_recovered bink_logo_asset)
foreach(NR2003_EXTENDED_UNIT IN ITEMS session_model_type_predicate track_material_force_extended
        track_material_extended server_track_material_extended
        server_material_force server_session_collision_reaction
        main_session_collision_contacts main_session_collision_reaction
        short_model_auxiliary short_model_packet_state short_model_packet_fields short_model_unpack
        track_frame track_velocity track_path_geometry_model track_path_geometry_interpolate game_server_track_reset_descriptor
        server_game_server_track_reset_descriptor
        server_track_path_geometry_model server_track_path_geometry_interpolate
        track_path_geometry_response server_track_path_geometry_response
        track_path_geometry_spline server_track_path_geometry_spline
        track_path_geometry_solve server_track_path_geometry_solve track_material_grip
        track_material_profile_load server_track_material_profile_load
        track_path_geometry_derive server_track_path_geometry_derive
        track_path_geometry_primary server_track_path_geometry_primary
        track_profile_math
        server_track_position
        game_server_frame_quaternion
        model_track_attenuation server_model_track_attenuation
        model_sound_contribution server_model_sound_contribution
        model_render_coefficients server_model_render_coefficients
        model_render_particle_event server_model_render_particle_event
        model_bank_control server_model_bank_control model_bank_build server_model_bank_build
        model_bank_foreground server_model_bank_foreground
        model_render_draw server_model_render_draw
        recording_model_packets recording_frame_events recording_grid_time recording_results
        recording_race_results server_recording_race_results ogl_noise_finish
        model_auxiliary_math model_auxiliary_advance server_model_auxiliary_advance
        car_sample_integration
        ogl_renderer_frame_projection ogl_orthographic_interface ogl_scene_child_interfaces ogl_scene_shared_object
        ogl_track_mesh_math ogl_track_section_builder ogl_track_section_curves ogl_track_overlay_builder
        ogl_texture_budget ogl_texture_convert_colors ogl_texture_pressure ogl_first_context_math ogl_first_context_state
        ogl_depth_atlas_endpoints ogl_depth_atlas_vertices ogl_scene_depth_trees ogl_plain_vertex_factory ogl_progressive_patches
        ogl_group_descriptor ogl_tso_reference_descriptor ogl_lod_descriptor ogl_self_lighting_descriptor
        ogl_state_switch_descriptor ogl_transform_descriptors
        ogl_billboard_descriptor ogl_portal_descriptor ogl_track_detail_descriptor ogl_scene_frame_passes
        ogl_track_descriptor ogl_track_segment_stitch ogl_segment_descriptor
        ogl_scene_instance_lighting ogl_scene_instance_draw ogl_scene_object_queue
        ogl_scene_resource_tables ogl_scene_screen_overlay ogl_scene_shadow_sampler ogl_scene_mark_pool
        ogl_spanning_vertex_factory ogl_morph_vertex_factory ogl_region_morph_vertex_factory
        dxg_random dxg_renderer_clock dxg_renderer_color_math dxg_crt_power dxg_cpp_initializers dxg_scene_scope dxg_adapter_modes
        dxg_frame_startup_table dxg_cpp_startup_trees dxg_scene_flare_draw dxg_texture_record_load platform_input_sample
        discovery_configuration server_communication server_context_protocol server_context_lifecycle
        context_protocol_receive session_start
        session_result_named_startup server_named_results_startup
        context_status_ratio server_context_status_ratio
        game_telemetry_race_updates server_game_telemetry_race_updates
        server_race_statistics
        game_server_view_selection_update server_game_server_view_selection_update
        server_game_server_session_configure
        game_background_phase_publish server_game_background_phase_publish
        renderer_texture_image_surfaces server_renderer_texture_image_surfaces
        renderer_texture_archive server_renderer_texture_archive
        server_renderer_clone_objects
        game_session_stage_tables server_game_session_stage_tables
        game_session_stage_callbacks server_game_session_stage_callbacks
        game_setup_parameters server_game_setup_parameters
        dxg_light_descriptors dxg_scene_record_draw dxg_renderer_methods dxg_immediate_batches dxg_renderer_resource_views
        dxg_portal_draw dxg_bitmap_resample dxg_filtered_mips dxg_descriptor_registry
        dxg_segment_descriptor dxg_region_morph_vertex_factory dxg_spanning_vertex_factory dxg_track_descriptor
        dxg_track_scene_strips dxg_scene_item_draw dxg_scene_target_draw dxg_scene_bump_vertices
        dxg_shadow_records dxg_shadow_tile
        dxg_track_mesh dxg_track_section_builder dxg_track_overlay_builder
        dxg_track_section_samples dxg_track_overlay_samples
        wave_voice_scale window_input_projection interface_flags main_flag_initializer server_startup_flags
        server_flag_clock_rules server_flag_visit_rules
        main_remaining_rules server_track_rule_reset
        server_track_rule_lane_selection server_track_rule_lane_tick server_track_rule_lane_restore
        server_track_rule_tick server_track_rule_field server_track_rule_mode server_track_rule_finalize
        server_vehicle_state_garage server_vehicle_state_race_pit server_vehicle_state_pacing
        main_vehicle_state_race_pit
        bink_audio_payload bink_audio_transform
        wave_compressed_voice_playback wave_compressed_voice_metrics wave_voice_stereo_22050_16_playback
        main_cpp_initializers server_cpp_initializers server_coefficient_table bink_component_entry bink_track random_normal server_random
        main_setup_calibration_startup server_setup_calibration_startup
        main_hud_startup server_hud_startup
        main_race_neighbor_startup
        race_crash_state server_race_crash_state
        main_vehicle_state_stop
        track_coordinates server_track_frame server_track_coordinates track_surface server_track_surface
        track_frame_angles server_track_frame_angles
        track_initialize server_track_initialize track_segment_build server_track_segment_build
        track_links server_track_links track_surface_allocate server_track_surface_allocate
        track_surface_values server_track_surface_values track_surface_subdivide server_track_surface_subdivide
        track_surface_midpoint server_track_surface_midpoint track_surface_random server_track_surface_random
        track_surface_populate server_track_surface_populate
        track_link_math track_bounds track_edge_planes
        track_polynomial_fields track_boundary_fields track_edge_fields track_curve
        game_server_track_dependencies server_game_server_track_dependencies
        game_server_track_initialize game_server_track_begin game_server_track_average
        game_server_track_reset server_game_server_track_reset
        game_server_track_reset_mode server_game_server_track_reset_mode
        game_server_track_reset_smooth server_game_server_track_reset_smooth
        game_server_track_reset_coordinates server_game_server_track_reset_coordinates
        game_server_track_reset_packet server_game_server_track_reset_packet
        server_game_server_track_extended_packet
        game_server_track_reset_builders server_game_server_track_reset_builders
        game_server_track_reset_quantize server_game_server_track_reset_quantize
        game_server_track_reset_predicate server_game_server_track_reset_predicate
        server_game_server_track_controller
        server_model_render_state
        model_render_transform server_model_render_transform
        model_render_update server_model_render_update
        model_render_edges server_model_render_edges
        model_packet_write server_model_packet_write
        bank_refresh server_bank_refresh
        track_wrap server_track_wrap track_convert_linked server_track_convert_linked
        track_convert server_track_convert
        track_convert_search server_track_convert_search
        category_coefficients coefficient_loader server_coefficient_loader
        server_season_startup server_startup_audio_banks server_crt_power
        server_race_session_select server_race_start_reset
        server_damage_extended server_damage_condition_input server_recording)
    set(NR2003_EXTENDED_DEBUG_OPT 0)
    if(NR2003_EXTENDED_UNIT STREQUAL "session_model_type_predicate")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/session_model_type_tree.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/session_model_type_tree.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_SESSION_TYPE_PREDICATE_X87=1)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "platform_input_sample")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/platform_input_sample.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/platform_input.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "discovery_configuration")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/network/discovery_configuration.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/network/discovery_configuration.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_communication|server_context_protocol|server_context_lifecycle|context_protocol_receive)$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/network/${NR2003_EXTENDED_UNIT}.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/network/context_protocol_internal.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
        if(NR2003_EXTENDED_UNIT MATCHES "^server_context_")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_FOREGROUND=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?context_status_ratio$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/network/context_status_ratio.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/network/context_status_ratio.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_context_status_ratio")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_FOREGROUND=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT STREQUAL "server_race_statistics")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/server_race_statistics.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_integer.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "server_game_server_session_configure")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_session_configure.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_session_configure.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1 -DNR2003_SERVER_FOREGROUND=1)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "session_result_named_startup")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/session_result_named_startup.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/network/session_result_native_construction.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "server_named_results_startup")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/server_named_results_startup.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/server_flag_rule_common.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "server_game_server_track_controller")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_controller.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_trig.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1 -DNR2003_SERVER_TRACK_CONTROLLER=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?track_(initialize|segment_build|links|surface_allocate|link_math|polynomial_fields|boundary_fields|edge_fields|curve|bounds|edge_planes)$")
        string(REGEX REPLACE "^server_" "" NR2003_TRACK_LOAD_SOURCE "${NR2003_EXTENDED_UNIT}")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/${NR2003_TRACK_LOAD_SOURCE}.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_initialization.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        if(NR2003_EXTENDED_UNIT MATCHES "^server_")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_TRACK_INITIALIZE=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?track_surface_(values|subdivide|midpoint|random|populate)$")
        string(REGEX REPLACE "^server_" "" NR2003_SURFACE_SAMPLE_SOURCE "${NR2003_EXTENDED_UNIT}")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/${NR2003_SURFACE_SAMPLE_SOURCE}.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_surface_population.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        if(NR2003_EXTENDED_UNIT MATCHES "^server_")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_SURFACE_POPULATION=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?game_server_track_reset(_mode|_smooth|_coordinates|_packet|_builders|_quantize|_predicate)?$"
            OR NR2003_EXTENDED_UNIT STREQUAL "server_game_server_track_extended_packet")
        string(REGEX REPLACE "^server_" "" NR2003_RESET_SOURCE "${NR2003_EXTENDED_UNIT}")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/${NR2003_RESET_SOURCE}.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_trig.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        if(NR2003_EXTENDED_UNIT MATCHES "^server_")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_TRACK_RESET=1)
        endif()
        if(NR2003_EXTENDED_UNIT MATCHES "_coordinates$")
            list(APPEND NR2003_EXTENDED_HEADER
                "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_initialize.h"
                "${CMAKE_CURRENT_SOURCE_DIR}/src/core/session_model_geometry.h"
                "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/coefficient_table.h"
                "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_coordinates.h")
        endif()
        if(NR2003_EXTENDED_UNIT STREQUAL "server_game_server_track_extended_packet")
            list(APPEND NR2003_EXTENDED_HEADER
                "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_extended.h"
                "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_integer.h"
                "${CMAKE_CURRENT_SOURCE_DIR}/src/network/server_context_protocol.h")
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?game_(server_view_selection_update|background_phase_publish|server_track_dependencies|server_track_initialize|server_track_begin|server_track_average)$")
        string(REGEX REPLACE "^server_" "" NR2003_PHASE_SOURCE "${NR2003_EXTENDED_UNIT}")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/${NR2003_PHASE_SOURCE}.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_integer.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        if(NR2003_EXTENDED_UNIT MATCHES "^server_")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_FOREGROUND=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?(renderer_texture_(image_surfaces|archive)|renderer_clone_objects)$")
        string(REGEX REPLACE "^server_" "" NR2003_TEXTURE_SOURCE "${NR2003_EXTENDED_UNIT}")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/${NR2003_TEXTURE_SOURCE}.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_trig.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        if(NR2003_EXTENDED_UNIT MATCHES "^server_")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_FOREGROUND=1)
        endif()
        if(NR2003_EXTENDED_UNIT STREQUAL "server_renderer_clone_objects")
            list(APPEND NR2003_EXTENDED_HEADER
                "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/renderer_clone_methods.h")
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?game_session_stage_(tables|callbacks)$")
        if(NR2003_EXTENDED_UNIT MATCHES "_callbacks$")
            set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_session_stage.cpp")
            set(NR2003_EXTENDED_HEADER)
        else()
            set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_session_stage_tables.cpp")
            set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/race_crash_providers.h")
        endif()
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        if(NR2003_EXTENDED_UNIT MATCHES "^server_")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_BUILD_SERVER_INITIALIZERS=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?game_(telemetry_race_updates|setup_parameters)$")
        string(REGEX REPLACE "^server_" "" NR2003_GAME_SOURCE "${NR2003_EXTENDED_UNIT}")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/${NR2003_GAME_SOURCE}.cpp")
        set(NR2003_EXTENDED_HEADER
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_background.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_integer.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
        if(NR2003_EXTENDED_UNIT MATCHES "^server_")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_FOREGROUND=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT STREQUAL "session_start")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/network/session_start.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_integer.h")
        set(NR2003_EXTENDED_DEBUG_OPT 2)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "short_model_auxiliary" OR
            NR2003_EXTENDED_UNIT STREQUAL "short_model_packet_state" OR
            NR2003_EXTENDED_UNIT STREQUAL "short_model_packet_fields" OR
            NR2003_EXTENDED_UNIT STREQUAL "short_model_unpack")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/${NR2003_EXTENDED_UNIT}.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/short_model_decode.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?track_frame$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_frame.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_frame.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_track_frame")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_TRACK_FRAME=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?track_path_geometry_spline$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_path_geometry_spline.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_path_geometry.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
        if(NR2003_EXTENDED_UNIT MATCHES "^server_")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_FOREGROUND=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?track_frame_angles$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/track_frame_angles.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_extended.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_track_frame_angles")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_FRAME_ANGLES=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT STREQUAL "server_model_render_state")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/main_model_render_state.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/main_model_render_update.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1 -DNR2003_SERVER_MODEL_RENDER_STATE=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?model_render_transform$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/main_model_render_transform.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/main_model_render_transform.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_model_render_transform")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_MODEL_RENDER_TRANSFORM=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?model_render_update$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/main_model_render_update.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/main_model_render_update.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_model_render_update")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_MODEL_RENDER_UPDATE=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?model_render_edges$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/main_model_render_edges.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/main_model_render_quad_queue.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -fasm-blocks -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_model_render_edges")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_FOREGROUND=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?(model_packet_write|bank_refresh)$")
        string(REGEX REPLACE "^server_" "" NR2003_MODEL_PACKET_SOURCE "${NR2003_EXTENDED_UNIT}")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_${NR2003_MODEL_PACKET_SOURCE}.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_model_updates.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
        if(NR2003_EXTENDED_UNIT MATCHES "^server_")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_FOREGROUND=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?track_coordinates$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_coordinates.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_coordinates.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_track_coordinates")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_TRACK_COORDINATES=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?track_wrap$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_wrap.cpp")
        set(NR2003_EXTENDED_HEADER
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_wrap.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_trig.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/crt_binary_dispatch.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_vector_normalize.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_initialization.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_coordinates.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_track_wrap")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_TRACK_WRAP=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?track_convert$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_convert.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_convert.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_track_convert")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_TRACK_CONVERT=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?track_convert_search$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_convert_search.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_convert.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_track_convert_search")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_TRACK_SEARCH=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?track_convert_linked$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_convert_linked.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_convert.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_track_convert_linked")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_LINKED_TRACK_SURFACE=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?track_surface$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_surface.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_coordinates.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_track_surface")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_TRACK_SURFACE=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT STREQUAL "category_coefficients")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/category_coefficients.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/profile_dependencies.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?coefficient_loader$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/coefficient_loader.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/coefficient_loader.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_coefficient_loader")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_FOREGROUND=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT STREQUAL "server_season_startup")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/server_season_startup.cpp")
        set(NR2003_EXTENDED_HEADER
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/server_season_startup.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/profile_single_value_exports.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/profile_cstring_exports.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "server_startup_audio_banks")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/menus/server_startup_audio_banks.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/menus/sound_curves.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "server_crt_power")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/dxg_crt_power.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_trig.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1 -DNR2003_SERVER_CRT_POWER=1)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "track_velocity" OR NR2003_EXTENDED_UNIT STREQUAL "server_track_position")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_velocity.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_initialize.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_track_position")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_FRAME_POSITION=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT STREQUAL "game_server_frame_quaternion")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_frame_quaternion.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_frame_decode.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?track_path_geometry_(model|interpolate|response|solve|derive|primary)$")
        string(REGEX REPLACE "^server_" "" NR2003_TRACK_PATH_SOURCE "${NR2003_EXTENDED_UNIT}")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/${NR2003_TRACK_PATH_SOURCE}.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_path_geometry_dependencies.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        if(NR2003_EXTENDED_UNIT MATCHES "^server_")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_FOREGROUND=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT STREQUAL "track_material_grip")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_material_grip.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_material_profile.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?track_material_profile_load$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_material_profile_load.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_material_profile.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
        if(NR2003_EXTENDED_UNIT MATCHES "^server_")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_FOREGROUND=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?game_server_track_reset_descriptor$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_reset_descriptor.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_reset_startup.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
        if(NR2003_EXTENDED_UNIT MATCHES "^server_")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_FOREGROUND=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT STREQUAL "recording_model_packets" OR
            NR2003_EXTENDED_UNIT STREQUAL "recording_frame_events" OR
            NR2003_EXTENDED_UNIT STREQUAL "recording_grid_time" OR
            NR2003_EXTENDED_UNIT MATCHES "^recording_(race_)?results$" OR
            NR2003_EXTENDED_UNIT STREQUAL "server_recording_race_results")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/network/${NR2003_EXTENDED_UNIT}.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/network/recording_playback_reset.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
        if(NR2003_EXTENDED_UNIT MATCHES "^(server_)?recording_race_results$")
            list(APPEND NR2003_EXTENDED_HEADER
                "${CMAKE_CURRENT_SOURCE_DIR}/src/network/recording_results.h"
                "${CMAKE_CURRENT_SOURCE_DIR}/src/network/recording_grid_internal.h"
                "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/model_wear.h")
        endif()
        if(NR2003_EXTENDED_UNIT STREQUAL "server_recording_race_results")
            set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/network/recording_race_results.cpp")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_RECORDING_RANK=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_vehicle_state_(garage|race_pit|pacing)|main_vehicle_state_race_pit)$")
        if(NR2003_EXTENDED_UNIT STREQUAL "main_vehicle_state_race_pit")
            set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/server_vehicle_state_race_pit.cpp")
        else()
            set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/${NR2003_EXTENDED_UNIT}.cpp")
        endif()
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_integer.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_trig.h")
        if(NR2003_EXTENDED_UNIT STREQUAL "server_vehicle_state_garage")
            list(APPEND NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/pit_stall_entry.h")
        endif()
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        if(NR2003_EXTENDED_UNIT STREQUAL "main_vehicle_state_race_pit")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_MAIN_VEHICLE_STATE_RACE_PIT=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT STREQUAL "model_auxiliary_math")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/network/${NR2003_EXTENDED_UNIT}.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/network/model_auxiliary_math.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?model_auxiliary_advance$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/network/model_auxiliary_advance.cpp")
        set(NR2003_EXTENDED_HEADER
            "${CMAKE_CURRENT_SOURCE_DIR}/src/network/model_auxiliary_math.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/race_crash_providers.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_model_auxiliary_advance")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_AUXILIARY=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT STREQUAL "car_sample_integration")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/car_sample_integration.cpp")
        set(NR2003_EXTENDED_HEADER
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/embedded_car_interface.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_frame_decode.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/menus/audio_backend_dispatch.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/network/model_auxiliary_math.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "ogl_noise_finish")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/ogl_noise_overlay.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/ogl_noise_overlay_internal.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_OGL_NOISE_FINISH_ONLY=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
    elseif(NR2003_EXTENDED_UNIT MATCHES "^dxg_(adapter_modes|cpp_startup_trees|renderer_methods|immediate_batches|renderer_resource_views|portal_draw|descriptor_registry|segment_descriptor|(region_morph|spanning)_vertex_factory|track_(descriptor|scene_strips|mesh|(section|overlay)_(builder|samples))|scene_(item_draw|target_draw|bump_vertices)|shadow_(records|tile))$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/${NR2003_EXTENDED_UNIT}.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/dxg_renderer_dispatch.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing)
        if(NOT NR2003_EXTENDED_UNIT MATCHES "^dxg_(adapter_modes|cpp_startup_trees)$")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^dxg_(frame_startup_table|light_descriptors|scene_(flare_draw|record_draw))$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/${NR2003_EXTENDED_UNIT}.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/dxg_scene_effect.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "dxg_texture_record_load")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/dxg_texture_record_load.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/rts_startup.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
    elseif(NR2003_EXTENDED_UNIT MATCHES "^dxg_(bitmap_resample|filtered_mips)$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/${NR2003_EXTENDED_UNIT}.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/pixels.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "wave_voice_scale")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/menus/wave_voice_scale.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/menus/wave_voice.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
    elseif(NR2003_EXTENDED_UNIT MATCHES "^wave_(compressed_voice_(playback|metrics)|voice_stereo_22050_16_playback)$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/menus/${NR2003_EXTENDED_UNIT}.cpp")
        set(NR2003_EXTENDED_HEADER
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_integer.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/menus/wave_compressed_playback.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "window_input_projection")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/window_input_projection.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_integer.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(interface_flags|main_flag_initializer|main_remaining_rules|server_startup_flags|server_flag_(clock|visit)_rules|server_track_rule_(reset|lane_selection|lane_tick|lane_restore|tick|field|mode|finalize))$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/${NR2003_EXTENDED_UNIT}.cpp")
        set(NR2003_EXTENDED_HEADER "${NR2003_EXTENDED_SOURCE}")
        if(NR2003_EXTENDED_UNIT MATCHES "^server_(startup_flags|flag_(clock|visit)_rules)$")
            list(APPEND NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/server_flag_rule_common.h")
        endif()
        if(NR2003_EXTENDED_UNIT STREQUAL "server_startup_flags")
            list(APPEND NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/race_crash_providers.h")
        endif()
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
        if(NOT NR2003_EXTENDED_UNIT STREQUAL "server_startup_flags")
            list(APPEND NR2003_EXTENDED_DEFINES -fno-strict-aliasing)
        endif()
    elseif(NR2003_EXTENDED_UNIT STREQUAL "main_vehicle_state_stop")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/main_vehicle_state_stop.cpp")
        set(NR2003_EXTENDED_HEADER
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_initialize.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_reactions.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/pit_stall_entry.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/vehicle_state_startup.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/pit_lane_query.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_trig.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?race_crash_state$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/race_crash_state.cpp")
        set(NR2003_EXTENDED_HEADER
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/race_crash_providers.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/embedded_car_interface.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_frame_decode.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_session_step.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_extended.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_initialize.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_trig.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/coefficient_table.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/model_initialize.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
        if(NR2003_EXTENDED_UNIT MATCHES "^server_")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_BUILD_SERVER_INITIALIZERS=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT STREQUAL "main_race_neighbor_startup")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/main_race_neighbor_startup.cpp")
        set(NR2003_EXTENDED_HEADER
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/crt_curve_math.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_model_prepare.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_model_update.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_reactions.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/race_crash_providers.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/vehicle_state_startup.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_trig.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "server_race_start_reset")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/server_race_start_reset.cpp")
        set(NR2003_EXTENDED_HEADER
            "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/coefficient_table.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/server_race_restore_providers.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "server_race_session_select")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/server_race_session_select.cpp")
        set(NR2003_EXTENDED_HEADER
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_session_configure.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/race_crash_providers.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_integer.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?model_track_attenuation$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/main_model_render_attenuation.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/main_model_render_attenuation.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_model_track_attenuation")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_MODEL_TRACK_ATTENUATION=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?model_sound_contribution$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/main_model_sound_contribution.cpp")
        set(NR2003_EXTENDED_HEADER
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_trig.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/menus/sound_bank_playback_control.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_model_sound_contribution")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_MODEL_SOUND_MIX=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?model_render_coefficients$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/main_model_render_coefficients.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_trig.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_model_render_coefficients")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_FOREGROUND=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?model_render_particle_event$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/main_model_render_particle_event.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/main_model_render_particles.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_model_render_particle_event")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_FOREGROUND=1)
            list(APPEND NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/session_model_geometry.h")
        else()
            list(APPEND NR2003_EXTENDED_HEADER
                "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_track_providers.h"
                "${CMAKE_CURRENT_SOURCE_DIR}/src/menus/audio_buffer_layout.h"
                "${CMAKE_CURRENT_SOURCE_DIR}/src/network/recording_events.h"
                "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_coordinates.h"
                "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_initialization.h")
        endif()
    elseif(NR2003_EXTENDED_UNIT STREQUAL "track_profile_math")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_profile_math.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_startup.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?model_(bank_(control|build|foreground)|render_draw)$")
        if(CMAKE_MATCH_2 STREQUAL "bank_control")
            set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/main_model_draw_banks.cpp")
        elseif(CMAKE_MATCH_2 STREQUAL "bank_build")
            set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/main_model_draw_banks_build.cpp")
        elseif(CMAKE_MATCH_2 STREQUAL "bank_foreground")
            set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/main_model_draw_foreground.cpp")
        else()
            set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/main_model_render_draw.cpp")
        endif()
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/main_model_draw_dependencies.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        if(NR2003_EXTENDED_UNIT MATCHES "^server_")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_FOREGROUND=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT STREQUAL "server_recording")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/network/server_recording.cpp")
        set(NR2003_EXTENDED_HEADER
            "${CMAKE_CURRENT_SOURCE_DIR}/src/network/recording_events.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/network/replay_observer_shared.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/profile_series.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/network/driving_view_configuration.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/server_race_restore_providers.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(main|server)_cpp_initializers$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/crt_cpp_initializers.cpp")
        set(NR2003_EXTENDED_HEADER
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/crt_initializer_rows.inc"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/crt_startup_tree.inc"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/crt_startup.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/main_player_control_flags.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/player_directory.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/profile_series.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/network/driving_view_configuration.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_cpp_initializers")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_BUILD_SERVER_INITIALIZERS=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(main|server)_setup_calibration_startup$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/setup_calibration_startup.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_trig.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_setup_calibration_startup")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_BUILD_SERVER_INITIALIZERS=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(main|server)_hud_startup$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/hud_startup.cpp")
        set(NR2003_EXTENDED_HEADER)
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_hud_startup")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_BUILD_SERVER_INITIALIZERS=1)
        else()
            set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/vehicle_state_startup.h")
        endif()
    elseif(NR2003_EXTENDED_UNIT STREQUAL "server_coefficient_table")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/coefficient_table.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/coefficient_table.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_BUILD_SERVER_COEFFICIENTS=1)
    elseif(NR2003_EXTENDED_UNIT MATCHES "^server_damage_(extended|condition_input)$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/damage_${CMAKE_MATCH_1}.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/damage_update.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1 -DNR2003_BUILD_SERVER_DAMAGE=1)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "dxg_renderer_clock")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/dxg_renderer_clock.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/rts_startup.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing)
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(dxg_(random|renderer_color_math|crt_power|cpp_initializers|scene_scope)|ogl_(depth_atlas_(endpoints|vertices)|first_context_(math|state)|group_descriptor|lod_descriptor|self_lighting_descriptor|state_switch_descriptor|transform_descriptors|billboard_descriptor|portal_descriptor|segment_descriptor|tso_reference_descriptor|renderer_frame_projection|orthographic_interface|(plain|spanning|morph|region_morph)_vertex_factory|progressive_patches|scene_(child_interfaces|shared_object|depth_trees|frame_passes|instance_lighting|instance_draw|object_queue|resource_tables|screen_overlay|shadow_sampler|mark_pool)|track_(mesh_math|section_builder|section_curves|overlay_builder|segment_stitch|(detail_)?descriptor)|texture_(budget|convert_colors|pressure)))$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/${NR2003_EXTENDED_UNIT}.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/ogl_renderer_module.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        if(NR2003_EXTENDED_UNIT STREQUAL "ogl_orthographic_interface")
            list(APPEND NR2003_EXTENDED_DEFINES -fomit-frame-pointer)
            set(NR2003_EXTENDED_DEBUG_OPT 2)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^bink_(audio_(payload|transform)|component_entry)$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/${NR2003_EXTENDED_UNIT}.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_trig.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "bink_track")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/bink_track.cpp")
        set(NR2003_EXTENDED_HEADER "${bink_logo}")
        set(NR2003_EXTENDED_DEFINES "-I${bink_asset_dir}")
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(random_normal|server_random)$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/${NR2003_EXTENDED_UNIT}.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/random_sampling.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_)?track_material_extended$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_material.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_fields.h")
        set(NR2003_EXTENDED_DEFINES -DNR2003_EXTENDED_X87=1)
        if(NR2003_EXTENDED_UNIT STREQUAL "server_track_material_extended")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_SERVER_FOREGROUND=1)
        endif()
    elseif(NR2003_EXTENDED_UNIT MATCHES "^main_session_collision_(contacts|reaction)$")
        set(NR2003_EXTENDED_SOURCE
            "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/server_session_collision_${CMAKE_MATCH_1}.cpp")
        set(NR2003_EXTENDED_HEADER
            "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/session_collision_contact_profile.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing
            -DNR2003_EXTENDED_X87=1 -DNR2003_MAIN_COLLISION_CONTACTS=1)
    elseif(NR2003_EXTENDED_UNIT MATCHES "^server_(material_force|session_collision_reaction)$")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/${NR2003_EXTENDED_UNIT}.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/model_frame_lookups.h")
        if(NR2003_EXTENDED_UNIT STREQUAL "server_session_collision_reaction")
            list(APPEND NR2003_EXTENDED_HEADER
                "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/session_collision_contact_profile.h")
        endif()
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "track_material_force_extended")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/track_material.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/model_material_force.h")
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing
            -DNR2003_EXTENDED_X87=1 -DNR2003_MATERIAL_FORCE_X87=1)
        set(NR2003_EXTENDED_DEBUG_OPT 2)
    else()
        message(FATAL_ERROR "No x87 source mapping for ${NR2003_EXTENDED_UNIT}")
    endif()
    set(NR2003_EXTENDED_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/${NR2003_EXTENDED_UNIT}.obj")
    set(NR2003_EXTENDED_FRONTEND_MODE -c)
    set(NR2003_EXTENDED_FRONTEND_OUTPUT "${NR2003_EXTENDED_OBJECT}")
    set(NR2003_EXTENDED_BYPRODUCTS)
    set(NR2003_EXTENDED_DEP_TARGET)
    if(NR2003_EXTENDED_UNIT MATCHES "^(short_model_auxiliary|short_model_unpack|(server_)?track_frame|track_velocity)$")
        set(NR2003_EXTENDED_FRONTEND_MODE -S -emit-llvm)
        set(NR2003_EXTENDED_FRONTEND_OUTPUT "${NR2003_EXTENDED_OBJECT}.frontend.ll")
        set(NR2003_EXTENDED_BYPRODUCTS
            "${NR2003_EXTENDED_FRONTEND_OUTPUT}" "${NR2003_EXTENDED_OBJECT}.bound.ll")
        if(NR2003_EXTENDED_UNIT MATCHES "^track_(frame|velocity)$")
            list(APPEND NR2003_EXTENDED_BYPRODUCTS "${NR2003_EXTENDED_OBJECT}.stores.ll")
        endif()
        set(NR2003_EXTENDED_DEP_TARGET -MT "${NR2003_EXTENDED_OBJECT}")
    endif()
    add_custom_command(OUTPUT "${NR2003_EXTENDED_OBJECT}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
            -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
            -fno-omit-frame-pointer -fno-delete-null-pointer-checks
            -mlong-double-80 -mno-sse -mno-sse2 -mfpmath=387
            -fno-fast-math -fno-math-errno -ffp-contract=off
            -frounding-math -ffp-exception-behavior=strict
            ${NR2003_EXTENDED_DEFINES} -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX
            "-O$<IF:$<CONFIG:Debug>,${NR2003_EXTENDED_DEBUG_OPT},2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
            "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
            "$<$<CONFIG:Debug>:-g;-gcodeview>"
            -Wall -Wextra -Werror "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
            -MD -MF "${NR2003_EXTENDED_OBJECT}.d" ${NR2003_EXTENDED_DEP_TARGET}
            ${NR2003_EXTENDED_FRONTEND_MODE} "${NR2003_EXTENDED_SOURCE}" -o "${NR2003_EXTENDED_FRONTEND_OUTPUT}"
        DEPENDS "${NR2003_EXTENDED_SOURCE}" "${NR2003_EXTENDED_HEADER}"
            "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
        BYPRODUCTS ${NR2003_EXTENDED_BYPRODUCTS}
        DEPFILE "${NR2003_EXTENDED_OBJECT}.d"
        COMMAND_EXPAND_LISTS VERBATIM)
    set_source_files_properties("${NR2003_EXTENDED_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    target_sources(nr2003_recovered PRIVATE "${NR2003_EXTENDED_OBJECT}")
    if(NR2003_EXTENDED_UNIT MATCHES "^(short_model_auxiliary|short_model_unpack|(server_)?track_frame|track_velocity)$")
        set(NR2003_EXTENDED_STORE_IR "${NR2003_EXTENDED_OBJECT}.bound.ll")
        if(NR2003_EXTENDED_UNIT MATCHES "^track_(frame|velocity)$")
            set(NR2003_EXTENDED_STORE_IR "${NR2003_EXTENDED_OBJECT}.stores.ll")
        endif()
        add_custom_command(OUTPUT "${NR2003_EXTENDED_OBJECT}" APPEND
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/lower-x87-word-store.py"
                "${NR2003_EXTENDED_FRONTEND_OUTPUT}" "${NR2003_EXTENDED_STORE_IR}"
            DEPENDS tools/lower-x87-word-store.py "${Python3_EXECUTABLE}")
        if(NR2003_EXTENDED_UNIT MATCHES "^track_(frame|velocity)$")
            add_custom_command(OUTPUT "${NR2003_EXTENDED_OBJECT}" APPEND
                COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/lower-x87-frame-abi.py"
                    "${NR2003_EXTENDED_STORE_IR}" "${NR2003_EXTENDED_OBJECT}.bound.ll"
                DEPENDS tools/lower-x87-frame-abi.py)
        endif()
        add_custom_command(OUTPUT "${NR2003_EXTENDED_OBJECT}" APPEND
            COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -O2
                -c "${NR2003_EXTENDED_OBJECT}.bound.ll" -o "${NR2003_EXTENDED_OBJECT}")
        add_custom_target(nr2003_${NR2003_EXTENDED_UNIT}_source DEPENDS "${NR2003_EXTENDED_OBJECT}")
    endif()
    if(NR2003_EXTENDED_UNIT STREQUAL "ogl_noise_finish")
        add_custom_command(OUTPUT "${NR2003_EXTENDED_OBJECT}" APPEND
            COMMAND "${NR2003_COFF_COPY}"
                "--redefine-sym=__imp__ogl_noise_texcoord_words@8=__imp__glTexCoord2f@8"
                "${NR2003_EXTENDED_OBJECT}"
            DEPENDS "${NR2003_COFF_COPY}")
        add_custom_target(nr2003_ogl_noise_finish_source DEPENDS "${NR2003_EXTENDED_OBJECT}")
    endif()
    if(NR2003_EXTENDED_UNIT STREQUAL "recording_model_packets" OR
            NR2003_EXTENDED_UNIT STREQUAL "recording_frame_events" OR
            NR2003_EXTENDED_UNIT STREQUAL "short_model_packet_fields")
        add_custom_target(nr2003_${NR2003_EXTENDED_UNIT}_source DEPENDS "${NR2003_EXTENDED_OBJECT}")
    endif()
endforeach()
foreach(NR2003_RANDOM_UNIT IN ITEMS random_seed random_integer)
    set(NR2003_RANDOM_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/random/$<CONFIG>/${NR2003_RANDOM_UNIT}_cpp.obj")
    add_custom_command(OUTPUT "${NR2003_RANDOM_OBJECT}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/random/$<CONFIG>"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -march=i386 -std=c++17
            -fno-omit-frame-pointer -mno-sse -fno-addrsig -O2
            "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>" -Wall -Wextra -Werror
            -c "${CMAKE_CURRENT_SOURCE_DIR}/src/core/${NR2003_RANDOM_UNIT}.cpp"
            -o "${NR2003_RANDOM_OBJECT}"
        DEPENDS "src/core/${NR2003_RANDOM_UNIT}.cpp" src/core/random.h
        VERBATIM)
    set_source_files_properties("${NR2003_RANDOM_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    target_sources(nr2003_recovered PRIVATE "${NR2003_RANDOM_OBJECT}")
endforeach()
set_source_files_properties(src/menus/audio_voice_vector.cpp src/menus/audio_listener_transform.cpp
    PROPERTIES COMPILE_OPTIONS "/Oy-;/arch:IA32;/fp:precise")
target_link_options(recovery_check PRIVATE "/MAP:${CMAKE_CURRENT_BINARY_DIR}/recovery_check.map")
target_link_options(recovery_check PRIVATE /SAFESEH)

set(NR2003_PAPYRES_BUILD "${CMAKE_CURRENT_SOURCE_DIR}/.local/papyres-build/$<CONFIG>")
set(NR2003_PAPYRES_DATA "${NR2003_PAPYRES_BUILD}/resource_image_data.obj")
set(NR2003_PAPYRES_RESOURCES "${NR2003_PAPYRES_BUILD}/PapyRes.res")
add_custom_command(OUTPUT "${NR2003_PAPYRES_DATA}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-papyres-data.py"
        --build --compiler "${NR2003_X87_CXX}" --configuration "$<CONFIG>"
        --output "${NR2003_PAPYRES_DATA}"
    DEPENDS tools/make-papyres-data.py tools/publish-coff-views.py "${NR2003_X87_CXX}"
        "NR_stock/Papyrus/NASCAR Racing 2003 Season/PapyRes.dll" "${CMAKE_CURRENT_LIST_FILE}"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    VERBATIM)
add_custom_command(OUTPUT "${NR2003_PAPYRES_RESOURCES}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-component-resources.py"
        "${CMAKE_CURRENT_SOURCE_DIR}/NR_stock/Papyrus/NASCAR Racing 2003 Season/PapyRes.dll"
        "${NR2003_PAPYRES_RESOURCES}"
    DEPENDS tools/make-component-resources.py
        "NR_stock/Papyrus/NASCAR Racing 2003 Season/PapyRes.dll"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    VERBATIM)
set_source_files_properties("${NR2003_PAPYRES_DATA}" "${NR2003_PAPYRES_RESOURCES}"
    PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
add_library(papyres SHARED
    src/runtime/resource_module.cpp
    src/runtime/resource_allocation.cpp
    src/runtime/resource_process_startup.cpp
    src/runtime/resource_crt_text.cpp
    src/runtime/resource_heap_regions.cpp
    src/runtime/resource_diagnostics.cpp
    "${NR2003_PAPYRES_DATA}" "${NR2003_PAPYRES_RESOURCES}")
target_compile_features(papyres PRIVATE cxx_std_17)
target_compile_definitions(papyres PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN NOMINMAX)
target_compile_options(papyres PRIVATE /W4 /WX /EHsc /Oy-)
target_link_libraries(papyres PRIVATE kernel32 "${NR2003_PAPYRES_RESOURCES}")
target_link_options(papyres PRIVATE /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /OPT:NOICF /OPT:NOREF /MANIFEST:NO
    "/MAP:${NR2003_PAPYRES_BUILD}/PapyRes.map")
set_target_properties(papyres PROPERTIES
    OUTPUT_NAME PapyRes
    PREFIX ""
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
    INTERPROCEDURAL_OPTIMIZATION FALSE
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    ARCHIVE_OUTPUT_DIRECTORY "${NR2003_PAPYRES_BUILD}"
    PDB_OUTPUT_DIRECTORY "${NR2003_PAPYRES_BUILD}")

set(NR2003_OGG_BUILD "${CMAKE_CURRENT_SOURCE_DIR}/.local/ogg-build")
set(NR2003_OGG_CRT_IMPORT "${NR2003_OGG_BUILD}/ogg-msvcrt.lib")
add_custom_command(OUTPUT "${NR2003_OGG_CRT_IMPORT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${NR2003_OGG_BUILD}"
    COMMAND "${CMAKE_AR}" /nologo
        "/def:${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/ogg_msvcrt.def"
        /machine:x86 "/out:${NR2003_OGG_CRT_IMPORT}"
    DEPENDS src/runtime/ogg_msvcrt.def "${CMAKE_AR}"
    BYPRODUCTS "${NR2003_OGG_BUILD}/ogg-msvcrt.exp"
    VERBATIM)
add_custom_target(ogg_crt_import_library DEPENDS "${NR2003_OGG_CRT_IMPORT}")
set(NR2003_OGG_OBJECTS)
foreach(unit IN ITEMS ogg_bitpack ogg_framing ogg_module)
    set(source "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/${unit}.cpp")
    set(object "${CMAKE_CURRENT_BINARY_DIR}/ogg/$<CONFIG>/${unit}.obj")
    set(ir "${CMAKE_CURRENT_BINARY_DIR}/ogg/$<CONFIG>/${unit}.ll")
    add_custom_command(OUTPUT "${object}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/ogg/$<CONFIG>"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
            -fms-extensions -fno-exceptions -fno-rtti -fno-stack-protector
            -fno-strict-aliasing -fno-builtin -fno-addrsig -fomit-frame-pointer
            -ffunction-sections -fdata-sections
            -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX
            "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
            "-O$<IF:$<CONFIG:Debug>,1,2>"
            "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
            "$<$<CONFIG:Debug>:-g;-gcodeview>"
            -MMD -MF "${object}.d"
            -S -emit-llvm "${source}" -o "${ir}"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -fno-addrsig
            "-O$<IF:$<CONFIG:Debug>,1,2>" -c "${ir}" -o "${object}"
        DEPENDS "${source}" src/runtime/ogg_native.h
            "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
        DEPFILE "${object}.d"
        BYPRODUCTS "${ir}"
        COMMAND_EXPAND_LISTS VERBATIM)
    set_source_files_properties("${object}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    list(APPEND NR2003_OGG_OBJECTS "${object}")
endforeach()
add_library(ogg SHARED ${NR2003_OGG_OBJECTS} src/runtime/ogg_exports.def)
add_dependencies(ogg ogg_crt_import_library)
target_link_libraries(ogg PRIVATE "${NR2003_OGG_CRT_IMPORT}" kernel32)
target_link_options(ogg PRIVATE /NODEFAULTLIB "/ENTRY:ogg_dll_entry_1000254c@12"
    /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /OPT:NOICF /OPT:NOREF /MANIFEST:NO
    /DYNAMICBASE:NO /NXCOMPAT:NO /BASE:0x10000000
    "/MAP:${NR2003_OGG_BUILD}/$<CONFIG>/ogg.map")
add_custom_command(TARGET ogg PRE_LINK
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${NR2003_OGG_BUILD}/$<CONFIG>"
    VERBATIM)
set_target_properties(ogg PROPERTIES
    LINKER_LANGUAGE CXX
    OUTPUT_NAME ogg
    PREFIX ""
    WINDOWS_EXPORT_ALL_SYMBOLS FALSE
    INTERPROCEDURAL_OPTIMIZATION FALSE
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    ARCHIVE_OUTPUT_DIRECTORY "${NR2003_OGG_BUILD}/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${NR2003_OGG_BUILD}/$<CONFIG>")

set(NR2003_VORBISFILE_BUILD "${CMAKE_CURRENT_SOURCE_DIR}/.local/vorbisfile-build")
set(NR2003_VORBISFILE_IMPORTS)
foreach(provider IN ITEMS msvcrt vorbis ogg)
    if(provider STREQUAL "ogg")
        set(definition "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/ogg_exports.def")
    else()
        set(definition "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/vorbisfile_${provider}.def")
    endif()
    set(import_library "${NR2003_VORBISFILE_BUILD}/${provider}.lib")
    add_custom_command(OUTPUT "${import_library}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${NR2003_VORBISFILE_BUILD}"
        COMMAND "${CMAKE_AR}" /nologo "/def:${definition}" /machine:x86 "/out:${import_library}"
        DEPENDS "${definition}" "${CMAKE_AR}"
        BYPRODUCTS "${NR2003_VORBISFILE_BUILD}/${provider}.exp"
        VERBATIM)
    list(APPEND NR2003_VORBISFILE_IMPORTS "${import_library}")
endforeach()
add_custom_target(vorbisfile_import_libraries DEPENDS ${NR2003_VORBISFILE_IMPORTS})
set(NR2003_VORBISFILE_OBJECTS)
foreach(unit IN ITEMS vorbisfile_stream vorbisfile_metadata vorbisfile_seek vorbisfile_module vorbisfile_fp)
    set(source "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/${unit}.cpp")
    set(object "${CMAKE_CURRENT_BINARY_DIR}/vorbisfile/$<CONFIG>/${unit}.obj")
    set(ir "${CMAKE_CURRENT_BINARY_DIR}/vorbisfile/$<CONFIG>/${unit}.ll")
    set(codegen_ir "${ir}")
    set(abi_commands)
    set(abi_byproducts)
    set(fp_options -frounding-math -ffp-exception-behavior=strict)
    if(unit STREQUAL "vorbisfile_fp")
        set(fp_options -ffp-exception-behavior=ignore)
        set(codegen_ir "${CMAKE_CURRENT_BINARY_DIR}/vorbisfile/$<CONFIG>/${unit}.abi.ll")
        set(abi_manifest "${CMAKE_CURRENT_BINARY_DIR}/vorbisfile/$<CONFIG>/${unit}.abi.json")
        set(abi_commands COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/lower-vorbisfile-abi.py"
            "${ir}" "${codegen_ir}" --manifest "${abi_manifest}")
        set(abi_byproducts "${codegen_ir}" "${abi_manifest}")
    endif()
    add_custom_command(OUTPUT "${object}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/vorbisfile/$<CONFIG>"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
            -fms-extensions -fno-exceptions -fno-rtti -fno-stack-protector
            -fno-strict-aliasing -fno-builtin -fno-addrsig -fomit-frame-pointer
            -mlong-double-80 -mno-sse -mno-sse2 -mfpmath=387
            -fno-fast-math -fno-math-errno -ffp-contract=off ${fp_options}
            -ffunction-sections -fdata-sections
            -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX
            "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
            "-O$<IF:$<CONFIG:Debug>,1,2>"
            "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
            "$<$<CONFIG:Debug>:-g;-gcodeview>"
            -MMD -MF "${object}.d"
            -S -emit-llvm "${source}" -o "${ir}"
        ${abi_commands}
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -fno-addrsig
            "-O$<IF:$<CONFIG:Debug>,1,2>" -c "${codegen_ir}" -o "${object}"
        DEPENDS "${source}" src/runtime/vorbisfile_native.h src/runtime/ogg_native.h
            tools/lower-vorbisfile-abi.py "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
        DEPFILE "${object}.d"
        BYPRODUCTS "${ir}" ${abi_byproducts}
        COMMAND_EXPAND_LISTS VERBATIM)
    set_source_files_properties("${object}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    list(APPEND NR2003_VORBISFILE_OBJECTS "${object}")
endforeach()

get_filename_component(NR2003_MSVC_COMPILER_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
get_filename_component(NR2003_MSVC_INCLUDE "${NR2003_MSVC_COMPILER_DIR}/../../../include" ABSOLUTE)
get_filename_component(NR2003_WINDOWS_KITS_ROOT
    "[HKEY_LOCAL_MACHINE\\SOFTWARE\\Microsoft\\Windows Kits\\Installed Roots;KitsRoot10]" ABSOLUTE)
set(NR2003_UCRT_INCLUDE
    "${NR2003_WINDOWS_KITS_ROOT}/Include/${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION}/ucrt")
if(NOT EXISTS "${NR2003_MSVC_INCLUDE}/immintrin.h" OR NOT EXISTS "${NR2003_UCRT_INCLUDE}/corecrt.h")
    message(FATAL_ERROR "The selected MSVC toolset and Windows SDK headers are required.")
endif()
foreach(NR2003_INTRINSIC_UNIT IN ITEMS ogl_noise_root short_model_unpack_math)
    set(NR2003_INTRINSIC_RUNTIME "/MD$<$<CONFIG:Debug>:d>")
    if(NR2003_INTRINSIC_UNIT STREQUAL "ogl_noise_root")
        set(NR2003_INTRINSIC_SOURCE src/graphics/ogl_noise_overlay.cpp)
        set(NR2003_INTRINSIC_DEFINE /DNR2003_OGL_NOISE_INTRINSIC_ROOT=1)
        set(NR2003_INTRINSIC_HEADERS src/graphics/ogl_noise_overlay.h
            src/graphics/ogl_noise_overlay_internal.h src/graphics/ogl_first_context.h
            src/graphics/ogl_drawable.h src/graphics/ogl_compiled_state.h src/graphics/ogl_heap_selector.h
            src/graphics/ogl_renderer_module.h src/graphics/ogl_framebuffer.h
            src/graphics/ogl_texture_interface.h src/graphics/ogl_heap_runtime.h src/runtime/rts.h)
    else()
        set(NR2003_INTRINSIC_SOURCE src/core/short_model_unpack_math.cpp)
        set(NR2003_INTRINSIC_DEFINE /DNR2003_SHORT_MODEL_INTRINSICS=1)
        set(NR2003_INTRINSIC_HEADERS src/core/short_model_decode.h
            src/core/game_server_track_reset_providers.h src/core/game_server_status_packets.h
            src/core/series_profiles.h)
    endif()
    set(NR2003_INTRINSIC_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/${NR2003_INTRINSIC_UNIT}.obj")
    add_custom_command(OUTPUT "${NR2003_INTRINSIC_OBJECT}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
        COMMAND "${CMAKE_CXX_COMPILER}" /nologo /std:c++17 /O2 /Oi /fp:fast /arch:IA32
            /GS- /GR- /Oy /Zl "${NR2003_INTRINSIC_RUNTIME}" /W4 /WX "$<$<CONFIG:Debug>:/Z7>"
            /DWIN32=1 /DWIN32_LEAN_AND_MEAN /DNOMINMAX ${NR2003_INTRINSIC_DEFINE}
            "/I${NR2003_MSVC_INCLUDE}" "/I${NR2003_UCRT_INCLUDE}"
            "/I${NR2003_WINDOWS_KITS_ROOT}/Include/${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION}/um"
            "/I${NR2003_WINDOWS_KITS_ROOT}/Include/${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION}/shared"
            "/I${CMAKE_CURRENT_SOURCE_DIR}/src"
            /c "${CMAKE_CURRENT_SOURCE_DIR}/${NR2003_INTRINSIC_SOURCE}"
            "/Fo${NR2003_INTRINSIC_OBJECT}"
        DEPENDS "${NR2003_INTRINSIC_SOURCE}" ${NR2003_INTRINSIC_HEADERS}
            "${CMAKE_CXX_COMPILER}" "${CMAKE_CURRENT_LIST_FILE}"
        COMMAND_EXPAND_LISTS VERBATIM)
    set_source_files_properties("${NR2003_INTRINSIC_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    add_custom_target(nr2003_${NR2003_INTRINSIC_UNIT}_source DEPENDS "${NR2003_INTRINSIC_OBJECT}")
    target_sources(nr2003_recovered PRIVATE "${NR2003_INTRINSIC_OBJECT}")
endforeach()

set(NR2003_CRT_MOVE_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/memory/$<CONFIG>/crt_move_cpp.obj")
add_custom_command(OUTPUT "${NR2003_CRT_MOVE_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/memory/$<CONFIG>"
    COMMAND "${CMAKE_CXX_COMPILER}" /nologo /std:c++17 /Gd /O2 /Ob3 /Oi-
        /GS- /sdl- /volatile:iso /Oy- /GL- /Gy- /GR- /Zl /W4 /WX
        "$<IF:$<CONFIG:Debug>,/MDd,/MD>" "$<$<CONFIG:Debug>:/D_DEBUG;/Z7>"
        /DWIN32=1 /DWIN32_LEAN_AND_MEAN /DNOMINMAX
        "/I${NR2003_MSVC_INCLUDE}" "/I${NR2003_UCRT_INCLUDE}"
        "/I${CMAKE_CURRENT_SOURCE_DIR}/src"
        /c "${CMAKE_CURRENT_SOURCE_DIR}/src/core/crt_move.cpp" "/Fo${NR2003_CRT_MOVE_OBJECT}"
    DEPENDS src/core/crt_move.cpp src/core/crt_memory.h
        "${CMAKE_CXX_COMPILER}" "${CMAKE_CURRENT_LIST_FILE}"
    COMMAND_EXPAND_LISTS VERBATIM)
set_source_files_properties("${NR2003_CRT_MOVE_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
add_custom_target(nr2003_crt_move_source DEPENDS "${NR2003_CRT_MOVE_OBJECT}")
target_sources(nr2003_recovered PRIVATE "${NR2003_CRT_MOVE_OBJECT}")

foreach(NR2003_SAFESEH_UNIT IN ITEMS crt_seh_safe ogl_exception_safe)
    if(NR2003_SAFESEH_UNIT STREQUAL "crt_seh_safe")
        set(NR2003_SAFESEH_SOURCE src/core/crt_seh_safe.cpp)
        set(NR2003_SAFESEH_HEADERS src/core/crt_seh.h)
    else()
        set(NR2003_SAFESEH_SOURCE src/graphics/ogl_exception_safe.cpp)
        set(NR2003_SAFESEH_HEADERS src/graphics/ogl_exception_runtime.h src/graphics/ogl_text_wrappers.h)
    endif()
    set(NR2003_SAFESEH_COMPILER_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/safeseh/$<CONFIG>/${NR2003_SAFESEH_UNIT}.compiler.obj")
    set(NR2003_SAFESEH_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/safeseh/$<CONFIG>/${NR2003_SAFESEH_UNIT}.obj")
    add_custom_command(OUTPUT "${NR2003_SAFESEH_OBJECT}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/safeseh/$<CONFIG>"
        COMMAND "${CMAKE_CXX_COMPILER}" /nologo /std:c++17 /O2 /Ob0 /GS- /GR- /EHs-c-
            /Gy- /Gw- /Zl /W4 /WX "$<IF:$<CONFIG:Debug>,/MDd,/MD>" "$<$<CONFIG:Debug>:/D_DEBUG>"
            /DWIN32=1 /DWIN32_LEAN_AND_MEAN /DNOMINMAX
            "/I${NR2003_MSVC_INCLUDE}" "/I${NR2003_UCRT_INCLUDE}"
            "/I${NR2003_WINDOWS_KITS_ROOT}/Include/${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION}/um"
            "/I${NR2003_WINDOWS_KITS_ROOT}/Include/${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION}/shared"
            "/I${CMAKE_CURRENT_SOURCE_DIR}/src"
            /c "${CMAKE_CURRENT_SOURCE_DIR}/${NR2003_SAFESEH_SOURCE}" "/Fo${NR2003_SAFESEH_COMPILER_OBJECT}"
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/lower-safeseh.py"
            "${NR2003_SAFESEH_COMPILER_OBJECT}" "${NR2003_SAFESEH_OBJECT}" --unit "${NR2003_SAFESEH_UNIT}.cpp"
        DEPENDS "${NR2003_SAFESEH_SOURCE}" ${NR2003_SAFESEH_HEADERS} tools/lower-safeseh.py
            "${CMAKE_CXX_COMPILER}" "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_LIST_FILE}"
        BYPRODUCTS "${NR2003_SAFESEH_COMPILER_OBJECT}"
        COMMAND_EXPAND_LISTS VERBATIM)
    set_source_files_properties("${NR2003_SAFESEH_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    add_custom_target(nr2003_${NR2003_SAFESEH_UNIT}_source DEPENDS "${NR2003_SAFESEH_OBJECT}")
    target_sources(nr2003_recovered PRIVATE "${NR2003_SAFESEH_OBJECT}")
endforeach()
set(NR2003_VORBISFILE_INTEGER_COMPILER_OBJECT
    "${CMAKE_CURRENT_BINARY_DIR}/vorbisfile/$<CONFIG>/integer.compiler.obj")
set(NR2003_VORBISFILE_INTEGER_OBJECT
    "${CMAKE_CURRENT_BINARY_DIR}/vorbisfile/$<CONFIG>/vorbisfile_integer_runtime.obj")
add_custom_command(OUTPUT "${NR2003_VORBISFILE_INTEGER_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/vorbisfile/$<CONFIG>"
    COMMAND "${CMAKE_CXX_COMPILER}" /nologo /std:c++17 /O2 /Ob2 /GR- /EHs-c- /GS- /Gy /Zl /MD
        "$<$<CONFIG:Debug>:/Z7>"
        "/I${NR2003_MSVC_INCLUDE}" "/I${NR2003_UCRT_INCLUDE}"
        /c "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/vorbisfile_integer_runtime.cpp"
        "/Fo${NR2003_VORBISFILE_INTEGER_COMPILER_OBJECT}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/lower-vorbisfile-abi.py"
        "${NR2003_VORBISFILE_INTEGER_COMPILER_OBJECT}" "${NR2003_VORBISFILE_INTEGER_OBJECT}"
        --integer-runtime
        --manifest "${CMAKE_CURRENT_BINARY_DIR}/vorbisfile/$<CONFIG>/integer.abi.json"
    DEPENDS src/runtime/vorbisfile_integer_runtime.cpp tools/lower-vorbisfile-abi.py
        "${CMAKE_CXX_COMPILER}" "${CMAKE_CURRENT_LIST_FILE}"
    BYPRODUCTS "${NR2003_VORBISFILE_INTEGER_COMPILER_OBJECT}"
        "${CMAKE_CURRENT_BINARY_DIR}/vorbisfile/$<CONFIG>/integer.abi.json"
    COMMAND_EXPAND_LISTS VERBATIM)
set_source_files_properties("${NR2003_VORBISFILE_INTEGER_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
list(APPEND NR2003_VORBISFILE_OBJECTS "${NR2003_VORBISFILE_INTEGER_OBJECT}")

add_library(vorbisfile SHARED ${NR2003_VORBISFILE_OBJECTS} src/runtime/vorbisfile_exports.def)
add_dependencies(vorbisfile vorbisfile_import_libraries)
target_link_libraries(vorbisfile PRIVATE ${NR2003_VORBISFILE_IMPORTS} kernel32)
target_link_options(vorbisfile PRIVATE /NODEFAULTLIB "/ENTRY:vorbisfile_dll_entry_100034a5@12"
    /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /OPT:NOICF /OPT:NOREF /MANIFEST:NO
    /DYNAMICBASE:NO /NXCOMPAT:NO /BASE:0x10000000
    "/MAP:${NR2003_VORBISFILE_BUILD}/$<CONFIG>/vorbisfile.map")
add_custom_command(TARGET vorbisfile PRE_LINK
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${NR2003_VORBISFILE_BUILD}/$<CONFIG>"
    VERBATIM)
set_target_properties(vorbisfile PROPERTIES
    LINKER_LANGUAGE CXX
    OUTPUT_NAME vorbisfile
    PREFIX ""
    WINDOWS_EXPORT_ALL_SYMBOLS FALSE
    INTERPROCEDURAL_OPTIMIZATION FALSE
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    ARCHIVE_OUTPUT_DIRECTORY "${NR2003_VORBISFILE_BUILD}/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${NR2003_VORBISFILE_BUILD}/$<CONFIG>")

set(NR2003_VORBIS_BUILD "${CMAKE_CURRENT_SOURCE_DIR}/.local/vorbis-build")
set(NR2003_VORBIS_IMPORTS)
foreach(provider IN ITEMS msvcrt ogg compiler_crt)
    if(provider STREQUAL "ogg")
        set(definition "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/ogg_exports.def")
    elseif(provider STREQUAL "compiler_crt")
        set(definition "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/vorbis_compiler_crt.def")
    else()
        set(definition "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/vorbis_msvcrt.def")
    endif()
    set(import_library "${NR2003_VORBIS_BUILD}/${provider}.lib")
    add_custom_command(OUTPUT "${import_library}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${NR2003_VORBIS_BUILD}"
        COMMAND "${CMAKE_AR}" /nologo "/def:${definition}" /machine:x86 "/out:${import_library}"
        DEPENDS "${definition}" "${CMAKE_AR}"
        BYPRODUCTS "${NR2003_VORBIS_BUILD}/${provider}.exp"
        VERBATIM)
    list(APPEND NR2003_VORBIS_IMPORTS "${import_library}")
endforeach()
add_custom_target(vorbis_import_libraries DEPENDS ${NR2003_VORBIS_IMPORTS})
file(GLOB NR2003_VORBIS_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/vorbis/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/ogg/*.h")
set(NR2003_VORBIS_OBJECTS)
foreach(unit IN ITEMS info block analysis synthesis codebook sharedbook bitbuffer registry
        time0 floor0 floor1 res0 mapping0 mdct smallft window lpc lsp envelope psy vorbis_module)
    if(unit STREQUAL "vorbis_module")
        set(source "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/vorbis_module.cpp")
    else()
        set(source "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/vorbis/${unit}.cpp")
    endif()
    # Loader argument homes require real call boundaries.
    # Keep native residue entries 1000D1F0/1000DCB0 distinct.
    set(object "${CMAKE_CURRENT_BINARY_DIR}/vorbis/$<CONFIG>/${unit}.obj")
    add_custom_command(OUTPUT "${object}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/vorbis/$<CONFIG>"
        COMMAND "${CMAKE_CXX_COMPILER}" /nologo /std:c++17 /Gd /Zp8
            "/O$<IF:$<CONFIG:Debug>,1,2>" "/Ob$<IF:$<STREQUAL:${unit},vorbis_module>,0,2>" /Oi /arch:IA32 /fp:fast
            /GR- /EHs-c- /GS- "$<IF:$<STREQUAL:${unit},res0>,/Gy-,/Gy>" /Zl /MD
            /DWIN32=1 /DWIN32_LEAN_AND_MEAN /DNOMINMAX /DNDEBUG
            /D_CRT_SECURE_NO_WARNINGS /D_CRT_NONSTDC_NO_WARNINGS
            "$<$<CONFIG:Debug>:/Z7>"
            "/I${NR2003_MSVC_INCLUDE}" "/I${NR2003_UCRT_INCLUDE}"
            "/I${CMAKE_CURRENT_SOURCE_DIR}/src/runtime"
            "/I${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/vorbis"
            /c "${source}" "/Fo${object}"
        # Preserve the native ST0 -> EDX:EAX conversion ABI.
        COMMAND "${NR2003_COFF_COPY}" --redefine-sym=__ftol2_sse=__ftol "${object}"
        DEPENDS "${source}" ${NR2003_VORBIS_HEADERS}
            src/runtime/vorbis/iir.inc src/runtime/ogg_native.h
            "${CMAKE_CXX_COMPILER}" "${NR2003_COFF_COPY}" "${CMAKE_CURRENT_LIST_FILE}"
        COMMAND_EXPAND_LISTS VERBATIM)
    set_source_files_properties("${object}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    list(APPEND NR2003_VORBIS_OBJECTS "${object}")
endforeach()
add_library(vorbis SHARED ${NR2003_VORBIS_OBJECTS} src/runtime/vorbis_exports.def)
add_dependencies(vorbis vorbis_import_libraries)
target_link_libraries(vorbis PRIVATE ${NR2003_VORBIS_IMPORTS} kernel32
    "${NR2003_MSVC_INCLUDE}/../lib/x86/libvcruntime.lib"
    "${NR2003_MSVC_INCLUDE}/../lib/x86/libcmt.lib")
target_link_options(vorbis PRIVATE /NODEFAULTLIB "/ENTRY:vorbis_dll_entry_10011e4d@12"
    /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /OPT:REF /OPT:ICF /MANIFEST:NO
    /DYNAMICBASE:NO /NXCOMPAT:NO /BASE:0x10000000
    "/MAP:${NR2003_VORBIS_BUILD}/$<CONFIG>/vorbis.map")
add_custom_command(TARGET vorbis PRE_LINK
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${NR2003_VORBIS_BUILD}/$<CONFIG>"
    VERBATIM)
set_target_properties(vorbis PROPERTIES
    LINKER_LANGUAGE CXX
    OUTPUT_NAME vorbis
    PREFIX ""
    WINDOWS_EXPORT_ALL_SYMBOLS FALSE
    INTERPROCEDURAL_OPTIMIZATION FALSE
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    ARCHIVE_OUTPUT_DIRECTORY "${NR2003_VORBIS_BUILD}/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${NR2003_VORBIS_BUILD}/$<CONFIG>")

add_library(rts SHARED src/runtime/rts_component_entry.cpp "${NR2003_RTS_EXPORTS}")
target_sources(rts PRIVATE "${NR2003_RTS_ARCHIVE_BINDINGS_OBJECT}")
add_dependencies(rts nr2003_recovered)
target_compile_features(rts PRIVATE cxx_std_17)
target_include_directories(rts PRIVATE src)
target_compile_definitions(rts PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
target_link_libraries(rts PRIVATE "$<TARGET_FILE:nr2003_recovered>" nr2003_transport_rts_compat
    kernel32 user32 version
    "ucrt$<$<CONFIG:Debug>:d>" "vcruntime$<$<CONFIG:Debug>:d>")
target_link_options(rts PRIVATE "/ENTRY:rts_component_entry@12"
    /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /OPT:REF /OPT:NOICF /MANIFEST:NO /SAFESEH)
set_target_properties(rts PROPERTIES
    LINKER_LANGUAGE CXX WINDOWS_EXPORT_ALL_SYMBOLS FALSE
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>")

set(NR2003_PSAPI_BUILD "${CMAKE_CURRENT_SOURCE_DIR}/.local/psapi-build")
set(NR2003_PSAPI_RESOURCES "${NR2003_PSAPI_BUILD}/psapi.res")
add_custom_command(OUTPUT "${NR2003_PSAPI_RESOURCES}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-component-resources.py"
        "${CMAKE_CURRENT_SOURCE_DIR}/NR_stock/Papyrus/NASCAR Racing 2003 Season/psapi.dll"
        "${NR2003_PSAPI_RESOURCES}"
    DEPENDS tools/make-component-resources.py
        "NR_stock/Papyrus/NASCAR Racing 2003 Season/psapi.dll"
    BYPRODUCTS "${NR2003_PSAPI_RESOURCES}.json"
    VERBATIM)
add_custom_target(psapi_resources DEPENDS "${NR2003_PSAPI_RESOURCES}")
add_library(psapi SHARED src/runtime/psapi.cpp src/runtime/psapi_exports.def)
add_dependencies(psapi psapi_resources)
target_compile_features(psapi PRIVATE cxx_std_17)
target_compile_definitions(psapi PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
target_compile_options(psapi PRIVATE /W4 /WX)
target_link_libraries(psapi PRIVATE "${NR2003_PSAPI_RESOURCES}" ntdll imagehlp delayimp)
target_link_options(psapi PRIVATE /INCREMENTAL:NO /MANIFEST:NO /SUBSYSTEM:CONSOLE
    /BASE:0x690A0000 /DELAYLOAD:IMAGEHLP.dll)
set_target_properties(psapi PROPERTIES
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    ARCHIVE_OUTPUT_DIRECTORY "${NR2003_PSAPI_BUILD}/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${NR2003_PSAPI_BUILD}/$<CONFIG>")

add_executable(validate src/core/validate.cpp)
target_compile_features(validate PRIVATE cxx_std_17)
target_compile_definitions(validate PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
target_compile_options(validate PRIVATE /W4 /WX)
target_link_options(validate PRIVATE /INCREMENTAL:NO /MANIFEST:NO)
set_target_properties(validate PROPERTIES
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/validate/$<CONFIG>")

function(paintkit_x87_object output source runtime)
    get_filename_component(output_dir "${output}" DIRECTORY)
    add_custom_command(OUTPUT "${output}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${output_dir}"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
            -fms-extensions -fno-addrsig -DNR2003_EXTENDED_X87=1
            -DWIN32_LEAN_AND_MEAN -DNOMINMAX -D_CRT_SECURE_NO_WARNINGS
            -mlong-double-80 -mno-sse -mno-sse2 -mfpmath=387 -fno-math-errno
            -fno-fast-math -ffp-contract=off -frounding-math -ffp-exception-behavior=strict
            "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,${runtime}_dbg,${runtime}>" -O2 -Wall -Wextra -Werror
            "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
            -MMD -MF "${output}.d"
            -c "${CMAKE_CURRENT_SOURCE_DIR}/${source}" -o "${output}"
        DEPENDS "${source}" "${NR2003_X87_CXX}"
        DEPFILE "${output}.d"
        VERBATIM)
    set_source_files_properties("${output}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
endfunction()
set(NR2003_SCRIPT_FLOAT_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>/script-vm-float.obj")
set(NR2003_FILETOOL_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>/filetool-x87.obj")
paintkit_x87_object("${NR2003_SCRIPT_FLOAT_OBJECT}" src/menus/paintkit_script_vm_float.cpp static)
paintkit_x87_object("${NR2003_FILETOOL_OBJECT}" src/menus/paintkit_filetool.cpp static)
set(NR2003_PLAY50_RESOURCES_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>/play50-resources.obj")
paintkit_x87_object("${NR2003_PLAY50_RESOURCES_OBJECT}" src/menus/paintkit_play50_resources.cpp dll)
set(NR2003_PLAY50_VIEW_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>/play50-view.obj")
paintkit_x87_object("${NR2003_PLAY50_VIEW_OBJECT}" src/menus/paintkit_play50_view.cpp dll)
set(NR2003_SPRITEENG_VIEWS_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>/spriteeng-views.obj")
paintkit_x87_object("${NR2003_SPRITEENG_VIEWS_OBJECT}" src/menus/paintkit_spriteeng_views.cpp dll)
add_custom_target(paintkit_spriteeng_views DEPENDS "${NR2003_SPRITEENG_VIEWS_OBJECT}")
set(NR2003_VECTORGFX_GEOMETRY_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>/vectorgfx-geometry.obj")
paintkit_x87_object("${NR2003_VECTORGFX_GEOMETRY_OBJECT}" src/menus/paintkit_vectorgfx_geometry.cpp dll)
set(NR2003_VECTORGFX_SUBDIVISION_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>/vectorgfx-subdivision.obj")
paintkit_x87_object("${NR2003_VECTORGFX_SUBDIVISION_OBJECT}" src/menus/paintkit_vectorgfx_subdivision.cpp dll)
set(NR2003_RENDSERV_PRESENT_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/rendserv-present.obj")
paintkit_x87_object("${NR2003_RENDSERV_PRESENT_OBJECT}" src/graphics/rendserv_present.cpp dll)
set(NR2003_RENDSERV_MESH_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/rendserv-mesh-assets.obj")
paintkit_x87_object("${NR2003_RENDSERV_MESH_OBJECT}" src/graphics/rendserv_mesh_assets.cpp dll)
set(NR2003_RENDSERV_SCENE_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/rendserv-scene-resources.obj")
paintkit_x87_object("${NR2003_RENDSERV_SCENE_OBJECT}" src/graphics/rendserv_scene_resources.cpp dll)
set(NR2003_RENDSERV_CAMERA_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/rendserv-camera-projection.obj")
paintkit_x87_object("${NR2003_RENDSERV_CAMERA_OBJECT}" src/graphics/rendserv_camera_projection.cpp dll)
set(NR2003_RENDSERV_OBJECTS "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/rendserv-object-callbacks.obj")
paintkit_x87_object("${NR2003_RENDSERV_OBJECTS}" src/graphics/rendserv_object_callbacks.cpp dll)
set(NR2003_RENDSERV_ACOS_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/rendserv-crt-acos.obj")
paintkit_x87_object("${NR2003_RENDSERV_ACOS_OBJECT}" src/graphics/rendserv_crt_acos.cpp dll)
set(NR2003_RENDSERV_MATH_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/rendserv-crt-math-startup.obj")
paintkit_x87_object("${NR2003_RENDSERV_MATH_OBJECT}" src/graphics/rendserv_crt_math_startup.cpp dll)
set(NR2003_RENDSERV_RATIOS_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/rendserv-crt-ratios.obj")
paintkit_x87_object("${NR2003_RENDSERV_RATIOS_OBJECT}" src/graphics/rendserv_crt_ratios.cpp dll)
set(NR2003_RENDSERV_CONTAINER_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/rendserv-scene-container.obj")
paintkit_x87_object("${NR2003_RENDSERV_CONTAINER_OBJECT}" src/graphics/rendserv_scene_container.cpp dll)
set(NR2003_RENDSERV_SCRATCH_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/rendserv-scene-scratch.obj")
paintkit_x87_object("${NR2003_RENDSERV_SCRATCH_OBJECT}" src/graphics/rendserv_scene_scratch.cpp dll)
set(NR2003_RENDSERV_GROUP_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/rendserv-group-descriptor.obj")
paintkit_x87_object("${NR2003_RENDSERV_GROUP_OBJECT}" src/graphics/rendserv_group_descriptor.cpp dll)
set(NR2003_RENDSERV_SUN_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/rendserv-sun-effects.obj")
paintkit_x87_object("${NR2003_RENDSERV_SUN_OBJECT}" src/graphics/rendserv_sun_effects.cpp dll)
set(NR2003_RENDSERV_SWITCH_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/rendserv-switch-descriptors.obj")
paintkit_x87_object("${NR2003_RENDSERV_SWITCH_OBJECT}" src/graphics/rendserv_switch_descriptors.cpp dll)
set(NR2003_RENDSERV_MOTION_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/rendserv-motion-descriptors.obj")
paintkit_x87_object("${NR2003_RENDSERV_MOTION_OBJECT}" src/graphics/rendserv_motion_descriptors.cpp dll)
set(NR2003_RENDSERV_REGISTRATIONS_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/rendserv-scene-registrations.obj")
paintkit_x87_object("${NR2003_RENDSERV_REGISTRATIONS_OBJECT}" src/graphics/rendserv_scene_registrations.cpp dll)
set(NR2003_RENDSERV_TRACK_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/rendserv-track-descriptors.obj")
paintkit_x87_object("${NR2003_RENDSERV_TRACK_OBJECT}" src/graphics/rendserv_track_descriptors.cpp dll)
set(NR2003_RENDSERV_SEGMENT_OBJECTS)
foreach(part patches partition surface refinement)
    set(segment_object "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/rendserv-segment-${part}.obj")
    paintkit_x87_object("${segment_object}" "src/graphics/rendserv_segment_${part}.cpp" dll)
    list(APPEND NR2003_RENDSERV_SEGMENT_OBJECTS "${segment_object}")
endforeach()
list(APPEND NR2003_RENDSERV_X87_OBJECTS
    "${NR2003_RENDSERV_PRESENT_OBJECT}" "${NR2003_RENDSERV_MESH_OBJECT}" "${NR2003_RENDSERV_SCENE_OBJECT}"
    "${NR2003_RENDSERV_CAMERA_OBJECT}" "${NR2003_RENDSERV_OBJECTS}" "${NR2003_RENDSERV_ACOS_OBJECT}"
    "${NR2003_RENDSERV_RATIOS_OBJECT}" "${NR2003_RENDSERV_CONTAINER_OBJECT}" "${NR2003_RENDSERV_SCRATCH_OBJECT}"
    "${NR2003_RENDSERV_MATH_OBJECT}" "${NR2003_RENDSERV_GROUP_OBJECT}" "${NR2003_RENDSERV_SUN_OBJECT}"
    "${NR2003_RENDSERV_SWITCH_OBJECT}" "${NR2003_RENDSERV_MOTION_OBJECT}" "${NR2003_RENDSERV_REGISTRATIONS_OBJECT}"
    "${NR2003_RENDSERV_TRACK_OBJECT}" ${NR2003_RENDSERV_SEGMENT_OBJECTS})
target_sources(nr2003_recovered PRIVATE ${NR2003_RENDSERV_X87_OBJECTS}
    "${NR2003_PLAY50_RESOURCES_OBJECT}" "${NR2003_PLAY50_VIEW_OBJECT}" "${NR2003_SPRITEENG_VIEWS_OBJECT}"
    "${NR2003_VECTORGFX_GEOMETRY_OBJECT}" "${NR2003_VECTORGFX_SUBDIVISION_OBJECT}")

set(rendserv_atlas_dir "${CMAKE_CURRENT_SOURCE_DIR}/.local/rendserv-viewport")
set(rendserv_atlas "${rendserv_atlas_dir}/rendserv_glyph_atlas.inc")
set(ogl_atlas "${rendserv_atlas_dir}/ogl_alpha_atlas.inc")
set(rendserv_stock "${CMAKE_CURRENT_SOURCE_DIR}/NR_stock/Papyrus/NASCAR Racing 2003 Season/rendserv.dll")
add_custom_command(OUTPUT "${rendserv_atlas}" "${ogl_atlas}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-rendserv-glyph-atlas.py"
        "${rendserv_stock}" "${rendserv_atlas}" "${ogl_atlas}"
    DEPENDS tools/make-rendserv-glyph-atlas.py "${rendserv_stock}"
    VERBATIM)
add_custom_target(rendserv_glyph_atlas DEPENDS "${rendserv_atlas}" "${ogl_atlas}")
add_dependencies(rendserv_objects rendserv_glyph_atlas)
add_dependencies(nr2003_recovered rendserv_glyph_atlas)
set_property(SOURCE src/graphics/rendserv_viewport_draw.cpp PROPERTY
    INCLUDE_DIRECTORIES "${rendserv_atlas_dir}")
set_property(SOURCE src/graphics/ogl_first_context_textures.cpp PROPERTY
    INCLUDE_DIRECTORIES "${rendserv_atlas_dir}")

set(dxg_stock "${CMAKE_CURRENT_SOURCE_DIR}/NR_stock/Papyrus/NASCAR Racing 2003 Season/rend_dxg.dll")
set(dxg_asset_dir "${CMAKE_CURRENT_SOURCE_DIR}/.local/dxg-build")
set(dxg_debug_font "${dxg_asset_dir}/dxg_debug_font_bytes.inc")
set(dxg_program_source "${dxg_asset_dir}/dxg_program_sources.cpp")
add_custom_command(OUTPUT "${dxg_debug_font}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-embedded-image.py"
        "${dxg_stock}" "${dxg_debug_font}"
    DEPENDS tools/make-embedded-image.py "${dxg_stock}"
    VERBATIM)
add_custom_command(OUTPUT "${dxg_program_source}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-embedded-image.py"
        --dxg-programs "${dxg_stock}" "${dxg_program_source}"
    DEPENDS tools/make-embedded-image.py "${dxg_stock}"
    VERBATIM)
set_source_files_properties("${dxg_program_source}" PROPERTIES GENERATED TRUE)
target_sources(nr2003_recovered PRIVATE "${dxg_program_source}")
add_custom_target(dxg_embedded_assets DEPENDS "${dxg_debug_font}")
add_dependencies(nr2003_recovered dxg_embedded_assets)
set_property(SOURCE src/graphics/dxg_renderer_context.cpp PROPERTY INCLUDE_DIRECTORIES "${dxg_asset_dir}")

set(NR2003_RENDSERV_RESOURCES "${CMAKE_CURRENT_SOURCE_DIR}/.local/rendserv-build/rendserv.res")
add_custom_command(OUTPUT "${NR2003_RENDSERV_RESOURCES}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-component-resources.py"
        "${rendserv_stock}" "${NR2003_RENDSERV_RESOURCES}"
    DEPENDS tools/make-component-resources.py "${rendserv_stock}"
    BYPRODUCTS "${NR2003_RENDSERV_RESOURCES}.json"
    VERBATIM)
add_custom_target(rendserv_resources DEPENDS "${NR2003_RENDSERV_RESOURCES}")
add_library(rendserv SHARED
    src/graphics/rendserv_component_entry.cpp src/graphics/rendserv_exports.def
    src/graphics/renderer_decimal_scale_data.cpp
    src/graphics/pixels.cpp src/graphics/surface_allocation.cpp
    src/physics/rts_native_decimal_diagnostics.cpp src/physics/rts_native_decimal_scale.cpp
    src/physics/rts_native_decimal_words.cpp src/physics/rts_native_float_binary.cpp
    src/physics/rts_native_float_control.cpp src/physics/rts_native_float_digits.cpp
    src/physics/rts_native_float_words.cpp src/physics/rts_native_ldtoa.cpp
    src/physics/rts_native_strings.cpp src/physics/rts_profile_move_bytes.cpp
    $<TARGET_OBJECTS:rendserv_objects> ${NR2003_RENDSERV_X87_OBJECTS})
add_dependencies(rendserv rendserv_resources rts rts_named_imports)
target_compile_features(rendserv PRIVATE cxx_std_17)
target_compile_definitions(rendserv PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN NOMINMAX)
target_include_directories(rendserv PRIVATE src)
target_link_libraries(rendserv PRIVATE "${NR2003_RENDSERV_RESOURCES}" "${NR2003_RTS_IMPORTS}" kernel32 user32 gdi32
    "ucrt$<$<CONFIG:Debug>:d>" "vcruntime$<$<CONFIG:Debug>:d>")
target_link_options(rendserv PRIVATE "/ENTRY:rendserv_component_entry@12"
    /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /OPT:REF /OPT:NOICF /MANIFEST:NO /SAFESEH)
set_target_properties(rendserv PROPERTIES
    LINKER_LANGUAGE CXX WINDOWS_EXPORT_ALL_SYMBOLS FALSE
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/rendserv/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/rendserv/$<CONFIG>")

set(ogl_stock "${CMAKE_CURRENT_SOURCE_DIR}/NR_stock/Papyrus/NASCAR Racing 2003 Season/rend_ogl.dll")
set(ogl_resources "${CMAKE_CURRENT_SOURCE_DIR}/.local/rend-ogl-build/rend_ogl.res")
add_custom_command(OUTPUT "${ogl_resources}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-component-resources.py"
        "${ogl_stock}" "${ogl_resources}"
    DEPENDS tools/make-component-resources.py "${ogl_stock}"
    BYPRODUCTS "${ogl_resources}.json"
    VERBATIM)
add_custom_target(rend_ogl_resources DEPENDS "${ogl_resources}")
add_library(rend_ogl SHARED src/graphics/ogl_loading_head.cpp src/graphics/ogl_exports.def)
add_dependencies(rend_ogl rend_ogl_resources nr2003_recovered rts rts_named_imports)
target_compile_features(rend_ogl PRIVATE cxx_std_17)
target_compile_definitions(rend_ogl PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN NOMINMAX)
target_compile_options(rend_ogl PRIVATE /W4 /WX /GS-)
target_include_directories(rend_ogl PRIVATE src)
# Use the archive without force-linking Main's exception handlers.
target_link_libraries(rend_ogl PRIVATE "${ogl_resources}" "${NR2003_RTS_IMPORTS}"
    "$<TARGET_FILE:nr2003_recovered>" "${CMAKE_CURRENT_BINARY_DIR}/msvcrt_legacy.lib"
    kernel32 user32 gdi32 advapi32 opengl32 glu32 version
    "ucrt$<$<CONFIG:Debug>:d>" "vcruntime$<$<CONFIG:Debug>:d>")
target_link_options(rend_ogl PRIVATE "/ENTRY:?enter_ogl_dll_1005a51d@graphics@nr@@YGHPAUHINSTANCE__@@KPAX@Z"
    /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /OPT:REF /OPT:NOICF /MANIFEST:NO /SAFESEH:NO)
set_target_properties(rend_ogl PROPERTIES
    WINDOWS_EXPORT_ALL_SYMBOLS FALSE
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/rend_ogl/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/rend_ogl/$<CONFIG>")

set(dxg_resources "${dxg_asset_dir}/rend_dxg.res")
add_custom_command(OUTPUT "${dxg_resources}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-component-resources.py"
        "${dxg_stock}" "${dxg_resources}"
    DEPENDS tools/make-component-resources.py "${dxg_stock}"
    BYPRODUCTS "${dxg_resources}.json"
    VERBATIM)
add_custom_target(rend_dxg_resources DEPENDS "${dxg_resources}")
add_library(rend_dxg SHARED
    src/graphics/dxg_crt_startup.cpp src/graphics/dxg_exports.def
    src/graphics/renderer_decimal_scale_data.cpp)
add_dependencies(rend_dxg rend_dxg_resources nr2003_recovered rts rts_named_imports d3d8_legacy_imports)
target_compile_features(rend_dxg PRIVATE cxx_std_17)
target_compile_definitions(rend_dxg PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN NOMINMAX)
target_compile_options(rend_dxg PRIVATE /GS-)
target_include_directories(rend_dxg PRIVATE src)
target_link_libraries(rend_dxg PRIVATE "${dxg_resources}" "${NR2003_RTS_IMPORTS}" "${NR2003_D3D8_IMPORTS}"
    "$<TARGET_FILE:nr2003_recovered>" kernel32 user32 advapi32
    "ucrt$<$<CONFIG:Debug>:d>" "vcruntime$<$<CONFIG:Debug>:d>")
target_link_options(rend_dxg PRIVATE "/ENTRY:dxg_crt_dll_entry_10086c2d@12"
    /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /OPT:REF /OPT:NOICF /MANIFEST:NO /SAFESEH:NO)
set_target_properties(rend_dxg PROPERTIES
    WINDOWS_EXPORT_ALL_SYMBOLS FALSE
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/rend_dxg/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/rend_dxg/$<CONFIG>")

set(sierra_assets "${CMAKE_CURRENT_SOURCE_DIR}/.local/sierra-build")
set(sierraup_data_headers
    "${sierra_assets}/sierraup-startup-key.inc"
    "${sierra_assets}/sierraup-qualifier-data.inc"
    "${sierra_assets}/sierraup-cursor-data.inc")
set(sierraup_stock "${CMAKE_CURRENT_SOURCE_DIR}/NR_stock/Papyrus/NASCAR Racing 2003 Season/SierraUp.exe")
add_custom_command(OUTPUT ${sierraup_data_headers}
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-component-resources.py"
        --sierraup-startup-data "${sierraup_stock}" "${sierra_assets}"
    DEPENDS tools/make-component-resources.py "${sierraup_stock}"
    VERBATIM)
add_custom_target(nr2003_sierraup_startup_data DEPENDS ${sierraup_data_headers})
add_dependencies(nr2003_recovered nr2003_sierraup_startup_data)
set_property(SOURCE
    src/runtime/sierrapt_crt_initializers.cpp src/runtime/sierraup_startup.cpp src/runtime/sierraup_crt_initializers.cpp
    APPEND PROPERTY INCLUDE_DIRECTORIES "${sierra_assets}")
foreach(component IN ITEMS SierraPt SierraUp)
    if(component STREQUAL "SierraPt")
        set(extension dll)
        # Keep the patcher's private exception types out of the shared archive.
        add_library(SierraPt SHARED EXCLUDE_FROM_ALL
            src/runtime/sierrapt_startup.cpp src/runtime/sierrapt_crt_initializers.cpp
            src/runtime/sierrapt_exports.def)
        target_link_options(SierraPt PRIVATE "/ENTRY:sierrapt_dll_entry_1004ac6c@12")
        target_link_libraries(SierraPt PRIVATE winspool comctl32)
        set_target_properties(SierraPt PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS FALSE)
    else()
        set(extension exe)
        add_executable(SierraUp WIN32 EXCLUDE_FROM_ALL src/runtime/sierraup_startup.cpp)
        target_link_options(SierraUp PRIVATE "/ENTRY:sierraup_crt_entry_0048cc55")
    endif()
    set(stock "${CMAKE_CURRENT_SOURCE_DIR}/NR_stock/Papyrus/NASCAR Racing 2003 Season/${component}.${extension}")
    set(resources "${sierra_assets}/${component}.res")
    add_custom_command(OUTPUT "${resources}"
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-component-resources.py"
            "${stock}" "${resources}"
        DEPENDS tools/make-component-resources.py "${stock}"
        BYPRODUCTS "${resources}.json"
        VERBATIM)
    add_custom_target(${component}_resources DEPENDS "${resources}")
    add_dependencies(${component} ${component}_resources nr2003_recovered)
    target_compile_features(${component} PRIVATE cxx_std_17)
    target_compile_definitions(${component} PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN NOMINMAX _CRT_SECURE_NO_WARNINGS)
    target_compile_options(${component} PRIVATE /GS-)
    target_include_directories(${component} PRIVATE src)
    target_link_libraries(${component} PRIVATE "${resources}" "$<TARGET_FILE:nr2003_recovered>"
        kernel32 user32 gdi32 comdlg32 advapi32 wsock32 version
        "ucrt$<$<CONFIG:Debug>:d>" "vcruntime$<$<CONFIG:Debug>:d>")
    target_link_options(${component} PRIVATE /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /OPT:REF /OPT:NOICF /MANIFEST:NO /SAFESEH:NO)
    set_target_properties(${component} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
        ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/${component}/$<CONFIG>"
        PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/${component}/$<CONFIG>")
endforeach()

# The MSVC export step can leave an empty DLL when an export is missing.
set_target_properties(SierraPt PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${sierra_assets}/$<CONFIG>")
set(sierra_game_dir "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season")
add_custom_command(TARGET SierraPt POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${sierra_game_dir}"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:SierraPt>" "${sierra_game_dir}/SierraPt.dll"
    VERBATIM)

set(bink_stock "${CMAKE_CURRENT_SOURCE_DIR}/NR_stock/Papyrus/NASCAR Racing 2003 Season/binkw32.dll")
set(bink_resources "${CMAKE_CURRENT_SOURCE_DIR}/.local/bink-build/binkw32.res")
add_custom_command(OUTPUT "${bink_resources}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-component-resources.py"
        "${bink_stock}" "${bink_resources}"
    DEPENDS tools/make-component-resources.py "${bink_stock}"
    BYPRODUCTS "${bink_resources}.json"
    VERBATIM)
add_custom_target(binkw32_resources DEPENDS "${bink_resources}")
add_library(binkw32 SHARED src/runtime/bink_crt_startup.cpp src/runtime/bink_exports.def)
add_dependencies(binkw32 binkw32_resources nr2003_recovered)
target_compile_features(binkw32 PRIVATE cxx_std_17)
target_compile_definitions(binkw32 PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN NOMINMAX)
target_compile_options(binkw32 PRIVATE /GS-)
target_link_libraries(binkw32 PRIVATE "${bink_resources}" "$<TARGET_FILE:nr2003_recovered>"
    kernel32 user32 gdi32 winmm dxguid
    "ucrt$<$<CONFIG:Debug>:d>" "vcruntime$<$<CONFIG:Debug>:d>")
target_link_options(binkw32 PRIVATE "/ENTRY:bink_dll_entry_3002c325@12" /BASE:0x30000000
    /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /OPT:REF /OPT:NOICF /MANIFEST:NO /SAFESEH:NO)
set_target_properties(binkw32 PROPERTIES
    LINKER_LANGUAGE CXX WINDOWS_EXPORT_ALL_SYMBOLS FALSE
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/binkw32/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/binkw32/$<CONFIG>")

set(NR2003_main_OUTPUT_NAME NR2003)
set(NR2003_server_OUTPUT_NAME server)
set(NR2003_main_ENTRY "?crt_process_entry_006c6600@core@nr2003@@YAXXZ")
set(NR2003_server_ENTRY "?crt_process_entry_006c6110@server@nr2003@@YAXXZ")
foreach(module IN ITEMS main server)
    set(output_name "${NR2003_${module}_OUTPUT_NAME}")
    set(executable "nr2003_${module}")
    set(local_directory "${CMAKE_CURRENT_SOURCE_DIR}/.local/${module}-build")
    set(stock "${CMAKE_CURRENT_SOURCE_DIR}/NR_stock/Papyrus/NASCAR Racing 2003 Season/${output_name}.exe")
    set(resources "${local_directory}/${output_name}.res")
    add_custom_command(OUTPUT "${resources}"
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-component-resources.py"
            "${stock}" "${resources}"
        DEPENDS tools/make-component-resources.py "${stock}"
        BYPRODUCTS "${resources}.json"
        VERBATIM)
    add_custom_target(${executable}_resources DEPENDS "${resources}")
    add_executable(${executable} WIN32 EXCLUDE_FROM_ALL
        "${NR2003_${module}_CLASS_EXPORT_OBJECT}" "src/core/${module}_exports.def")
    add_dependencies(${executable} ${executable}_resources nr2003_recovered rts rts_named_imports
        dinput_legacy_imports msvcrt_legacy_imports wsock32_legacy_imports d3d8_legacy_imports)
    target_link_options(${executable} PRIVATE "/ENTRY:${NR2003_${module}_ENTRY}"
        /INCREMENTAL:NO /OPT:REF /OPT:NOICF /MANIFEST:NO /SAFESEH:NO
        "/alternatename:__imp__DirectInputCreateA@16=__imp__DirectInputCreateA")
    target_link_libraries(${executable} PRIVATE "${resources}" "$<TARGET_FILE:nr2003_recovered>"
        "${NR2003_RTS_IMPORTS}" "${CMAKE_CURRENT_BINARY_DIR}/msvcrt_legacy.lib"
        "${CMAKE_CURRENT_BINARY_DIR}/dinput_legacy.lib" "${CMAKE_CURRENT_BINARY_DIR}/wsock32_legacy.lib"
        "${NR2003_D3D8_IMPORTS}" binkw32 vorbisfile
        kernel32 user32 gdi32 winmm advapi32 shell32 ole32 comdlg32 comctl32 version shlwapi imm32
        tapi32 dxguid opengl32 glu32 ddraw dsound uuid wsock32
        "ucrt$<$<CONFIG:Debug>:d>" "vcruntime$<$<CONFIG:Debug>:d>" "msvcrt$<$<CONFIG:Debug>:d>" oldnames)
    set_target_properties(${executable} PROPERTIES
        LINKER_LANGUAGE CXX OUTPUT_NAME "${output_name}" ENABLE_EXPORTS TRUE
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
        ARCHIVE_OUTPUT_DIRECTORY "${local_directory}/$<CONFIG>"
        PDB_OUTPUT_DIRECTORY "${local_directory}/$<CONFIG>")
endforeach()

foreach(plugin IN ITEMS script filetool play50 sprstuff)
    set(stock "NR_stock/Papyrus/NASCAR Racing 2003 Season/paintkit/${plugin}.dll")
    set(bundle "${CMAKE_CURRENT_SOURCE_DIR}/.local/paintkit-${plugin}-build/${plugin}.res")
    add_custom_command(OUTPUT "${bundle}"
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-component-resources.py"
            "${CMAKE_CURRENT_SOURCE_DIR}/${stock}" "${bundle}"
        DEPENDS tools/make-component-resources.py "${stock}"
        BYPRODUCTS "${bundle}.json"
        VERBATIM)
    add_custom_target(${plugin}_resources DEPENDS "${bundle}")
    set(NR2003_${plugin}_RESOURCES "${bundle}")
endforeach()

add_library(convert SHARED src/menus/paintkit_convert.cpp)
add_library(soundext SHARED src/menus/paintkit_soundext.cpp)
add_library(script SHARED
    src/menus/paintkit_script_subscriber.cpp
    src/menus/paintkit_script_strings.cpp
    src/menus/paintkit_script_vm.cpp
    src/menus/paintkit_script_vm_integer.cpp
    src/menus/paintkit_script_vm_string.cpp
    "${NR2003_SCRIPT_FLOAT_OBJECT}")
add_library(filetool SHARED src/menus/paintkit_filetool_directory.cpp "${NR2003_FILETOOL_OBJECT}")
add_dependencies(script script_resources)
add_dependencies(filetool filetool_resources)
target_include_directories(script PRIVATE src)
target_compile_definitions(filetool PRIVATE _CRT_SECURE_NO_WARNINGS)
target_link_libraries(script PRIVATE "${NR2003_script_RESOURCES}")
target_link_libraries(filetool PRIVATE "${NR2003_filetool_RESOURCES}" user32)
foreach(plugin IN ITEMS convert soundext script filetool)
    target_sources(${plugin} PRIVATE src/menus/paintkit_subscriber_exports.def)
    target_compile_features(${plugin} PRIVATE cxx_std_17)
    target_compile_definitions(${plugin} PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
    target_compile_options(${plugin} PRIVATE /W4 /WX /EHsc /GR-)
    target_link_options(${plugin} PRIVATE /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /MANIFEST:NO)
    set_target_properties(${plugin} PROPERTIES
        MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season/paintkit"
        ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>"
        PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>")
endforeach()
target_link_libraries(soundext PRIVATE winmm)

add_library(play50 SHARED
    src/menus/paintkit_play50_module.cpp
    src/menus/paintkit_play50_exports.def
    ${NR2003_PLAY50_SOURCES}
    "${NR2003_PLAY50_RESOURCES_OBJECT}" "${NR2003_PLAY50_VIEW_OBJECT}")
add_dependencies(play50 play50_resources)
target_compile_features(play50 PRIVATE cxx_std_17)
target_compile_definitions(play50 PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
target_compile_options(play50 PRIVATE /W4 /WX /EHsc /GR-)
target_link_options(play50 PRIVATE /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /MANIFEST:NO)
target_link_libraries(play50 PRIVATE "${NR2003_play50_RESOURCES}" gdi32 winmm)
set_target_properties(play50 PROPERTIES
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season/paintkit"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>")

enable_language(C)

set(NR2003_IJG_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.local/paintkit-ijg")
set(NR2003_IJG_SOURCES)
set(NR2003_IJG_ARCHIVE_MEMBERS)
foreach(unit IN ITEMS jcomapi jutils jerror jmemmgr jmemnobs jdapimin jdapistd jdmaster
        jdinput jdmarker jdhuff jdphuff jdmainct jdcoefct jdpostct jddctmgr jidctfst
        jidctflt jidctint jidctred jdsample jdcolor jquant1 jquant2 jdmerge)
    list(APPEND NR2003_IJG_SOURCES "${NR2003_IJG_ROOT}/jpeg-6a/${unit}.c")
    list(APPEND NR2003_IJG_ARCHIVE_MEMBERS "jpeg-6a/${unit}.c")
endforeach()
set(NR2003_IJG_ENCODE_SOURCES)
foreach(unit IN ITEMS jcapimin jcapistd jcinit jcmaster jcmarker jcmainct jcprepct jccoefct
        jccolor jcsample jcdctmgr jchuff jcphuff jfdctint jfdctfst jfdctflt jcparam)
    list(APPEND NR2003_IJG_ENCODE_SOURCES "${NR2003_IJG_ROOT}/jpeg-6a/${unit}.c")
    list(APPEND NR2003_IJG_ARCHIVE_MEMBERS "jpeg-6a/${unit}.c")
endforeach()
add_custom_command(OUTPUT ${NR2003_IJG_SOURCES} ${NR2003_IJG_ENCODE_SOURCES} "${NR2003_IJG_ROOT}/jpeg-6a/jconfig.h"
    COMMAND "${CMAKE_COMMAND}" "-DSOURCE_DIR=${NR2003_IJG_ROOT}"
        "-DSOURCE_FILES=${NR2003_IJG_ARCHIVE_MEMBERS}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-ijg-decoder.cmake"
    COMMAND "${CMAKE_COMMAND}" -E touch_nocreate ${NR2003_IJG_SOURCES} ${NR2003_IJG_ENCODE_SOURCES}
    DEPENDS tools/make-ijg-decoder.cmake
    VERBATIM)
add_custom_target(paintkit_ijg_sources DEPENDS ${NR2003_IJG_SOURCES} ${NR2003_IJG_ENCODE_SOURCES}
    "${NR2003_IJG_ROOT}/jpeg-6a/jconfig.h")
add_library(spriteeng_ijg OBJECT EXCLUDE_FROM_ALL ${NR2003_IJG_SOURCES} src/menus/paintkit_spriteeng_jpeg.cpp)
add_dependencies(spriteeng_ijg paintkit_ijg_sources)
target_include_directories(spriteeng_ijg PRIVATE "${NR2003_IJG_ROOT}/jpeg-6a")
target_compile_definitions(spriteeng_ijg PRIVATE _CRT_SECURE_NO_WARNINGS)
target_compile_features(spriteeng_ijg PRIVATE cxx_std_17)
target_compile_options(spriteeng_ijg PRIVATE /Zp4 /arch:IA32 /fp:precise)
target_sources(nr2003_recovered PRIVATE $<TARGET_OBJECTS:spriteeng_ijg>)

add_library(sprstuff_ijg_encode OBJECT EXCLUDE_FROM_ALL ${NR2003_IJG_ENCODE_SOURCES})
add_dependencies(sprstuff_ijg_encode paintkit_ijg_sources)
target_include_directories(sprstuff_ijg_encode PRIVATE "${NR2003_IJG_ROOT}/jpeg-6a")
target_compile_definitions(sprstuff_ijg_encode PRIVATE _CRT_SECURE_NO_WARNINGS)
target_compile_options(sprstuff_ijg_encode PRIVATE /Zp4 /arch:IA32 /fp:precise)

add_library(spriteeng SHARED
    src/menus/paintkit_spriteeng_plugin.cpp
    src/menus/paintkit_subscriber_exports.def
    ${NR2003_SPRITEENG_SOURCES}
    $<TARGET_OBJECTS:spriteeng_ijg>)
target_compile_features(spriteeng PRIVATE cxx_std_17)
target_compile_definitions(spriteeng PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
target_compile_options(spriteeng PRIVATE /W4 /WX /EHsc /GR-)
target_link_options(spriteeng PRIVATE /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /MANIFEST:NO)
add_dependencies(spriteeng paintkit_spriteeng_views)
target_link_libraries(spriteeng PRIVATE "${NR2003_SPRITEENG_VIEWS_OBJECT}")
set_target_properties(spriteeng PROPERTIES
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season/paintkit"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>")

set(NR2003_VECTORGFX_OBJECTS "${NR2003_VECTORGFX_GEOMETRY_OBJECT}" "${NR2003_VECTORGFX_SUBDIVISION_OBJECT}")
foreach(unit IN ITEMS records draw fill stroke)
    set(object "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>/vectorgfx-${unit}.obj")
    paintkit_x87_object("${object}" "src/menus/paintkit_vectorgfx_${unit}.cpp" dll)
    list(APPEND NR2003_VECTORGFX_OBJECTS "${object}")
endforeach()
add_custom_target(paintkit_vectorgfx_objects DEPENDS ${NR2003_VECTORGFX_OBJECTS})
add_library(vectorgfx SHARED
    src/menus/paintkit_vectorgfx_plugin.cpp
    src/menus/paintkit_vectorgfx_raster.cpp
    src/menus/paintkit_vectorgfx_state.cpp
    src/menus/paintkit_subscriber_exports.def)
target_compile_features(vectorgfx PRIVATE cxx_std_17)
target_compile_definitions(vectorgfx PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
target_compile_options(vectorgfx PRIVATE /W4 /WX /EHsc /GR-)
target_link_options(vectorgfx PRIVATE /INCREMENTAL:NO /MANIFEST:NO /SUBSYSTEM:WINDOWS)
add_dependencies(vectorgfx paintkit_vectorgfx_objects)
target_link_libraries(vectorgfx PRIVATE ${NR2003_VECTORGFX_OBJECTS})
set_target_properties(vectorgfx PROPERTIES
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season/paintkit"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>")

set(NR2003_SPRSTUFF_X87_OBJECTS)
foreach(unit IN ITEMS channels dissolve pair transform)
    set(object "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>/sprstuff-${unit}.obj")
    paintkit_x87_object("${object}" "src/menus/paintkit_sprstuff_${unit}.cpp" dll)
    list(APPEND NR2003_SPRSTUFF_X87_OBJECTS "${object}")
endforeach()
add_custom_target(paintkit_sprstuff_objects DEPENDS ${NR2003_SPRSTUFF_X87_OBJECTS})
add_library(sprstuff SHARED
    src/menus/paintkit_sprstuff_images.cpp
    src/menus/paintkit_sprstuff_modes.cpp
    src/menus/paintkit_sprstuff_outline.cpp
    src/menus/paintkit_sprstuff_pixels.cpp
    src/menus/paintkit_sprstuff_plugin.cpp
    src/menus/paintkit_sprstuff_registration.cpp
    src/menus/paintkit_sprstuff_single.cpp
    src/menus/paintkit_subscriber_exports.def
    $<TARGET_OBJECTS:spriteeng_ijg>
    $<TARGET_OBJECTS:sprstuff_ijg_encode>)
add_dependencies(sprstuff sprstuff_resources paintkit_sprstuff_objects)
target_include_directories(sprstuff PRIVATE "${NR2003_IJG_ROOT}/jpeg-6a")
target_compile_features(sprstuff PRIVATE cxx_std_17)
target_compile_definitions(sprstuff PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX _CRT_SECURE_NO_WARNINGS)
target_compile_options(sprstuff PRIVATE /W4 /WX /EHsc /GR- /arch:IA32 /fp:strict)
target_link_options(sprstuff PRIVATE /INCREMENTAL:NO /MANIFEST:NO /SUBSYSTEM:WINDOWS)
target_link_libraries(sprstuff PRIVATE "${NR2003_sprstuff_RESOURCES}" ${NR2003_SPRSTUFF_X87_OBJECTS})
set_target_properties(sprstuff PROPERTIES
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season/paintkit"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>")

set(NR2003_OGGENC_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/.local/oggenc-build/source")
set(NR2003_OGGENC_FRONTEND "${NR2003_OGGENC_SOURCE_DIR}/vorbis-tools-1.0rc2/oggenc")
set(NR2003_OGGENC_OGG "${NR2003_OGGENC_SOURCE_DIR}/libogg-1.0rc2")
set(NR2003_OGGENC_VORBIS "${NR2003_OGGENC_SOURCE_DIR}/libvorbis-1.0rc2")
set(NR2003_OGGENC_SOURCES "${NR2003_OGGENC_OGG}/src/bitwise.c" "${NR2003_OGGENC_OGG}/src/framing.c")
foreach(unit IN ITEMS oggenc audio encode getopt getopt1 platform utf8)
    list(APPEND NR2003_OGGENC_SOURCES "${NR2003_OGGENC_FRONTEND}/${unit}.c")
endforeach()
foreach(unit IN ITEMS analysis bitbuffer block codebook envelope floor0 floor1 info lpc lsp
        mapping0 mdct psy registry res0 sharedbook smallft synthesis time0 vorbisenc window)
    list(APPEND NR2003_OGGENC_SOURCES "${NR2003_OGGENC_VORBIS}/lib/${unit}.c")
endforeach()
add_custom_command(OUTPUT ${NR2003_OGGENC_SOURCES}
    COMMAND "${CMAKE_COMMAND}" "-DSOURCE_DIR=${NR2003_OGGENC_SOURCE_DIR}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-oggenc-sources.cmake"
    COMMAND "${CMAKE_COMMAND}" -E touch_nocreate ${NR2003_OGGENC_SOURCES}
    DEPENDS tools/make-oggenc-sources.cmake
    VERBATIM)
add_executable(oggenc ${NR2003_OGGENC_SOURCES})
target_include_directories(oggenc PRIVATE "${NR2003_OGGENC_FRONTEND}"
    "${NR2003_OGGENC_OGG}/include" "${NR2003_OGGENC_VORBIS}/include")
target_compile_definitions(oggenc PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX _USE_32BIT_TIME_T
    _CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_WARNINGS)
target_compile_options(oggenc PRIVATE /arch:IA32 /fp:precise)
target_link_options(oggenc PRIVATE /INCREMENTAL:NO /MANIFEST:NO)
set_target_properties(oggenc PROPERTIES
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/oggenc/$<CONFIG>")

set(NR2003_SHADER_WORK "${CMAKE_CURRENT_SOURCE_DIR}/.local/dxc-build")
set(NR2003_SHADER_STAMP "${NR2003_SHADER_WORK}/libraries.stamp")
set(NR2003_SHADER_OUTPUTS
    "${NR2003_SHADER_WORK}/build/Release/bin/dxcompiler.dll"
    "${NR2003_SHADER_WORK}/build/Release/bin/dxil.dll")
add_custom_command(OUTPUT ${NR2003_SHADER_OUTPUTS} "${NR2003_SHADER_STAMP}"
    COMMAND "${CMAKE_COMMAND}" "-DWORK_DIR=${NR2003_SHADER_WORK}"
        "-DGENERATOR=${CMAKE_GENERATOR}" "-DVS_INSTANCE=${CMAKE_GENERATOR_INSTANCE}"
        "-DPYTHON=${Python3_EXECUTABLE}" -P "${CMAKE_CURRENT_SOURCE_DIR}/tools/build-shader-libraries.cmake"
    COMMAND "${CMAKE_COMMAND}" -E touch_nocreate ${NR2003_SHADER_OUTPUTS}
    COMMAND "${CMAKE_COMMAND}" -E touch "${NR2003_SHADER_STAMP}"
    DEPENDS tools/build-shader-libraries.cmake tools/dxc-resource-version/version.inc
    VERBATIM)
set(NR2003_SHADER_DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season")
add_custom_target(shader_libraries ALL
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${NR2003_SHADER_DESTINATION}"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different ${NR2003_SHADER_OUTPUTS} "${NR2003_SHADER_DESTINATION}"
    DEPENDS ${NR2003_SHADER_OUTPUTS} "${NR2003_SHADER_STAMP}"
    VERBATIM)

if(CMAKE_GENERATOR MATCHES "^Visual Studio")
    # Visual Studio also scans these generated objects without an active configuration.
    foreach(target IN ITEMS nr2003_recovered nr2003_transport_rts_compat)
        get_target_property(sources "${target}" SOURCES)
        foreach(source IN LISTS sources)
            if(source MATCHES "/\\$<CONFIG>/[^/]+\\.obj$")
                string(REPLACE "/$<CONFIG>/" "/" configless "${source}")
                set_source_files_properties("${configless}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
            endif()
        endforeach()
    endforeach()
endif()
