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
