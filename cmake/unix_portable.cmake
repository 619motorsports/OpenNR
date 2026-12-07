# OpenNR2003 Native Portable Targets for Linux and macOS (Vulkan / MoltenVK + SDL3)
#
# Included from top-level CMakeLists.txt on non-Windows platforms (if(NOT WIN32)).
# Builds:
#   - nr2003_config (config executable, Vulkan-only via SDL3)
#   - rend_vk       (librend_vk.so on Linux / librend_vk.dylib on macOS)
#   - validate      (portable track/asset validator)
#   - oggenc        (Ogg Vorbis encoder when third_party/vorbis is present)

if(CMAKE_CONFIGURATION_TYPES)
    set(NR2003_UNIX_STAGE_DIR "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/OpenNR2003")
else()
    set(NR2003_UNIX_STAGE_DIR "${CMAKE_CURRENT_BINARY_DIR}/OpenNR2003")
endif()

# ---------------------------------------------------------------------------
# 1. Vulkan-only cross-platform configuration utility (config)
# ---------------------------------------------------------------------------
add_executable(nr2003_config
    src/menus/config_posix.cpp
)
target_compile_features(nr2003_config PRIVATE cxx_std_17)
target_include_directories(nr2003_config PRIVATE
    src
    src/menus
    src/platform
)
target_link_libraries(nr2003_config PRIVATE
    SDL3::SDL3-static
)
set_target_properties(nr2003_config PROPERTIES
    OUTPUT_NAME config
    RUNTIME_OUTPUT_DIRECTORY "${NR2003_UNIX_STAGE_DIR}"
)
if(APPLE)
    set_target_properties(nr2003_config PROPERTIES
        BUILD_RPATH "@executable_path"
        INSTALL_RPATH "@executable_path"
    )
else()
    set_target_properties(nr2003_config PROPERTIES
        BUILD_RPATH "$ORIGIN"
        INSTALL_RPATH "$ORIGIN"
    )
endif()

# ---------------------------------------------------------------------------
# 2. Vulkan 1.2 / MoltenVK renderer shared library (librend_vk.so / .dylib)
# ---------------------------------------------------------------------------
add_library(rend_vk SHARED
    src/graphics/dxg_vk_backend.cpp
)
add_dependencies(rend_vk nr_compiled_shaders)
target_compile_features(rend_vk PRIVATE cxx_std_17)
target_include_directories(rend_vk PRIVATE
    src
    src/graphics
    src/platform
)
target_link_libraries(rend_vk PRIVATE
    nr_compiled_shaders
    SDL3::SDL3-static
    ${CMAKE_DL_LIBS}
)
set_target_properties(rend_vk PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${NR2003_UNIX_STAGE_DIR}"
    RUNTIME_OUTPUT_DIRECTORY "${NR2003_UNIX_STAGE_DIR}"
)

if(APPLE)
    set(OPENNR_MOLTENVK_PATH "" CACHE FILEPATH
        "Path to libMoltenVK.dylib (or directory containing it) for macOS runtime bundling")

    set(_nr_moltenvk_dylib "")
    if(OPENNR_MOLTENVK_PATH)
        if(IS_DIRECTORY "${OPENNR_MOLTENVK_PATH}")
            if(EXISTS "${OPENNR_MOLTENVK_PATH}/libMoltenVK.dylib")
                set(_nr_moltenvk_dylib "${OPENNR_MOLTENVK_PATH}/libMoltenVK.dylib")
            endif()
        elseif(EXISTS "${OPENNR_MOLTENVK_PATH}")
            set(_nr_moltenvk_dylib "${OPENNR_MOLTENVK_PATH}")
        endif()
    elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/third_party/MoltenVK/Package/Release/MoltenVK/dynamic/dylib/macOS/libMoltenVK.dylib")
        set(_nr_moltenvk_dylib "${CMAKE_CURRENT_SOURCE_DIR}/third_party/MoltenVK/Package/Release/MoltenVK/dynamic/dylib/macOS/libMoltenVK.dylib")
    endif()

    set_target_properties(rend_vk PROPERTIES
        MACOSX_RPATH ON
        INSTALL_NAME_DIR "@rpath"
        BUILD_RPATH "@loader_path;@executable_path"
        INSTALL_RPATH "@loader_path;@executable_path"
    )

    if(_nr_moltenvk_dylib)
        message(STATUS "Bundling MoltenVK dylib alongside librend_vk.dylib: ${_nr_moltenvk_dylib}")
        target_compile_definitions(rend_vk PRIVATE
            OPENNR_MOLTENVK_PATH="@loader_path/libMoltenVK.dylib"
        )
        add_custom_command(TARGET rend_vk POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E make_directory "${NR2003_UNIX_STAGE_DIR}"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "${_nr_moltenvk_dylib}"
                "${NR2003_UNIX_STAGE_DIR}/libMoltenVK.dylib"
            COMMENT "Copying libMoltenVK.dylib into ${NR2003_UNIX_STAGE_DIR}"
            VERBATIM
        )
    else()
        message(STATUS "OPENNR_MOLTENVK_PATH not found at configure time; librend_vk.dylib will search @loader_path/libMoltenVK.dylib and system Vulkan paths at runtime.")
    endif()
else()
    set_target_properties(rend_vk PROPERTIES
        BUILD_RPATH "$ORIGIN"
        INSTALL_RPATH "$ORIGIN"
    )
