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
        server_vehicle_state_pit_stall server_vehicle_state_pit_stall_transitions
        server_vehicle_state_pit_enter
        main_vehicle_state_race_pit main_vehicle_state_pit_stall main_vehicle_state_pacing
        main_vehicle_state_pit_stall_transitions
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
    elseif(NR2003_EXTENDED_UNIT MATCHES "^(server_vehicle_state_(garage|race_pit|pacing|pit_stall|pit_stall_transitions|pit_enter)|main_vehicle_state_(race_pit|pit_stall|pacing|pit_stall_transitions))$")
        string(REGEX REPLACE "^main_" "server_" NR2003_PIT_SOURCE_UNIT "${NR2003_EXTENDED_UNIT}")
        set(NR2003_EXTENDED_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/${NR2003_PIT_SOURCE_UNIT}.cpp")
        set(NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_integer.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/core/x87_trig.h")
        if(NR2003_EXTENDED_UNIT MATCHES "^server_vehicle_state_")
            list(APPEND NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/server_pit_stall.h")
        endif()
        if(NR2003_EXTENDED_UNIT STREQUAL "server_vehicle_state_garage")
            list(APPEND NR2003_EXTENDED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/src/core/pit_stall_entry.h")
        endif()
        set(NR2003_EXTENDED_DEFINES -fno-strict-aliasing -DNR2003_EXTENDED_X87=1)
        if(NR2003_EXTENDED_UNIT STREQUAL "main_vehicle_state_race_pit")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_MAIN_VEHICLE_STATE_RACE_PIT=1)
        elseif(NR2003_EXTENDED_UNIT STREQUAL "main_vehicle_state_pit_stall")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_MAIN_VEHICLE_STATE_PIT_STALL=1)
        elseif(NR2003_EXTENDED_UNIT STREQUAL "main_vehicle_state_pacing")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_MAIN_VEHICLE_STATE_PACING=1)
        elseif(NR2003_EXTENDED_UNIT STREQUAL "main_vehicle_state_pit_stall_transitions")
            list(APPEND NR2003_EXTENDED_DEFINES -DNR2003_MAIN_VEHICLE_STATE_PIT_STALL_TRANSITIONS=1)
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
        if(NR2003_EXTENDED_UNIT MATCHES "^server_(startup_flags|flag_(clock|visit)_rules|track_rule_(lane_selection|finalize))$")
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
