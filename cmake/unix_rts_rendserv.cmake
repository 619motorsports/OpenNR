# OpenNR2003 Native LP64 Runtime Support (librts.so / librts.dylib) and
# Render Server (librendserv.so / librendserv.dylib) for Linux (x86_64) and
# macOS (arm64).
#
# Included on non-Windows platforms (if(NOT WIN32)).

if(WIN32)
    return()
endif()

if(NOT DEFINED NR2003_UNIX_STAGE_DIR)
    if(CMAKE_CONFIGURATION_TYPES)
        set(NR2003_UNIX_STAGE_DIR "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/OpenNR2003")
    else()
        set(NR2003_UNIX_STAGE_DIR "${CMAKE_CURRENT_BINARY_DIR}/OpenNR2003")
    endif()
endif()

if(NOT TARGET nr2003_unix_views_rts)
    include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/unix_data_views.cmake")
endif()

function(_nr2003_configure_unix_rts_rendserv_lib target_name output_name)
    set_target_properties(${target_name} PROPERTIES
        OUTPUT_NAME "${output_name}"
        LIBRARY_OUTPUT_DIRECTORY "${NR2003_UNIX_STAGE_DIR}"
        RUNTIME_OUTPUT_DIRECTORY "${NR2003_UNIX_STAGE_DIR}"
    )
    if(APPLE)
        set_target_properties(${target_name} PROPERTIES
            MACOSX_RPATH ON
            INSTALL_NAME_DIR "@rpath"
            BUILD_RPATH "@loader_path;@executable_path"
            INSTALL_RPATH "@loader_path;@executable_path"
        )
    else()
        set_target_properties(${target_name} PROPERTIES
            BUILD_RPATH "$ORIGIN"
            INSTALL_RPATH "$ORIGIN"
        )
    endif()
endfunction()

# ---------------------------------------------------------------------------
# 1. rts (librts.so / librts.dylib)
# ---------------------------------------------------------------------------
file(GLOB NR2003_UNIX_RTS_PHYSICS_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/rts_*.cpp"
)
file(GLOB NR2003_UNIX_RTS_NETWORK_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/network/rts_*.cpp"
)
file(GLOB NR2003_UNIX_RTS_MENUS_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/menus/rts_*.cpp"
)
file(GLOB NR2003_UNIX_RTS_GRAPHICS_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/rts_*.cpp"
)

# Secondary compilations for dual-slice RTS units (matching Win32 x87_and_native.cmake).
foreach(_slice_info IN ITEMS
        "string_profiles|src/physics/rts_native_module_initializers.cpp|NR2003_RTS_STRING_PROFILES_ONLY=1"
        "directory_frames|src/physics/rts_directory_operation.cpp|NR2003_RTS_DIRECTORY_FRAMES=1"
        "file_tail_leaves|src/physics/rts_file_dispatch_closure.cpp|NR2003_RTS_FILE_TAIL_LEAVES=1")
    string(REPLACE "|" ";" _parts "${_slice_info}")
    list(GET _parts 0 _slice_name)
    list(GET _parts 1 _slice_src)
    list(GET _parts 2 _slice_def)
    set(_slice_target "nr2003_unix_rts_${_slice_name}")
    add_library(${_slice_target} OBJECT EXCLUDE_FROM_ALL "${_slice_src}")
    target_compile_features(${_slice_target} PRIVATE cxx_std_17)
    target_compile_definitions(${_slice_target} PRIVATE "${_slice_def}")
    target_include_directories(${_slice_target} PRIVATE
        "${CMAKE_SOURCE_DIR}/src"
        "${CMAKE_SOURCE_DIR}/src/platform"
        "${CMAKE_SOURCE_DIR}/src/platform/win32_headers"
        "${CMAKE_SOURCE_DIR}/src/physics"
    )
    target_compile_options(${_slice_target} PRIVATE
        -include "${CMAKE_SOURCE_DIR}/src/platform/win32_compat.h"
        -Wno-unknown-pragmas
        -Wno-attributes
    )
endforeach()