endif()

# ---------------------------------------------------------------------------
# 3. Portable track/asset validator (validate)
# ---------------------------------------------------------------------------
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/core/validate.cpp")
    set(_nr_validate_src "src/core/validate.cpp")
elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/validate.cpp")
    set(_nr_validate_src "src/runtime/validate.cpp")
else()
    set(_nr_validate_src "")
endif()

if(_nr_validate_src)
    add_executable(validate "${_nr_validate_src}")
    target_compile_features(validate PRIVATE cxx_std_17)
    target_include_directories(validate PRIVATE src src/platform)
    set_target_properties(validate PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${NR2003_UNIX_STAGE_DIR}"
    )
endif()

# ---------------------------------------------------------------------------
# 4. Portable Ogg Vorbis encoder (oggenc) when third_party/vorbis is present
# ---------------------------------------------------------------------------
option(NR2003_BUILD_OGGENC "Build oggenc on Linux/macOS when third_party/vorbis is initialized" ON)
set(NR2003_VORBIS_SUBMODULE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/vorbis")

if(NR2003_BUILD_OGGENC AND EXISTS "${NR2003_VORBIS_SUBMODULE_DIR}/lib/os.h")
    set(NR2003_OGGENC_SOURCE_DIR "${CMAKE_CURRENT_BINARY_DIR}/oggenc-build/source")
    set(NR2003_OGGENC_FRONTEND "${NR2003_OGGENC_SOURCE_DIR}/vorbis-tools-1.0rc2/oggenc")
    set(NR2003_OGGENC_OGG "${NR2003_OGGENC_SOURCE_DIR}/libogg-1.0rc2")
    set(NR2003_OGGENC_VORBIS "${NR2003_OGGENC_SOURCE_DIR}/libvorbis-1.0rc2")
    set(NR2003_OGGENC_UNIX_INC "${CMAKE_CURRENT_BINARY_DIR}/oggenc-build/unix_include")

    file(MAKE_DIRECTORY "${NR2003_OGGENC_UNIX_INC}/ogg")
    file(WRITE "${NR2003_OGGENC_UNIX_INC}/ogg/config_types.h"
"#ifndef __CONFIG_TYPES_H__
#define __CONFIG_TYPES_H__
#include <stdint.h>
typedef int16_t  ogg_int16_t;
typedef uint16_t ogg_uint16_t;
typedef int32_t  ogg_int32_t;
typedef uint32_t ogg_uint32_t;
typedef int64_t  ogg_int64_t;
#endif
")

    set(NR2003_OGGENC_SOURCES
        "${NR2003_OGGENC_OGG}/src/bitwise.c"
        "${NR2003_OGGENC_OGG}/src/framing.c"
    )
    foreach(unit IN ITEMS oggenc audio encode getopt getopt1 platform utf8)
        list(APPEND NR2003_OGGENC_SOURCES "${NR2003_OGGENC_FRONTEND}/${unit}.c")
    endforeach()
    foreach(unit IN ITEMS analysis bitbuffer block codebook envelope floor0 floor1 info lpc lsp
            mapping0 mdct psy registry res0 sharedbook smallft synthesis time0 vorbisenc window)
        list(APPEND NR2003_OGGENC_SOURCES "${NR2003_OGGENC_VORBIS}/lib/${unit}.c")
    endforeach()

    add_custom_command(OUTPUT ${NR2003_OGGENC_SOURCES}
        COMMAND "${CMAKE_COMMAND}"
            "-DSOURCE_DIR=${NR2003_OGGENC_SOURCE_DIR}"
            "-DVORBIS_SUBMODULE_DIR=${NR2003_VORBIS_SUBMODULE_DIR}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-oggenc-sources.cmake"
        COMMAND "${CMAKE_COMMAND}" -E touch_nocreate ${NR2003_OGGENC_SOURCES}
        DEPENDS tools/make-oggenc-sources.cmake "${NR2003_VORBIS_SUBMODULE_DIR}/lib/os.h"
        VERBATIM
    )

    add_executable(oggenc ${NR2003_OGGENC_SOURCES})
    target_include_directories(oggenc PRIVATE
        "${NR2003_OGGENC_UNIX_INC}"
        "${NR2003_OGGENC_FRONTEND}"
        "${NR2003_OGGENC_OGG}/include"
        "${NR2003_OGGENC_VORBIS}/include"
        "${NR2003_OGGENC_VORBIS}/lib"
    )
    target_compile_definitions(oggenc PRIVATE
        VERSION="1.0rc2"
        HAVE_STDINT_H=1
    )
    if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
        target_compile_options(oggenc PRIVATE
            -w
            -Wno-implicit-function-declaration
            -Wno-int-conversion
            -Wno-incompatible-pointer-types
        )
    endif()
    target_link_libraries(oggenc PRIVATE m)
    set_target_properties(oggenc PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${NR2003_UNIX_STAGE_DIR}"
    )
endif()

# ---------------------------------------------------------------------------
# 5. Portable ELF/Mach-O data views, audio codecs, RTS, RenderServer, and
#    native LP64 game executables (server, NR2003)
# ---------------------------------------------------------------------------
include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/unix_data_views.cmake")
include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/unix_codecs.cmake")
include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/unix_rts_rendserv.cmake")
include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/unix_game_targets.cmake")
