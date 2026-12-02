set(sierra_assets "${CMAKE_CURRENT_SOURCE_DIR}/.local/sierra-build")
set(sierraup_data_headers
    "${sierra_assets}/sierraup-startup-key.inc"
    "${sierra_assets}/sierraup-qualifier-data.inc"
    "${sierra_assets}/sierraup-cursor-data.inc")
set(sierraup_stock "${CMAKE_CURRENT_SOURCE_DIR}/NR_stock/Papyrus/NASCAR Racing 2003 Season/SierraUp.exe")
add_custom_command(OUTPUT ${sierraup_data_headers}
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-component-resources.py"
        --sierraup-startup-data "${sierraup_stock}" "${sierra_assets}"
    DEPENDS tools/make-component-resources.py "${sierraup_stock}"
    VERBATIM)
add_custom_target(nr2003_sierraup_startup_data DEPENDS ${sierraup_data_headers})
add_dependencies(nr2003_recovered nr2003_sierraup_startup_data)
set_property(SOURCE
    src/runtime/sierrapt_crt_initializers.cpp src/runtime/sierraup_startup.cpp src/runtime/sierraup_crt_initializers.cpp
    APPEND PROPERTY INCLUDE_DIRECTORIES "${sierra_assets}")
foreach(component IN ITEMS SierraPt SierraUp)
    if(component STREQUAL "SierraPt")
        set(extension dll)
        # Keep the patcher's private exception types out of the shared archive.
        add_library(SierraPt SHARED
            src/runtime/sierrapt_startup.cpp src/runtime/sierrapt_crt_initializers.cpp
            src/runtime/sierrapt_exports.def)
        target_link_options(SierraPt PRIVATE "/ENTRY:sierrapt_dll_entry_1004ac6c@12")
        target_link_libraries(SierraPt PRIVATE winspool comctl32)
        set_target_properties(SierraPt PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS FALSE)
    else()
        set(extension exe)
        add_executable(SierraUp WIN32 src/runtime/sierraup_startup.cpp)
        target_link_options(SierraUp PRIVATE "/ENTRY:sierraup_crt_entry_0048cc55")
    endif()
    set(stock "${CMAKE_CURRENT_SOURCE_DIR}/NR_stock/Papyrus/NASCAR Racing 2003 Season/${component}.${extension}")
    set(resources "${sierra_assets}/${component}.res")
    add_custom_command(OUTPUT "${resources}"
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-component-resources.py"
            "${stock}" "${resources}"
        DEPENDS tools/make-component-resources.py "${stock}"
        BYPRODUCTS "${resources}.json"
        VERBATIM)
    add_custom_target(${component}_resources DEPENDS "${resources}")
    add_dependencies(${component} ${component}_resources nr2003_recovered)
    target_compile_features(${component} PRIVATE cxx_std_17)
    target_compile_definitions(${component} PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN NOMINMAX _CRT_SECURE_NO_WARNINGS)
    target_compile_options(${component} PRIVATE /GS-)
    target_include_directories(${component} PRIVATE src)
    target_link_libraries(${component} PRIVATE "${resources}" "$<TARGET_FILE:nr2003_recovered>"
        kernel32 user32 gdi32 comdlg32 advapi32 wsock32 version
        "ucrt$<$<CONFIG:Debug>:d>" "vcruntime$<$<CONFIG:Debug>:d>")
    target_link_options(${component} PRIVATE /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /OPT:REF /OPT:NOICF /MANIFEST:NO /SAFESEH:NO)
    set_target_properties(${component} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
        ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/${component}/$<CONFIG>"
        PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/${component}/$<CONFIG>")
endforeach()

# The MSVC export step can leave an empty DLL when an export is missing.
set_target_properties(SierraPt PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${sierra_assets}/$<CONFIG>")
set(sierra_game_dir "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season")
add_custom_command(TARGET SierraPt POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${sierra_game_dir}"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:SierraPt>" "${sierra_game_dir}/SierraPt.dll"
    VERBATIM)

set(bink_stock "${CMAKE_CURRENT_SOURCE_DIR}/NR_stock/Papyrus/NASCAR Racing 2003 Season/binkw32.dll")
set(bink_resources "${CMAKE_CURRENT_SOURCE_DIR}/.local/bink-build/binkw32.res")
add_custom_command(OUTPUT "${bink_resources}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-component-resources.py"
        "${bink_stock}" "${bink_resources}"
    DEPENDS tools/make-component-resources.py "${bink_stock}"
    BYPRODUCTS "${bink_resources}.json"
    VERBATIM)
add_custom_target(binkw32_resources DEPENDS "${bink_resources}")
add_library(binkw32 SHARED src/runtime/bink_crt_startup.cpp src/runtime/bink_exports.def)
add_dependencies(binkw32 binkw32_resources nr2003_recovered)
target_compile_features(binkw32 PRIVATE cxx_std_17)
target_compile_definitions(binkw32 PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN NOMINMAX)
target_compile_options(binkw32 PRIVATE /GS-)
target_link_libraries(binkw32 PRIVATE "${bink_resources}" "$<TARGET_FILE:nr2003_recovered>"
    kernel32 user32 gdi32 winmm dxguid
    "ucrt$<$<CONFIG:Debug>:d>" "vcruntime$<$<CONFIG:Debug>:d>")
target_link_options(binkw32 PRIVATE "/ENTRY:bink_dll_entry_3002c325@12" /BASE:0x30000000
    /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /OPT:REF /OPT:NOICF /MANIFEST:NO /SAFESEH:NO)
set_target_properties(binkw32 PROPERTIES
    LINKER_LANGUAGE CXX WINDOWS_EXPORT_ALL_SYMBOLS FALSE
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/binkw32/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/binkw32/$<CONFIG>")