add_library(rts SHARED
    ${NR2003_UNIX_RTS_PHYSICS_SOURCES}
    ${NR2003_UNIX_RTS_NETWORK_SOURCES}
    ${NR2003_UNIX_RTS_MENUS_SOURCES}
    ${NR2003_UNIX_RTS_GRAPHICS_SOURCES}
    src/menus/resource_remove.cpp
    src/menus/resource_rotations.cpp
    src/network/transport_file_bindings.cpp
    src/runtime/rts_component_entry.cpp
    src/runtime/rts_timestamp.cpp
    src/runtime/rts_timestamp_compat.cpp
    src/runtime/rts_unix_exports.cpp
    src/platform/win32_compat.cpp
    $<TARGET_OBJECTS:nr2003_unix_rts_string_profiles>
    $<TARGET_OBJECTS:nr2003_unix_rts_directory_frames>
    $<TARGET_OBJECTS:nr2003_unix_rts_file_tail_leaves>
    $<TARGET_OBJECTS:nr2003_unix_views_rts>
)

target_compile_features(rts PRIVATE cxx_std_17)
target_include_directories(rts PRIVATE
    "${CMAKE_SOURCE_DIR}/src"
    "${CMAKE_SOURCE_DIR}/src/platform"
    "${CMAKE_SOURCE_DIR}/src/platform/win32_headers"
    "${CMAKE_SOURCE_DIR}/src/physics"
)
target_compile_options(rts PRIVATE
    -include "${CMAKE_SOURCE_DIR}/src/platform/win32_compat.h"
    -Wno-unknown-pragmas
    -Wno-attributes
)
target_link_libraries(rts PRIVATE
    SDL3::SDL3-static
    ${CMAKE_DL_LIBS}
    $<$<NOT:$<PLATFORM_ID:Darwin>>:m;pthread>
)
_nr2003_configure_unix_rts_rendserv_lib(rts rts)

# ---------------------------------------------------------------------------
# 2. rendserv (librendserv.so / librendserv.dylib)
# ---------------------------------------------------------------------------
set(NR2003_UNIX_RENDSERV_SOURCES
    src/graphics/rendserv_component_entry.cpp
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
    src/graphics/rendserv_descriptor_registry.cpp
    src/graphics/rendserv_random.cpp
    src/graphics/rendserv_control_services.cpp
    src/graphics/rendserv_present.cpp
    src/graphics/rendserv_mesh_assets.cpp
    src/graphics/rendserv_scene_resources.cpp
    src/graphics/rendserv_camera_projection.cpp
    src/graphics/rendserv_object_callbacks.cpp
    src/graphics/rendserv_crt_acos.cpp
    src/graphics/rendserv_crt_math_startup.cpp
    src/graphics/rendserv_crt_ratios.cpp
    src/graphics/rendserv_scene_container.cpp
    src/graphics/rendserv_scene_scratch.cpp
    src/graphics/rendserv_group_descriptor.cpp
    src/graphics/rendserv_sun_effects.cpp
    src/graphics/rendserv_switch_descriptors.cpp
    src/graphics/rendserv_motion_descriptors.cpp
    src/graphics/rendserv_scene_registrations.cpp
    src/graphics/rendserv_track_descriptors.cpp
    src/graphics/rendserv_segment_patches.cpp
    src/graphics/rendserv_segment_partition.cpp
    src/graphics/rendserv_segment_surface.cpp
    src/graphics/rendserv_segment_refinement.cpp
    src/graphics/renderer_decimal_scale_data.cpp
    src/graphics/pixels.cpp
    src/graphics/surface_allocation.cpp
    src/platform/sdl3_window_backend.cpp
)

add_library(rendserv SHARED ${NR2003_UNIX_RENDSERV_SOURCES})
target_compile_features(rendserv PRIVATE cxx_std_17)
target_include_directories(rendserv PRIVATE
    "${CMAKE_SOURCE_DIR}/src"
    "${CMAKE_SOURCE_DIR}/src/platform"
    "${CMAKE_SOURCE_DIR}/src/platform/win32_headers"
)
target_compile_options(rendserv PRIVATE
    -include "${CMAKE_SOURCE_DIR}/src/platform/win32_compat.h"
    -Wno-unknown-pragmas
    -Wno-attributes
)
target_link_libraries(rendserv PRIVATE
    rts
    SDL3::SDL3-static
    ${CMAKE_DL_LIBS}
    $<$<NOT:$<PLATFORM_ID:Darwin>>:m;pthread>
)
_nr2003_configure_unix_rts_rendserv_lib(rendserv rendserv)
