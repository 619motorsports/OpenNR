cmake_minimum_required(VERSION 3.21)
project(OpenNR2003 LANGUAGES CXX)

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "Recovered object layouts require a 32-bit build.")
endif()

add_library(nr2003_recovered STATIC
    src/core/series_flag.cpp
    src/core/series_selection.cpp
    src/core/profile_series.cpp
    src/graphics/pixels.cpp
    src/menus/menu_flag.cpp
    src/menus/series_selection.cpp
    src/network/crc32.cpp
    src/physics/mechanical_drag.cpp
    src/physics/damage_update.cpp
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
    src/menus/menu_flag_check.cpp
    src/network/crc32_check.cpp
    src/physics/mechanical_drag_check.cpp
    src/physics/suspension_condition_check.cpp
    src/physics/tire_condition_check.cpp
)
target_link_libraries(recovery_check PRIVATE nr2003_recovered)
