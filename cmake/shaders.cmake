# OpenNR2003 Cross-Platform SM 6.0 Shader Compilation (SPIR-V for Vulkan + DXIL for DX12)
#
# Include from the top-level CMakeLists.txt via:
#   include(cmake/shaders.cmake)
#
# Targets defined:
#   - nr_compile_shaders  : custom target that compiles all .hlsl files via DXC
#   - nr_compiled_shaders : static library containing embedded SPIR-V & DXIL blobs

set(NR_SHADER_DIR "${CMAKE_SOURCE_DIR}/src/graphics/shaders")
set(NR_SHADER_BIN_DIR "${CMAKE_BINARY_DIR}/generated/shaders")
set(NR_SHADER_HEADER "${NR_SHADER_DIR}/compiled_shaders.h")
set(NR_SHADER_SOURCE "${NR_SHADER_DIR}/compiled_shaders.cpp")

set(NR_SHADER_SOURCES
    "${NR_SHADER_DIR}/common.hlsli"
    "${NR_SHADER_DIR}/car_mega_vs.hlsl"
    "${NR_SHADER_DIR}/car_mega_ps.hlsl"
    "${NR_SHADER_DIR}/fx0_envmap_vs.hlsl"
    "${NR_SHADER_DIR}/fx0_envmap_ps.hlsl"
    "${NR_SHADER_DIR}/fx1_bumpenv_vs.hlsl"
    "${NR_SHADER_DIR}/fx1_bumpenv_ps.hlsl"
    "${NR_SHADER_DIR}/fx2_dynlight_vs.hlsl"
    "${NR_SHADER_DIR}/fx2_dynlight_ps.hlsl"
    "${NR_SHADER_DIR}/fx3_shiny_vs.hlsl"
    "${NR_SHADER_DIR}/fx3_shiny_ps.hlsl"
    "${NR_SHADER_DIR}/shadow_volume_vs.hlsl"
    "${NR_SHADER_DIR}/shadow_volume_ps.hlsl"
    "${NR_SHADER_DIR}/ffp_world_vs.hlsl"
    "${NR_SHADER_DIR}/ffp_world_ps.hlsl"
    "${NR_SHADER_DIR}/ui_2d_vs.hlsl"
    "${NR_SHADER_DIR}/ui_2d_ps.hlsl"
    "${NR_SHADER_DIR}/particle_vs.hlsl"
    "${NR_SHADER_DIR}/particle_ps.hlsl"
    "${NR_SHADER_DIR}/fullscreen_vs.hlsl"
    "${NR_SHADER_DIR}/xegtao_ps.hlsl"
    "${NR_SHADER_DIR}/xegtao_denoise_ps.hlsl"
    "${NR_SHADER_DIR}/rt_reflect_prefilter_ps.hlsl"
    "${NR_SHADER_DIR}/rt_reflect_blur_ps.hlsl"
    "${NR_SHADER_DIR}/volumetric_smoke_vs.hlsl"
    "${NR_SHADER_DIR}/volumetric_smoke_ps.hlsl"
    "${NR_SHADER_DIR}/smaa_edge_ps.hlsl"
    "${NR_SHADER_DIR}/smaa_weight_ps.hlsl"
    "${NR_SHADER_DIR}/smaa_blend_ps.hlsl"
    "${NR_SHADER_DIR}/smaa_reproject_ps.hlsl"
)

find_package(Python3 COMPONENTS Interpreter QUIET)

option(NR_RECOMPILE_SHADERS "Recompile HLSL shaders to SPIR-V and DXIL during build" ON)
option(OPENNR_RECOMPILE_SHADERS "Alias for NR_RECOMPILE_SHADERS" ON)

set(DXC_EXECUTABLE "" CACHE FILEPATH
    "Path to dxc executable (built with SPIR-V support) for HLSL shader compilation")
if(NOT DXC_EXECUTABLE)
    find_program(DXC_EXECUTABLE
        NAMES dxc dxc.exe
        HINTS
            "${NR2003_PREBUILT_DXC_BIN_DIR}"
            "${CMAKE_SOURCE_DIR}/third_party/DirectXShaderCompiler/build/Release/bin"
            "${CMAKE_SOURCE_DIR}/third_party/DirectXShaderCompiler/build/bin"
            "${CMAKE_SOURCE_DIR}/.local/dxc-build/build/Release/bin"
            "$ENV{DXC_EXECUTABLE}"
        DOC "Path to dxc executable (with SPIR-V support)"
    )
endif()

set(_nr_want_recompile FALSE)
if(NR_RECOMPILE_SHADERS AND OPENNR_RECOMPILE_SHADERS AND Python3_FOUND AND DXC_EXECUTABLE AND EXISTS "${DXC_EXECUTABLE}")
    set(_nr_want_recompile TRUE)
endif()

if(_nr_want_recompile)
    message(STATUS "Shader compilation enabled using DXC: ${DXC_EXECUTABLE}")
    add_custom_command(
        OUTPUT "${NR_SHADER_HEADER}" "${NR_SHADER_SOURCE}"
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/tools/compile-shaders.py"
            --dxc "${DXC_EXECUTABLE}"
            --shader-dir "${NR_SHADER_DIR}"
            --out-dir "${NR_SHADER_BIN_DIR}"
        DEPENDS ${NR_SHADER_SOURCES} "${CMAKE_SOURCE_DIR}/tools/compile-shaders.py"
        COMMENT "Compiling OpenNR2003 HLSL shaders to SPIR-V (Vulkan) and DXIL (DX12)"
        VERBATIM
    )
    add_custom_target(nr_compile_shaders
        DEPENDS "${NR_SHADER_HEADER}" "${NR_SHADER_SOURCE}"
    )
else()
    if(NOT EXISTS "${NR_SHADER_HEADER}" OR NOT EXISTS "${NR_SHADER_SOURCE}")
        message(FATAL_ERROR
            "Committed compiled_shaders.h/cpp not found and DXC_EXECUTABLE is unavailable. "
            "Pass -DDXC_EXECUTABLE=/path/to/dxc.exe or build third_party/DirectXShaderCompiler.")
    endif()
    message(STATUS "Using committed compiled shaders (${NR_SHADER_SOURCE})")
    add_custom_target(nr_compile_shaders)
endif()

add_library(nr_compiled_shaders STATIC
    "${NR_SHADER_SOURCE}"
    "${NR_SHADER_HEADER}"
)
target_include_directories(nr_compiled_shaders PUBLIC "${NR_SHADER_DIR}")
target_compile_features(nr_compiled_shaders PUBLIC cxx_std_17)
add_dependencies(nr_compiled_shaders nr_compile_shaders)
