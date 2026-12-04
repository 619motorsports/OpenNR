set(NR2003_OGGENC_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/.local/oggenc-build/source")
set(NR2003_OGGENC_FRONTEND "${NR2003_OGGENC_SOURCE_DIR}/vorbis-tools-1.0rc2/oggenc")
set(NR2003_OGGENC_OGG "${NR2003_OGGENC_SOURCE_DIR}/libogg-1.0rc2")
set(NR2003_OGGENC_VORBIS "${NR2003_OGGENC_SOURCE_DIR}/libvorbis-1.0rc2")
set(NR2003_OGGENC_SOURCES "${NR2003_OGGENC_OGG}/src/bitwise.c" "${NR2003_OGGENC_OGG}/src/framing.c")
foreach(unit IN ITEMS oggenc audio encode getopt getopt1 platform utf8)
    list(APPEND NR2003_OGGENC_SOURCES "${NR2003_OGGENC_FRONTEND}/${unit}.c")
endforeach()
foreach(unit IN ITEMS analysis bitbuffer block codebook envelope floor0 floor1 info lpc lsp
        mapping0 mdct psy registry res0 sharedbook smallft synthesis time0 vorbisenc window)
    list(APPEND NR2003_OGGENC_SOURCES "${NR2003_OGGENC_VORBIS}/lib/${unit}.c")
endforeach()
set(NR2003_VORBIS_SUBMODULE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/vorbis")
set(NR2003_OGGENC_SOURCE_DEPENDS tools/make-oggenc-sources.cmake)
if(EXISTS "${NR2003_VORBIS_SUBMODULE_DIR}/lib/os.h")
    list(APPEND NR2003_OGGENC_SOURCE_DEPENDS "${NR2003_VORBIS_SUBMODULE_DIR}/lib/os.h")
endif()
add_custom_command(OUTPUT ${NR2003_OGGENC_SOURCES}
    COMMAND "${CMAKE_COMMAND}" "-DSOURCE_DIR=${NR2003_OGGENC_SOURCE_DIR}"
        "-DVORBIS_SUBMODULE_DIR=${NR2003_VORBIS_SUBMODULE_DIR}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-oggenc-sources.cmake"
    COMMAND "${CMAKE_COMMAND}" -E touch_nocreate ${NR2003_OGGENC_SOURCES}
    DEPENDS ${NR2003_OGGENC_SOURCE_DEPENDS}
    VERBATIM)
add_executable(oggenc ${NR2003_OGGENC_SOURCES})
target_include_directories(oggenc PRIVATE "${NR2003_OGGENC_FRONTEND}"
    "${NR2003_OGGENC_OGG}/include" "${NR2003_OGGENC_VORBIS}/include")
target_compile_definitions(oggenc PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX _USE_32BIT_TIME_T
    _CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_WARNINGS)
target_compile_options(oggenc PRIVATE /arch:IA32 /fp:precise)
target_link_options(oggenc PRIVATE /INCREMENTAL:NO /MANIFEST:NO)
set_target_properties(oggenc PROPERTIES
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/oggenc/$<CONFIG>")

set(NR2003_PREBUILT_DXC_BIN_DIR "" CACHE PATH
    "Directory containing prebuilt dxcompiler.dll and dxil.dll (skips building DXC from source)")
set(NR2003_DXC_SUBMODULE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/DirectXShaderCompiler")
set(NR2003_SHADER_DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season")

if(NR2003_PREBUILT_DXC_BIN_DIR
    AND EXISTS "${NR2003_PREBUILT_DXC_BIN_DIR}/dxcompiler.dll"
    AND EXISTS "${NR2003_PREBUILT_DXC_BIN_DIR}/dxil.dll")
    set(NR2003_SHADER_OUTPUTS
        "${NR2003_PREBUILT_DXC_BIN_DIR}/dxcompiler.dll"
        "${NR2003_PREBUILT_DXC_BIN_DIR}/dxil.dll")
    add_custom_target(shader_libraries ALL
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${NR2003_SHADER_DESTINATION}"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different ${NR2003_SHADER_OUTPUTS} "${NR2003_SHADER_DESTINATION}"
        DEPENDS ${NR2003_SHADER_OUTPUTS}
        VERBATIM)
else()
    set(NR2003_SHADER_WORK "${CMAKE_CURRENT_SOURCE_DIR}/.local/dxc-build")
    set(NR2003_SHADER_STAMP "${NR2003_SHADER_WORK}/libraries.stamp")
    set(NR2003_SHADER_OUTPUTS
        "${NR2003_SHADER_WORK}/build/Release/bin/dxcompiler.dll"
        "${NR2003_SHADER_WORK}/build/Release/bin/dxil.dll")
    add_custom_command(OUTPUT ${NR2003_SHADER_OUTPUTS} "${NR2003_SHADER_STAMP}"
        COMMAND "${CMAKE_COMMAND}" "-DWORK_DIR=${NR2003_SHADER_WORK}"
            "-DSOURCE_DIR=${NR2003_DXC_SUBMODULE_DIR}"
            "-DGENERATOR=${CMAKE_GENERATOR}" "-DVS_INSTANCE=${CMAKE_GENERATOR_INSTANCE}"
            "-DPYTHON=${Python3_EXECUTABLE}" -P "${CMAKE_CURRENT_SOURCE_DIR}/tools/build-shader-libraries.cmake"
        COMMAND "${CMAKE_COMMAND}" -E touch_nocreate ${NR2003_SHADER_OUTPUTS}
        COMMAND "${CMAKE_COMMAND}" -E touch "${NR2003_SHADER_STAMP}"
        DEPENDS tools/build-shader-libraries.cmake tools/dxc-resource-version/version.inc
        VERBATIM)
    add_custom_target(shader_libraries ALL
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${NR2003_SHADER_DESTINATION}"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different ${NR2003_SHADER_OUTPUTS} "${NR2003_SHADER_DESTINATION}"
        DEPENDS ${NR2003_SHADER_OUTPUTS} "${NR2003_SHADER_STAMP}"
        VERBATIM)
endif()

if(CMAKE_GENERATOR MATCHES "^Visual Studio")
    # Visual Studio also scans these generated objects without an active configuration.
    foreach(target IN ITEMS nr2003_recovered nr2003_transport_rts_compat)
        get_target_property(sources "${target}" SOURCES)
        foreach(source IN LISTS sources)
            if(source MATCHES "/\\$<CONFIG>/[^/]+\\.obj$")
                string(REPLACE "/$<CONFIG>/" "/" configless "${source}")
                set_source_files_properties("${configless}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
            endif()
        endforeach()
    endforeach()
endif()
