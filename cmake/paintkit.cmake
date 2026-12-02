foreach(plugin IN ITEMS script filetool play50 sprstuff)
    set(stock "NR_stock/Papyrus/NASCAR Racing 2003 Season/paintkit/${plugin}.dll")
    set(bundle "${CMAKE_CURRENT_SOURCE_DIR}/.local/paintkit-${plugin}-build/${plugin}.res")
    add_custom_command(OUTPUT "${bundle}"
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-component-resources.py"
            "${CMAKE_CURRENT_SOURCE_DIR}/${stock}" "${bundle}"
        DEPENDS tools/make-component-resources.py "${stock}"
        BYPRODUCTS "${bundle}.json"
        VERBATIM)
    add_custom_target(${plugin}_resources DEPENDS "${bundle}")
    set(NR2003_${plugin}_RESOURCES "${bundle}")
endforeach()

add_library(convert SHARED src/menus/paintkit_convert.cpp)
add_library(soundext SHARED src/menus/paintkit_soundext.cpp)
add_library(script SHARED
    src/menus/paintkit_script_subscriber.cpp
    src/menus/paintkit_script_strings.cpp
    src/menus/paintkit_script_vm.cpp
    src/menus/paintkit_script_vm_integer.cpp
    src/menus/paintkit_script_vm_string.cpp
    "${NR2003_SCRIPT_FLOAT_OBJECT}")
