add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/wsock32_legacy.lib"
    COMMAND "${CMAKE_AR}" /nologo /machine:x86
        "/def:${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/wsock32_legacy.def"
        "/out:${CMAKE_CURRENT_BINARY_DIR}/wsock32_legacy.lib"
    DEPENDS src/runtime/wsock32_legacy.def
    VERBATIM)
add_custom_target(wsock32_legacy_imports DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/wsock32_legacy.lib")
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/dinput_legacy.lib"
    COMMAND "${CMAKE_AR}" /nologo /machine:x86
        "/def:${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/dinput_legacy.def"
        "/out:${CMAKE_CURRENT_BINARY_DIR}/dinput_legacy.lib"
    DEPENDS src/runtime/dinput_legacy.def
    VERBATIM)
add_custom_target(dinput_legacy_imports DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/dinput_legacy.lib")
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/msvcrt_legacy.lib"
    COMMAND "${CMAKE_AR}" /nologo /machine:x86
        "/def:${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/msvcrt_legacy.def"
        "/out:${CMAKE_CURRENT_BINARY_DIR}/msvcrt_legacy.lib"
    DEPENDS src/runtime/msvcrt_legacy.def
    VERBATIM)
add_custom_target(msvcrt_legacy_imports DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/msvcrt_legacy.lib")
set(NR2003_RTS_EXPORTS "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/rts_exports.def")
set(NR2003_RTS_IMPORTS "${CMAKE_CURRENT_BINARY_DIR}/rts_named.lib")
set(NR2003_RTS_IMPORT_DEF "${CMAKE_CURRENT_BINARY_DIR}/rts_named.def")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${NR2003_RTS_EXPORTS}")
file(READ "${NR2003_RTS_EXPORTS}" rts_exports)
# Keep named imports in consumers, while the DLL publishes explicit ordinals.
string(REGEX REPLACE "(\n[ \t]+[^= \t\r\n]+)(=[^ \t\r\n]+)?[ \t]+@[0-9]+" "\\1" rts_named_exports "${rts_exports}")
file(GENERATE OUTPUT "${NR2003_RTS_IMPORT_DEF}" CONTENT "${rts_named_exports}")
add_custom_command(OUTPUT "${NR2003_RTS_IMPORTS}"
    COMMAND "${CMAKE_AR}" /nologo /machine:x86
        "/def:${NR2003_RTS_IMPORT_DEF}" "/out:${NR2003_RTS_IMPORTS}"
    DEPENDS "${NR2003_RTS_IMPORT_DEF}"
    VERBATIM)
add_custom_target(rts_named_imports DEPENDS "${NR2003_RTS_IMPORTS}")
