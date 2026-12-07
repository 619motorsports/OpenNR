# OpenNR2003 Native LP64 Audio Codecs (ogg, vorbis, vorbisfile) & Resource Library (PapyRes)
# for Linux (x86_64) and macOS (arm64).
#
# Included from cmake/unix_portable.cmake on non-Windows platforms (if(NOT WIN32)).

if(NOT DEFINED NR2003_UNIX_STAGE_DIR)
    if(CMAKE_CONFIGURATION_TYPES)
        set(NR2003_UNIX_STAGE_DIR "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/OpenNR2003")
    else()
        set(NR2003_UNIX_STAGE_DIR "${CMAKE_CURRENT_BINARY_DIR}/OpenNR2003")
    endif()
endif()

function(_nr2003_configure_unix_shared_lib target_name output_name)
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
# 1. libogg (libogg.so / libogg.dylib)
# ---------------------------------------------------------------------------
add_library(ogg SHARED
    src/runtime/ogg_bitpack.cpp
    src/runtime/ogg_framing.cpp
    src/runtime/ogg_module.cpp
)
target_compile_features(ogg PRIVATE cxx_std_17)
target_include_directories(ogg PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime"
)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
    target_compile_options(ogg PRIVATE -Wall -Wextra)
endif()
_nr2003_configure_unix_shared_lib(ogg ogg)

# ---------------------------------------------------------------------------
# 2. libvorbis (libvorbis.so / libvorbis.dylib)
# ---------------------------------------------------------------------------
add_library(vorbis SHARED
    src/runtime/vorbis/info.cpp
    src/runtime/vorbis/block.cpp
    src/runtime/vorbis/analysis.cpp
    src/runtime/vorbis/synthesis.cpp
    src/runtime/vorbis/codebook.cpp
    src/runtime/vorbis/sharedbook.cpp
    src/runtime/vorbis/bitbuffer.cpp
    src/runtime/vorbis/registry.cpp
    src/runtime/vorbis/time0.cpp
    src/runtime/vorbis/floor0.cpp
    src/runtime/vorbis/floor1.cpp
    src/runtime/vorbis/res0.cpp
    src/runtime/vorbis/mapping0.cpp
    src/runtime/vorbis/mdct.cpp
    src/runtime/vorbis/smallft.cpp
    src/runtime/vorbis/window.cpp
    src/runtime/vorbis/lpc.cpp
    src/runtime/vorbis/lsp.cpp
    src/runtime/vorbis/envelope.cpp
    src/runtime/vorbis/psy.cpp
)
target_compile_features(vorbis PRIVATE cxx_std_17)
target_include_directories(vorbis
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/vorbis"
)
target_link_libraries(vorbis
    PUBLIC ogg
    PRIVATE m
)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
    target_compile_options(vorbis PRIVATE
        -Wno-unused-parameter
        -Wno-unused-variable
        -Wno-sign-compare
        -Wno-write-strings
    )
endif()
_nr2003_configure_unix_shared_lib(vorbis vorbis)

# ---------------------------------------------------------------------------
# 3. libvorbisfile (libvorbisfile.so / libvorbisfile.dylib)
# ---------------------------------------------------------------------------
add_library(vorbisfile SHARED
    src/runtime/vorbisfile_stream.cpp
    src/runtime/vorbisfile_metadata.cpp
    src/runtime/vorbisfile_seek.cpp
    src/runtime/vorbisfile_fp.cpp
)
target_compile_features(vorbisfile PRIVATE cxx_std_17)
target_include_directories(vorbisfile PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime"
)
target_link_libraries(vorbisfile
    PUBLIC vorbis ogg
    PRIVATE m
)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
    target_compile_options(vorbisfile PRIVATE -Wall -Wextra)
endif()
_nr2003_configure_unix_shared_lib(vorbisfile vorbisfile)

# ---------------------------------------------------------------------------
# 4. libPapyRes (libPapyRes.so / libPapyRes.dylib)
# ---------------------------------------------------------------------------
add_library(PapyRes SHARED
    src/platform/papyres_portable.cpp
)
add_library(papyres ALIAS PapyRes)
target_compile_features(PapyRes PRIVATE cxx_std_17)
target_include_directories(PapyRes PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src/platform"
)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
    target_compile_options(PapyRes PRIVATE -Wall -Wextra)
endif()
_nr2003_configure_unix_shared_lib(PapyRes PapyRes)
