# OpenNR2003 Vulkan 1.2 Renderer DLL (rend_vk.dll)
#
# Include from the top-level CMakeLists.txt via:
#   include(cmake/rend_vk.cmake)
#
# Reuses all shared dxg_*.cpp translation units from nr2003_recovered, swapping
# dxg_vk_backend.cpp in for dxg_d3d9_backend.cpp and linking nr_compiled_shaders
# (embedded SM 6.0 SPIR-V blobs). Loads vulkan-1.dll dynamically at runtime so
# zero external Vulkan SDK installation is required at build time.

add_library(rend_vk SHARED
    src/graphics/dxg_crt_startup.cpp
    src/graphics/dxg_exports.def
    src/graphics/dxg_vk_backend.cpp
    src/graphics/renderer_decimal_scale_data.cpp
    src/resources/rend_vk.rc)
add_dependencies(rend_vk nr2003_recovered nr_compiled_shaders rts rts_named_imports)
target_compile_features(rend_vk PRIVATE cxx_std_17)
target_compile_definitions(rend_vk PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN NOMINMAX)
target_compile_options(rend_vk PRIVATE /GS- $<$<CONFIG:Release>:/Oi;/Ot;/arch:SSE2>)
target_include_directories(rend_vk PRIVATE src)
target_link_libraries(rend_vk PRIVATE
    "${NR2003_RTS_IMPORTS}"
    nr_compiled_shaders
    "$<TARGET_FILE:nr2003_recovered>"
    kernel32 user32 gdi32 advapi32
    "ucrt$<$<CONFIG:Debug>:d>" "vcruntime$<$<CONFIG:Debug>:d>")
target_link_options(rend_vk PRIVATE "/ENTRY:dxg_crt_dll_entry_10086c2d@12"
    /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /OPT:REF /OPT:NOICF /MANIFEST:NO /SAFESEH:NO)
set_target_properties(rend_vk PROPERTIES
    WINDOWS_EXPORT_ALL_SYMBOLS FALSE
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/rend_vk/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/rend_vk/$<CONFIG>")
