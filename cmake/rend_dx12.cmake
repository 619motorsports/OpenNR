# OpenNR2003 Direct3D 12 Renderer DLL (rend_dx12.dll)
#
# Reuses all dxg_*.cpp renderer translation units from nr2003_recovered,
# swapping src/graphics/dxg_dx12_backend.cpp in place of dxg_d3d9_backend.cpp
# and linking the precompiled SM 6.0 DXIL shader library (nr_compiled_shaders).
#
# Include from the top-level CMakeLists.txt after cmake/shaders.cmake and
# cmake/renderers.cmake via:
#   include(cmake/rend_dx12.cmake)

add_library(rend_dx12 SHARED
    src/graphics/dxg_crt_startup.cpp
    src/graphics/dxg_exports.def
    src/graphics/dxg_dx12_backend.cpp
    src/graphics/renderer_decimal_scale_data.cpp
    src/resources/rend_dx12.rc
)

add_dependencies(rend_dx12 nr2003_recovered nr_compiled_shaders rts rts_named_imports)

target_compile_features(rend_dx12 PRIVATE cxx_std_17)
target_compile_definitions(rend_dx12 PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN NOMINMAX)
target_compile_options(rend_dx12 PRIVATE /GS- $<$<CONFIG:Release>:/Oi;/Ot;/arch:SSE2>)
target_include_directories(rend_dx12 PRIVATE src src/graphics/shaders)

target_link_libraries(rend_dx12 PRIVATE
    "${NR2003_RTS_IMPORTS}"
    nr_compiled_shaders
    d3d12
    dxgi
    "$<TARGET_FILE:nr2003_recovered>"
    kernel32
    user32
    advapi32
    "ucrt$<$<CONFIG:Debug>:d>"
    "vcruntime$<$<CONFIG:Debug>:d>"
)

target_link_options(rend_dx12 PRIVATE
    "/ENTRY:dxg_crt_dll_entry_10086c2d@12"
    /SUBSYSTEM:WINDOWS
    /INCREMENTAL:NO
    /OPT:REF
    /OPT:NOICF
    /MANIFEST:NO
    /SAFESEH:NO
)

set_target_properties(rend_dx12 PROPERTIES
    WINDOWS_EXPORT_ALL_SYMBOLS FALSE
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/rend_dx12/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/rend_dx12/$<CONFIG>"
)
