# Portable ELF (Linux x86_64/arm64) and Mach-O (macOS arm64/x86_64) data-view rules.
#
# Replaces Win32 COFF symbol publication (tools/publish-coff-views.py) on non-Windows
# platforms by invoking tools/make-portable-data-views.py to emit preprocessed .S
# assembly (and optional .inc top-level __asm__ headers) with exact Itanium C++ ABI
# and Unix C symbols.
#
# All OBJECT libraries are marked EXCLUDE_FROM_ALL so this file can be included
# safely from CMakeLists.txt / cmake/unix_portable.cmake without forcing unfinished
# targets to build until explicitly linked or requested via nr2003_unix_data_views_all.

if(WIN32)
    return()
endif()

enable_language(ASM)
find_package(Python3 REQUIRED COMPONENTS Interpreter)

set(NR2003_PORTABLE_VIEWS_TOOL "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-portable-data-views.py")
set(NR2003_UNIX_VIEWS_OUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/unix-data-views")

function(nr2003_add_unix_data_views name)
    cmake_parse_arguments(ARG "" "MANIFEST;MODULE" "EXTRA_DEPS" ${ARGN})
    if(NOT ARG_MANIFEST)
        message(FATAL_ERROR "nr2003_add_unix_data_views(${name}): MANIFEST is required")
    endif()

    set(_manifest "${CMAKE_CURRENT_SOURCE_DIR}/${ARG_MANIFEST}")
    set(_asm_out "${NR2003_UNIX_VIEWS_OUT_DIR}/${name}.S")
    set(_inc_out "${NR2003_UNIX_VIEWS_OUT_DIR}/${name}.inc")
    set(_module_args)
    if(ARG_MODULE)
        set(_module_args --module "${ARG_MODULE}")
    endif()
    set(_extra_deps)
    foreach(_dep IN LISTS ARG_EXTRA_DEPS)
        list(APPEND _extra_deps "${CMAKE_CURRENT_SOURCE_DIR}/${_dep}")
    endforeach()

    add_custom_command(
        OUTPUT "${_asm_out}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${NR2003_UNIX_VIEWS_OUT_DIR}"
        COMMAND "${Python3_EXECUTABLE}" "${NR2003_PORTABLE_VIEWS_TOOL}"
            "${_manifest}"
            --mode asm
            ${_module_args}
            --output "${_asm_out}"
        DEPENDS "${_manifest}" "${NR2003_PORTABLE_VIEWS_TOOL}" "${CMAKE_CURRENT_LIST_FILE}" ${_extra_deps}
        COMMENT "Generating portable ELF/Mach-O data views: ${name}.S"
        VERBATIM
    )

    add_custom_command(
        OUTPUT "${_inc_out}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${NR2003_UNIX_VIEWS_OUT_DIR}"
        COMMAND "${Python3_EXECUTABLE}" "${NR2003_PORTABLE_VIEWS_TOOL}"
            "${_manifest}"
            --mode asm-inc
            ${_module_args}
            --output "${_inc_out}"
        DEPENDS "${_manifest}" "${NR2003_PORTABLE_VIEWS_TOOL}" "${CMAKE_CURRENT_LIST_FILE}"
        COMMENT "Generating portable C++ __asm__ data-view aliases: ${name}.inc"
        VERBATIM
    )

    set(_target "nr2003_unix_views_${name}")
    add_library(${_target} OBJECT EXCLUDE_FROM_ALL "${_asm_out}")
    set_target_properties(${_target} PROPERTIES
        LINKER_LANGUAGE C
        POSITION_INDEPENDENT_CODE ON
    )

    string(TOUPPER "${name}" _upper)
    set(NR2003_UNIX_VIEWS_${_upper}_TARGET "${_target}" PARENT_SCOPE)
    set(NR2003_UNIX_VIEWS_${_upper}_ASM "${_asm_out}" PARENT_SCOPE)
    set(NR2003_UNIX_VIEWS_${_upper}_INC "${_inc_out}" PARENT_SCOPE)
endfunction()

# Runtime DLLs: rts (librts.so/.dylib) and papyres (libpapyres.so/.dylib)
nr2003_add_unix_data_views(rts           MANIFEST tools/rts-data-views.json EXTRA_DEPS src/runtime/rts_image_data_static.cpp)
nr2003_add_unix_data_views(papyres       MANIFEST tools/papyres-data-views.json)

# Dedicated server (server)
nr2003_add_unix_data_views(server_zero   MANIFEST tools/server-data-views.json MODULE server)
nr2003_add_unix_data_views(server_static MANIFEST tools/server-static-views.json)

# Main executable (NR2003)
nr2003_add_unix_data_views(main_zero     MANIFEST tools/main-data-views.json MODULE main)
nr2003_add_unix_data_views(main_static   MANIFEST tools/main-static-views.json)

# Config utility (optional; config_posix.cpp is standalone on Unix)
nr2003_add_unix_data_views(config_zero   MANIFEST tools/config-data-views.json MODULE config)

# Convenience umbrella target to compile all 7 portable data-view object libraries
add_custom_target(nr2003_unix_data_views_all
    DEPENDS
        nr2003_unix_views_rts
        nr2003_unix_views_papyres
        nr2003_unix_views_server_zero
        nr2003_unix_views_server_static
        nr2003_unix_views_main_zero
        nr2003_unix_views_main_static
        nr2003_unix_views_config_zero
)
