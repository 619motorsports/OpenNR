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
    add_executable(${executable} WIN32
        "${NR2003_${module}_CLASS_EXPORT_OBJECT}" "src/core/${module}_exports.def")
    add_dependencies(${executable} ${executable}_resources nr2003_recovered rts rts_named_imports
        dinput_legacy_imports msvcrt_legacy_imports wsock32_legacy_imports d3d8_legacy_imports binkw32_imports)
    target_link_options(${executable} PRIVATE "/ENTRY:${NR2003_${module}_ENTRY}"
        /INCREMENTAL:NO /OPT:REF /OPT:NOICF /MANIFEST:NO /SAFESEH:NO
        "/alternatename:__imp__DirectInputCreateA@16=__imp__DirectInputCreateA")
    target_link_libraries(${executable} PRIVATE "${resources}" "$<TARGET_FILE:nr2003_recovered>"
        "${NR2003_RTS_IMPORTS}" "${CMAKE_CURRENT_BINARY_DIR}/msvcrt_legacy.lib"
        "${CMAKE_CURRENT_BINARY_DIR}/dinput_legacy.lib" "${CMAKE_CURRENT_BINARY_DIR}/wsock32_legacy.lib"
        "${NR2003_D3D8_IMPORTS}" "${NR2003_BINKW32_IMPORTS}" vorbisfile
        kernel32 user32 gdi32 winmm advapi32 shell32 ole32 comdlg32 comctl32 version shlwapi imm32
        tapi32 dxguid opengl32 glu32 ddraw dsound uuid wsock32
        "ucrt$<$<CONFIG:Debug>:d>" "vcruntime$<$<CONFIG:Debug>:d>" "msvcrt$<$<CONFIG:Debug>:d>" oldnames)
    set_target_properties(${executable} PROPERTIES
        LINKER_LANGUAGE CXX OUTPUT_NAME "${output_name}" ENABLE_EXPORTS TRUE
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
        ARCHIVE_OUTPUT_DIRECTORY "${local_directory}/$<CONFIG>"
        PDB_OUTPUT_DIRECTORY "${local_directory}/$<CONFIG>")
endforeach()