add_library(filetool SHARED src/menus/paintkit_filetool_directory.cpp "${NR2003_FILETOOL_OBJECT}")
add_dependencies(script script_resources)
add_dependencies(filetool filetool_resources)
target_include_directories(script PRIVATE src)
target_compile_definitions(filetool PRIVATE _CRT_SECURE_NO_WARNINGS)
target_link_libraries(script PRIVATE "${NR2003_script_RESOURCES}")
target_link_libraries(filetool PRIVATE "${NR2003_filetool_RESOURCES}" user32)
foreach(plugin IN ITEMS convert soundext script filetool)
    target_sources(${plugin} PRIVATE src/menus/paintkit_subscriber_exports.def)
    target_compile_features(${plugin} PRIVATE cxx_std_17)
    target_compile_definitions(${plugin} PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
    target_compile_options(${plugin} PRIVATE /W4 /WX /EHsc /GR-)
    target_link_options(${plugin} PRIVATE /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /MANIFEST:NO)
    set_target_properties(${plugin} PROPERTIES
        MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season/paintkit"
        ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>"
        PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>")
endforeach()
target_link_libraries(soundext PRIVATE winmm)

add_library(play50 SHARED
    src/menus/paintkit_play50_module.cpp
    src/menus/paintkit_play50_exports.def
    ${NR2003_PLAY50_SOURCES}
    "${NR2003_PLAY50_RESOURCES_OBJECT}" "${NR2003_PLAY50_VIEW_OBJECT}")
add_dependencies(play50 play50_resources)
target_compile_features(play50 PRIVATE cxx_std_17)
target_compile_definitions(play50 PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
target_compile_options(play50 PRIVATE /W4 /WX /EHsc /GR-)
target_link_options(play50 PRIVATE /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /MANIFEST:NO)
target_link_libraries(play50 PRIVATE "${NR2003_play50_RESOURCES}" gdi32 winmm)
set_target_properties(play50 PROPERTIES
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season/paintkit"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>")

enable_language(C)

set(NR2003_IJG_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.local/paintkit-ijg")
set(NR2003_IJG_SOURCES)
set(NR2003_IJG_ARCHIVE_MEMBERS)
foreach(unit IN ITEMS jcomapi jutils jerror jmemmgr jmemnobs jdapimin jdapistd jdmaster
        jdinput jdmarker jdhuff jdphuff jdmainct jdcoefct jdpostct jddctmgr jidctfst
        jidctflt jidctint jidctred jdsample jdcolor jquant1 jquant2 jdmerge)
    list(APPEND NR2003_IJG_SOURCES "${NR2003_IJG_ROOT}/jpeg-6a/${unit}.c")
    list(APPEND NR2003_IJG_ARCHIVE_MEMBERS "jpeg-6a/${unit}.c")
endforeach()
set(NR2003_IJG_ENCODE_SOURCES)
foreach(unit IN ITEMS jcapimin jcapistd jcinit jcmaster jcmarker jcmainct jcprepct jccoefct
        jccolor jcsample jcdctmgr jchuff jcphuff jfdctint jfdctfst jfdctflt jcparam)
    list(APPEND NR2003_IJG_ENCODE_SOURCES "${NR2003_IJG_ROOT}/jpeg-6a/${unit}.c")
    list(APPEND NR2003_IJG_ARCHIVE_MEMBERS "jpeg-6a/${unit}.c")
endforeach()
add_custom_command(OUTPUT ${NR2003_IJG_SOURCES} ${NR2003_IJG_ENCODE_SOURCES} "${NR2003_IJG_ROOT}/jpeg-6a/jconfig.h"
    COMMAND "${CMAKE_COMMAND}" "-DSOURCE_DIR=${NR2003_IJG_ROOT}"
        "-DSOURCE_FILES=${NR2003_IJG_ARCHIVE_MEMBERS}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-ijg-decoder.cmake"
    COMMAND "${CMAKE_COMMAND}" -E touch_nocreate ${NR2003_IJG_SOURCES} ${NR2003_IJG_ENCODE_SOURCES}
    DEPENDS tools/make-ijg-decoder.cmake
    VERBATIM)
add_custom_target(paintkit_ijg_sources DEPENDS ${NR2003_IJG_SOURCES} ${NR2003_IJG_ENCODE_SOURCES}
    "${NR2003_IJG_ROOT}/jpeg-6a/jconfig.h")
add_library(spriteeng_ijg OBJECT EXCLUDE_FROM_ALL ${NR2003_IJG_SOURCES} src/menus/paintkit_spriteeng_jpeg.cpp)
add_dependencies(spriteeng_ijg paintkit_ijg_sources)
target_include_directories(spriteeng_ijg PRIVATE "${NR2003_IJG_ROOT}/jpeg-6a")
target_compile_definitions(spriteeng_ijg PRIVATE _CRT_SECURE_NO_WARNINGS)
target_compile_features(spriteeng_ijg PRIVATE cxx_std_17)
target_compile_options(spriteeng_ijg PRIVATE /Zp4 /arch:IA32 /fp:precise)
target_sources(nr2003_recovered PRIVATE $<TARGET_OBJECTS:spriteeng_ijg>)

add_library(sprstuff_ijg_encode OBJECT EXCLUDE_FROM_ALL ${NR2003_IJG_ENCODE_SOURCES})
add_dependencies(sprstuff_ijg_encode paintkit_ijg_sources)
target_include_directories(sprstuff_ijg_encode PRIVATE "${NR2003_IJG_ROOT}/jpeg-6a")
target_compile_definitions(sprstuff_ijg_encode PRIVATE _CRT_SECURE_NO_WARNINGS)
target_compile_options(sprstuff_ijg_encode PRIVATE /Zp4 /arch:IA32 /fp:precise)

add_library(spriteeng SHARED
    src/menus/paintkit_spriteeng_plugin.cpp
    src/menus/paintkit_subscriber_exports.def
    ${NR2003_SPRITEENG_SOURCES}
    $<TARGET_OBJECTS:spriteeng_ijg>)
target_compile_features(spriteeng PRIVATE cxx_std_17)
target_compile_definitions(spriteeng PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
target_compile_options(spriteeng PRIVATE /W4 /WX /EHsc /GR-)
target_link_options(spriteeng PRIVATE /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /MANIFEST:NO)
add_dependencies(spriteeng paintkit_spriteeng_views)
target_link_libraries(spriteeng PRIVATE "${NR2003_SPRITEENG_VIEWS_OBJECT}")
set_target_properties(spriteeng PROPERTIES
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season/paintkit"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>")

set(NR2003_VECTORGFX_OBJECTS "${NR2003_VECTORGFX_GEOMETRY_OBJECT}" "${NR2003_VECTORGFX_SUBDIVISION_OBJECT}")
foreach(unit IN ITEMS records draw fill stroke)
    set(object "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>/vectorgfx-${unit}.obj")
    paintkit_x87_object("${object}" "src/menus/paintkit_vectorgfx_${unit}.cpp" dll)
    list(APPEND NR2003_VECTORGFX_OBJECTS "${object}")
endforeach()
add_custom_target(paintkit_vectorgfx_objects DEPENDS ${NR2003_VECTORGFX_OBJECTS})
add_library(vectorgfx SHARED
    src/menus/paintkit_vectorgfx_plugin.cpp
    src/menus/paintkit_vectorgfx_raster.cpp
    src/menus/paintkit_vectorgfx_state.cpp
    src/menus/paintkit_subscriber_exports.def)
target_compile_features(vectorgfx PRIVATE cxx_std_17)
target_compile_definitions(vectorgfx PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
target_compile_options(vectorgfx PRIVATE /W4 /WX /EHsc /GR-)
target_link_options(vectorgfx PRIVATE /INCREMENTAL:NO /MANIFEST:NO /SUBSYSTEM:WINDOWS)
add_dependencies(vectorgfx paintkit_vectorgfx_objects)
target_link_libraries(vectorgfx PRIVATE ${NR2003_VECTORGFX_OBJECTS})
set_target_properties(vectorgfx PROPERTIES
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season/paintkit"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>")

set(NR2003_SPRSTUFF_X87_OBJECTS)
foreach(unit IN ITEMS channels dissolve pair transform)
    set(object "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>/sprstuff-${unit}.obj")
    paintkit_x87_object("${object}" "src/menus/paintkit_sprstuff_${unit}.cpp" dll)
    list(APPEND NR2003_SPRSTUFF_X87_OBJECTS "${object}")
endforeach()
add_custom_target(paintkit_sprstuff_objects DEPENDS ${NR2003_SPRSTUFF_X87_OBJECTS})
add_library(sprstuff SHARED
    src/menus/paintkit_sprstuff_images.cpp
    src/menus/paintkit_sprstuff_modes.cpp
    src/menus/paintkit_sprstuff_outline.cpp
    src/menus/paintkit_sprstuff_pixels.cpp
    src/menus/paintkit_sprstuff_plugin.cpp
    src/menus/paintkit_sprstuff_registration.cpp
    src/menus/paintkit_sprstuff_single.cpp
    src/menus/paintkit_subscriber_exports.def
    $<TARGET_OBJECTS:spriteeng_ijg>
    $<TARGET_OBJECTS:sprstuff_ijg_encode>)
add_dependencies(sprstuff sprstuff_resources paintkit_sprstuff_objects)
target_include_directories(sprstuff PRIVATE "${NR2003_IJG_ROOT}/jpeg-6a")
target_compile_features(sprstuff PRIVATE cxx_std_17)
target_compile_definitions(sprstuff PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX _CRT_SECURE_NO_WARNINGS)
target_compile_options(sprstuff PRIVATE /W4 /WX /EHsc /GR- /arch:IA32 /fp:strict)
target_link_options(sprstuff PRIVATE /INCREMENTAL:NO /MANIFEST:NO /SUBSYSTEM:WINDOWS)
target_link_libraries(sprstuff PRIVATE "${NR2003_sprstuff_RESOURCES}" ${NR2003_SPRSTUFF_X87_OBJECTS})
set_target_properties(sprstuff PROPERTIES
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season/paintkit"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/paintkit/$<CONFIG>")
