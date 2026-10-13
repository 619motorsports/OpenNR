cmake_minimum_required(VERSION 3.21)
project(OpenNR2003 LANGUAGES CXX)

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "Recovered object layouts require a 32-bit build.")
endif()

add_library(nr2003_recovered STATIC
    src/core/application.cpp
    src/core/game_main.cpp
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
    src/core/task_dispatch.cpp
    src/core/task_feedback.cpp
    src/core/task_feedback_reset.cpp
    src/core/task_foreground.cpp
    src/core/task_rate_adjust.cpp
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
    src/graphics/main_bitmap.cpp
    src/graphics/main_renderer.cpp
    src/graphics/renderer_callbacks.cpp
    src/graphics/bmp_headers.cpp
    src/graphics/bmp_uncompressed.cpp
    src/graphics/bmp_rle.cpp
    src/graphics/bmp_pixels.cpp
    src/menus/menu_flag.cpp
    src/menus/series_selection.cpp
    src/menus/resource_manager.cpp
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
    src/menus/view_primitives.cpp
    src/network/crc32.cpp
    src/network/socket_packets.cpp
    src/network/socket_state.cpp
    src/network/socket_service.cpp
    src/network/socket_message.cpp
    src/network/task_rate.cpp
    src/network/socket_open.cpp
    src/network/socket_context.cpp
    src/network/socket_report_queue.cpp
    src/network/icmp_report.cpp
    src/network/icmp_text.cpp
    src/network/socket_port.cpp
    src/network/packet_text.cpp
    src/network/socket_startup.cpp
    src/network/socket_startup_primitives.cpp
    src/network/communication.cpp
    src/network/communication_primitives.cpp
    src/network/communication_query.cpp
    src/network/context_protocol_close.cpp
    src/network/context_protocol_connect.cpp
    src/network/context_protocol_primitives.cpp
    src/network/context_protocol_rates.cpp
    src/network/context_protocol_receive.cpp
    src/network/context_protocol_report.cpp
    src/network/context_protocol_send.cpp
    src/network/address_parsers.cpp
    src/network/address_enumeration.cpp
    src/runtime/rts_bindings.cpp
    src/physics/mechanical_drag.cpp
    src/physics/damage_update.cpp
    src/physics/damage_classification.cpp
    src/physics/damage_condition_input.cpp
    src/physics/model_damage_input.cpp
    src/physics/model_wear.cpp
    src/physics/model_iteration.cpp
    src/physics/model_wear_state.cpp
    src/physics/model_data.cpp
    src/physics/model_damage_totals.cpp
    src/physics/model_initialize.cpp
    src/physics/suspension_condition.cpp
    src/physics/tire_condition.cpp
)
target_include_directories(nr2003_recovered PUBLIC src)
target_compile_features(nr2003_recovered PUBLIC cxx_std_17)
target_compile_definitions(nr2003_recovered PUBLIC WIN32_LEAN_AND_MEAN)
target_link_libraries(nr2003_recovered PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/.local/runtime/rts.lib" ws2_32 winmm user32 gdi32)

add_executable(pixels_check EXCLUDE_FROM_ALL tools/graphics/pixels_check.cpp)
target_link_libraries(pixels_check PRIVATE nr2003_recovered)

add_executable(recovery_check EXCLUDE_FROM_ALL
    tools/recovery_check.cpp
    src/core/series_flag_check.cpp
    src/core/command_line_check.cpp
    src/core/category_points_check.cpp
    src/core/task_sync_check.cpp
    src/core/task_clock_check.cpp
    src/core/task_thread_check.cpp
    src/core/task_feedback_check.cpp
    src/menus/menu_flag_check.cpp
    src/menus/resource_tree_check.cpp
    src/menus/bff_tree_check.cpp
    src/menus/bff_input_check.cpp
    src/menus/bff_lookup_check.cpp
    src/menus/bff_metrics_check.cpp
    src/menus/view_primitives_check.cpp
    src/graphics/bmp_pixels_check.cpp
    src/network/crc32_check.cpp
    src/network/socket_service_check.cpp
    src/network/icmp_text_check.cpp
    src/network/socket_startup_check.cpp
    src/network/communication_check.cpp
    src/network/context_protocol_check.cpp
    src/physics/mechanical_drag_check.cpp
    src/physics/damage_classification_check.cpp
    src/physics/damage_condition_input_check.cpp
    src/physics/model_iteration_check.cpp
    src/physics/model_damage_totals_check.cpp
    src/physics/model_initialize_check.cpp
    src/physics/suspension_condition_check.cpp
    src/physics/tire_condition_check.cpp
)
target_link_libraries(recovery_check PRIVATE nr2003_recovered)
