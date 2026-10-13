cmake_minimum_required(VERSION 3.21)
project(OpenNR2003 LANGUAGES CXX)

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "Recovered object layouts require a 32-bit build.")
endif()

add_library(nr2003_recovered STATIC
    src/core/application.cpp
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
    src/graphics/pixels.cpp
    src/graphics/surface_allocation.cpp
    src/menus/menu_flag.cpp
    src/menus/series_selection.cpp
    src/menus/resource_manager.cpp
    src/menus/resource_load.cpp
    src/menus/resource_rotations.cpp
    src/menus/resource_remove.cpp
    src/menus/resource_nodes.cpp
    src/menus/resource_insert.cpp
    src/network/crc32.cpp
    src/network/socket_packets.cpp
    src/network/socket_state.cpp
    src/physics/mechanical_drag.cpp
    src/physics/damage_update.cpp
    src/physics/model_damage_totals.cpp
    src/physics/suspension_condition.cpp
    src/physics/tire_condition.cpp
)
target_include_directories(nr2003_recovered PUBLIC src)
target_compile_features(nr2003_recovered PUBLIC cxx_std_17)

add_executable(pixels_check EXCLUDE_FROM_ALL tools/graphics/pixels_check.cpp)
target_link_libraries(pixels_check PRIVATE nr2003_recovered)

add_executable(recovery_check EXCLUDE_FROM_ALL
    tools/recovery_check.cpp
    src/core/series_flag_check.cpp
    src/core/command_line_check.cpp
    src/menus/menu_flag_check.cpp
    src/menus/resource_tree_check.cpp
    src/network/crc32_check.cpp
    src/physics/mechanical_drag_check.cpp
    src/physics/model_damage_totals_check.cpp
    src/physics/suspension_condition_check.cpp
    src/physics/tire_condition_check.cpp
)
target_link_libraries(recovery_check PRIVATE nr2003_recovered)
