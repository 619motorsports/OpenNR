set(NR2003_PAPYRES_BUILD "${CMAKE_CURRENT_SOURCE_DIR}/.local/papyres-build/$<CONFIG>")
set(NR2003_PAPYRES_DATA "${NR2003_PAPYRES_BUILD}/resource_image_data.obj")
set(NR2003_PAPYRES_RESOURCES "${NR2003_PAPYRES_BUILD}/PapyRes.res")
add_custom_command(OUTPUT "${NR2003_PAPYRES_DATA}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-papyres-data.py"
        --build --compiler "${NR2003_X87_CXX}" --configuration "$<CONFIG>"
        --output "${NR2003_PAPYRES_DATA}"
    DEPENDS tools/make-papyres-data.py tools/publish-coff-views.py "${NR2003_X87_CXX}"
        "NR_stock/Papyrus/NASCAR Racing 2003 Season/PapyRes.dll" "${CMAKE_CURRENT_LIST_FILE}"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    VERBATIM)
add_custom_command(OUTPUT "${NR2003_PAPYRES_RESOURCES}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-component-resources.py"
        "${CMAKE_CURRENT_SOURCE_DIR}/NR_stock/Papyrus/NASCAR Racing 2003 Season/PapyRes.dll"
        "${NR2003_PAPYRES_RESOURCES}"
    DEPENDS tools/make-component-resources.py
        "NR_stock/Papyrus/NASCAR Racing 2003 Season/PapyRes.dll"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    VERBATIM)
set_source_files_properties("${NR2003_PAPYRES_DATA}" "${NR2003_PAPYRES_RESOURCES}"
    PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
add_library(papyres SHARED
    src/runtime/resource_module.cpp
    src/runtime/resource_allocation.cpp
    src/runtime/resource_process_startup.cpp
    src/runtime/resource_crt_text.cpp
    src/runtime/resource_heap_regions.cpp
    src/runtime/resource_diagnostics.cpp
    "${NR2003_PAPYRES_DATA}" "${NR2003_PAPYRES_RESOURCES}")
target_compile_features(papyres PRIVATE cxx_std_17)
target_compile_definitions(papyres PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN NOMINMAX)
target_compile_options(papyres PRIVATE /W4 /WX /EHsc /Oy-)
target_link_libraries(papyres PRIVATE kernel32 "${NR2003_PAPYRES_RESOURCES}")
target_link_options(papyres PRIVATE /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /OPT:NOICF /OPT:NOREF /MANIFEST:NO
    "/MAP:${NR2003_PAPYRES_BUILD}/PapyRes.map")
set_target_properties(papyres PROPERTIES
    OUTPUT_NAME PapyRes
    PREFIX ""
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
    INTERPROCEDURAL_OPTIMIZATION FALSE
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    ARCHIVE_OUTPUT_DIRECTORY "${NR2003_PAPYRES_BUILD}"
    PDB_OUTPUT_DIRECTORY "${NR2003_PAPYRES_BUILD}")

set(NR2003_OGG_BUILD "${CMAKE_CURRENT_SOURCE_DIR}/.local/ogg-build")
set(NR2003_OGG_CRT_IMPORT "${NR2003_OGG_BUILD}/ogg-msvcrt.lib")
add_custom_command(OUTPUT "${NR2003_OGG_CRT_IMPORT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${NR2003_OGG_BUILD}"
    COMMAND "${CMAKE_AR}" /nologo
        "/def:${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/ogg_msvcrt.def"
        /machine:x86 "/out:${NR2003_OGG_CRT_IMPORT}"
    DEPENDS src/runtime/ogg_msvcrt.def "${CMAKE_AR}"
    BYPRODUCTS "${NR2003_OGG_BUILD}/ogg-msvcrt.exp"
    VERBATIM)
add_custom_target(ogg_crt_import_library DEPENDS "${NR2003_OGG_CRT_IMPORT}")
set(NR2003_OGG_OBJECTS)
foreach(unit IN ITEMS ogg_bitpack ogg_framing ogg_module)
    set(source "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/${unit}.cpp")
    set(object "${CMAKE_CURRENT_BINARY_DIR}/ogg/$<CONFIG>/${unit}.obj")
    set(ir "${CMAKE_CURRENT_BINARY_DIR}/ogg/$<CONFIG>/${unit}.ll")
    add_custom_command(OUTPUT "${object}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/ogg/$<CONFIG>"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
            -fms-extensions -fno-exceptions -fno-rtti -fno-stack-protector
            -fno-strict-aliasing -fno-builtin -fno-addrsig -fomit-frame-pointer
            -ffunction-sections -fdata-sections
            -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX
            "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
            "-O$<IF:$<CONFIG:Debug>,1,2>"
            "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
            "$<$<CONFIG:Debug>:-g;-gcodeview>"
            -MMD -MF "${object}.d"
            -S -emit-llvm "${source}" -o "${ir}"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -fno-addrsig
            "-O$<IF:$<CONFIG:Debug>,1,2>" -c "${ir}" -o "${object}"
        DEPENDS "${source}" src/runtime/ogg_native.h
            "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
        DEPFILE "${object}.d"
        BYPRODUCTS "${ir}"
        COMMAND_EXPAND_LISTS VERBATIM)
    set_source_files_properties("${object}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    list(APPEND NR2003_OGG_OBJECTS "${object}")
endforeach()
add_library(ogg SHARED ${NR2003_OGG_OBJECTS} src/runtime/ogg_exports.def)
add_dependencies(ogg ogg_crt_import_library)
target_link_libraries(ogg PRIVATE "${NR2003_OGG_CRT_IMPORT}" kernel32)
target_link_options(ogg PRIVATE /NODEFAULTLIB "/ENTRY:ogg_dll_entry_1000254c@12"
    /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /OPT:NOICF /OPT:NOREF /MANIFEST:NO
    /DYNAMICBASE:NO /NXCOMPAT:NO /BASE:0x10000000
    "/MAP:${NR2003_OGG_BUILD}/$<CONFIG>/ogg.map")
add_custom_command(TARGET ogg PRE_LINK
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${NR2003_OGG_BUILD}/$<CONFIG>"
    VERBATIM)
set_target_properties(ogg PROPERTIES
    LINKER_LANGUAGE CXX
    OUTPUT_NAME ogg
    PREFIX ""
    WINDOWS_EXPORT_ALL_SYMBOLS FALSE
    INTERPROCEDURAL_OPTIMIZATION FALSE
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    ARCHIVE_OUTPUT_DIRECTORY "${NR2003_OGG_BUILD}/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${NR2003_OGG_BUILD}/$<CONFIG>")

set(NR2003_VORBISFILE_BUILD "${CMAKE_CURRENT_SOURCE_DIR}/.local/vorbisfile-build")
set(NR2003_VORBISFILE_IMPORTS)
foreach(provider IN ITEMS msvcrt vorbis ogg)
    if(provider STREQUAL "ogg")
        set(definition "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/ogg_exports.def")
    else()
        set(definition "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/vorbisfile_${provider}.def")
    endif()
    set(import_library "${NR2003_VORBISFILE_BUILD}/${provider}.lib")
    add_custom_command(OUTPUT "${import_library}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${NR2003_VORBISFILE_BUILD}"
        COMMAND "${CMAKE_AR}" /nologo "/def:${definition}" /machine:x86 "/out:${import_library}"
        DEPENDS "${definition}" "${CMAKE_AR}"
        BYPRODUCTS "${NR2003_VORBISFILE_BUILD}/${provider}.exp"
        VERBATIM)
    list(APPEND NR2003_VORBISFILE_IMPORTS "${import_library}")
endforeach()
add_custom_target(vorbisfile_import_libraries DEPENDS ${NR2003_VORBISFILE_IMPORTS})
set(NR2003_VORBISFILE_OBJECTS)
foreach(unit IN ITEMS vorbisfile_stream vorbisfile_metadata vorbisfile_seek vorbisfile_module vorbisfile_fp)
    set(source "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/${unit}.cpp")
    set(object "${CMAKE_CURRENT_BINARY_DIR}/vorbisfile/$<CONFIG>/${unit}.obj")
    set(ir "${CMAKE_CURRENT_BINARY_DIR}/vorbisfile/$<CONFIG>/${unit}.ll")
    set(codegen_ir "${ir}")
    set(abi_commands)
    set(abi_byproducts)
    set(fp_options -frounding-math -ffp-exception-behavior=strict)
    if(unit STREQUAL "vorbisfile_fp")
        set(fp_options -ffp-exception-behavior=ignore)
        set(codegen_ir "${CMAKE_CURRENT_BINARY_DIR}/vorbisfile/$<CONFIG>/${unit}.abi.ll")
        set(abi_manifest "${CMAKE_CURRENT_BINARY_DIR}/vorbisfile/$<CONFIG>/${unit}.abi.json")
        set(abi_commands COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/lower-vorbisfile-abi.py"
            "${ir}" "${codegen_ir}" --manifest "${abi_manifest}")
        set(abi_byproducts "${codegen_ir}" "${abi_manifest}")
    endif()
    add_custom_command(OUTPUT "${object}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/vorbisfile/$<CONFIG>"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
            -fms-extensions -fno-exceptions -fno-rtti -fno-stack-protector
            -fno-strict-aliasing -fno-builtin -fno-addrsig -fomit-frame-pointer
            -mlong-double-80 -mno-sse -mno-sse2 -mfpmath=387
            -fno-fast-math -fno-math-errno -ffp-contract=off ${fp_options}
            -ffunction-sections -fdata-sections
            -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX
            "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
            "-O$<IF:$<CONFIG:Debug>,1,2>"
            "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
            "$<$<CONFIG:Debug>:-g;-gcodeview>"
            -MMD -MF "${object}.d"
            -S -emit-llvm "${source}" -o "${ir}"
        ${abi_commands}
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -fno-addrsig
            "-O$<IF:$<CONFIG:Debug>,1,2>" -c "${codegen_ir}" -o "${object}"
        DEPENDS "${source}" src/runtime/vorbisfile_native.h src/runtime/ogg_native.h
            tools/lower-vorbisfile-abi.py "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
        DEPFILE "${object}.d"
        BYPRODUCTS "${ir}" ${abi_byproducts}
        COMMAND_EXPAND_LISTS VERBATIM)
    set_source_files_properties("${object}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    list(APPEND NR2003_VORBISFILE_OBJECTS "${object}")
endforeach()

get_filename_component(NR2003_MSVC_COMPILER_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
get_filename_component(NR2003_MSVC_INCLUDE "${NR2003_MSVC_COMPILER_DIR}/../../../include" ABSOLUTE)
get_filename_component(NR2003_WINDOWS_KITS_ROOT
    "[HKEY_LOCAL_MACHINE\\SOFTWARE\\Microsoft\\Windows Kits\\Installed Roots;KitsRoot10]" ABSOLUTE)
set(NR2003_UCRT_INCLUDE
    "${NR2003_WINDOWS_KITS_ROOT}/Include/${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION}/ucrt")
if(NOT EXISTS "${NR2003_MSVC_INCLUDE}/immintrin.h" OR NOT EXISTS "${NR2003_UCRT_INCLUDE}/corecrt.h")
    message(FATAL_ERROR "The selected MSVC toolset and Windows SDK headers are required.")
endif()
foreach(NR2003_INTRINSIC_UNIT IN ITEMS ogl_noise_root short_model_unpack_math)
    set(NR2003_INTRINSIC_RUNTIME "/MD$<$<CONFIG:Debug>:d>")
    if(NR2003_INTRINSIC_UNIT STREQUAL "ogl_noise_root")
        set(NR2003_INTRINSIC_SOURCE src/graphics/ogl_noise_overlay.cpp)
        set(NR2003_INTRINSIC_DEFINE /DNR2003_OGL_NOISE_INTRINSIC_ROOT=1)
        set(NR2003_INTRINSIC_HEADERS src/graphics/ogl_noise_overlay.h
            src/graphics/ogl_noise_overlay_internal.h src/graphics/ogl_first_context.h
            src/graphics/ogl_drawable.h src/graphics/ogl_compiled_state.h src/graphics/ogl_heap_selector.h
            src/graphics/ogl_renderer_module.h src/graphics/ogl_framebuffer.h
            src/graphics/ogl_texture_interface.h src/graphics/ogl_heap_runtime.h src/runtime/rts.h)
    else()
        set(NR2003_INTRINSIC_SOURCE src/core/short_model_unpack_math.cpp)
        set(NR2003_INTRINSIC_DEFINE /DNR2003_SHORT_MODEL_INTRINSICS=1)
        set(NR2003_INTRINSIC_HEADERS src/core/short_model_decode.h
            src/core/game_server_track_reset_providers.h src/core/game_server_status_packets.h
            src/core/series_profiles.h)
    endif()
    set(NR2003_INTRINSIC_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/${NR2003_INTRINSIC_UNIT}.obj")
    add_custom_command(OUTPUT "${NR2003_INTRINSIC_OBJECT}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
        COMMAND "${CMAKE_CXX_COMPILER}" /nologo /std:c++17 /O2 /Oi /fp:fast /arch:IA32
            /GS- /GR- /Oy /Zl "${NR2003_INTRINSIC_RUNTIME}" /W4 /WX "$<$<CONFIG:Debug>:/Z7>"
            /DWIN32=1 /DWIN32_LEAN_AND_MEAN /DNOMINMAX ${NR2003_INTRINSIC_DEFINE}
            "/I${NR2003_MSVC_INCLUDE}" "/I${NR2003_UCRT_INCLUDE}"
            "/I${NR2003_WINDOWS_KITS_ROOT}/Include/${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION}/um"
            "/I${NR2003_WINDOWS_KITS_ROOT}/Include/${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION}/shared"
            "/I${CMAKE_CURRENT_SOURCE_DIR}/src"
            /c "${CMAKE_CURRENT_SOURCE_DIR}/${NR2003_INTRINSIC_SOURCE}"
            "/Fo${NR2003_INTRINSIC_OBJECT}"
        DEPENDS "${NR2003_INTRINSIC_SOURCE}" ${NR2003_INTRINSIC_HEADERS}
            "${CMAKE_CXX_COMPILER}" "${CMAKE_CURRENT_LIST_FILE}"
        COMMAND_EXPAND_LISTS VERBATIM)
    set_source_files_properties("${NR2003_INTRINSIC_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    add_custom_target(nr2003_${NR2003_INTRINSIC_UNIT}_source DEPENDS "${NR2003_INTRINSIC_OBJECT}")
    target_sources(nr2003_recovered PRIVATE "${NR2003_INTRINSIC_OBJECT}")
endforeach()

set(NR2003_CRT_MOVE_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/memory/$<CONFIG>/crt_move_cpp.obj")
add_custom_command(OUTPUT "${NR2003_CRT_MOVE_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/memory/$<CONFIG>"
    COMMAND "${CMAKE_CXX_COMPILER}" /nologo /std:c++17 /Gd /O2 /Ob3 /Oi-
        /GS- /sdl- /volatile:iso /Oy- /GL- /Gy- /GR- /Zl /W4 /WX
        "$<IF:$<CONFIG:Debug>,/MDd,/MD>" "$<$<CONFIG:Debug>:/D_DEBUG;/Z7>"
        /DWIN32=1 /DWIN32_LEAN_AND_MEAN /DNOMINMAX
        "/I${NR2003_MSVC_INCLUDE}" "/I${NR2003_UCRT_INCLUDE}"
        "/I${CMAKE_CURRENT_SOURCE_DIR}/src"
        /c "${CMAKE_CURRENT_SOURCE_DIR}/src/core/crt_move.cpp" "/Fo${NR2003_CRT_MOVE_OBJECT}"
    DEPENDS src/core/crt_move.cpp src/core/crt_memory.h
        "${CMAKE_CXX_COMPILER}" "${CMAKE_CURRENT_LIST_FILE}"
    COMMAND_EXPAND_LISTS VERBATIM)
set_source_files_properties("${NR2003_CRT_MOVE_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
add_custom_target(nr2003_crt_move_source DEPENDS "${NR2003_CRT_MOVE_OBJECT}")
target_sources(nr2003_recovered PRIVATE "${NR2003_CRT_MOVE_OBJECT}")

foreach(NR2003_SAFESEH_UNIT IN ITEMS crt_seh_safe ogl_exception_safe)
    if(NR2003_SAFESEH_UNIT STREQUAL "crt_seh_safe")
        set(NR2003_SAFESEH_SOURCE src/core/crt_seh_safe.cpp)
        set(NR2003_SAFESEH_HEADERS src/core/crt_seh.h)
    else()
        set(NR2003_SAFESEH_SOURCE src/graphics/ogl_exception_safe.cpp)
        set(NR2003_SAFESEH_HEADERS src/graphics/ogl_exception_runtime.h src/graphics/ogl_text_wrappers.h)
    endif()
    set(NR2003_SAFESEH_COMPILER_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/safeseh/$<CONFIG>/${NR2003_SAFESEH_UNIT}.compiler.obj")
    set(NR2003_SAFESEH_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/safeseh/$<CONFIG>/${NR2003_SAFESEH_UNIT}.obj")
    add_custom_command(OUTPUT "${NR2003_SAFESEH_OBJECT}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/safeseh/$<CONFIG>"
        COMMAND "${CMAKE_CXX_COMPILER}" /nologo /std:c++17 /O2 /Ob0 /GS- /GR- /EHs-c-
            /Gy- /Gw- /Zl /W4 /WX "$<IF:$<CONFIG:Debug>,/MDd,/MD>" "$<$<CONFIG:Debug>:/D_DEBUG>"
            /DWIN32=1 /DWIN32_LEAN_AND_MEAN /DNOMINMAX
            "/I${NR2003_MSVC_INCLUDE}" "/I${NR2003_UCRT_INCLUDE}"
            "/I${NR2003_WINDOWS_KITS_ROOT}/Include/${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION}/um"
            "/I${NR2003_WINDOWS_KITS_ROOT}/Include/${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION}/shared"
            "/I${CMAKE_CURRENT_SOURCE_DIR}/src"
            /c "${CMAKE_CURRENT_SOURCE_DIR}/${NR2003_SAFESEH_SOURCE}" "/Fo${NR2003_SAFESEH_COMPILER_OBJECT}"
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/lower-safeseh.py"
            "${NR2003_SAFESEH_COMPILER_OBJECT}" "${NR2003_SAFESEH_OBJECT}" --unit "${NR2003_SAFESEH_UNIT}.cpp"
        DEPENDS "${NR2003_SAFESEH_SOURCE}" ${NR2003_SAFESEH_HEADERS} tools/lower-safeseh.py
            "${CMAKE_CXX_COMPILER}" "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_LIST_FILE}"
        BYPRODUCTS "${NR2003_SAFESEH_COMPILER_OBJECT}"
        COMMAND_EXPAND_LISTS VERBATIM)
    set_source_files_properties("${NR2003_SAFESEH_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    add_custom_target(nr2003_${NR2003_SAFESEH_UNIT}_source DEPENDS "${NR2003_SAFESEH_OBJECT}")
    target_sources(nr2003_recovered PRIVATE "${NR2003_SAFESEH_OBJECT}")
endforeach()
set(NR2003_VORBISFILE_INTEGER_COMPILER_OBJECT
    "${CMAKE_CURRENT_BINARY_DIR}/vorbisfile/$<CONFIG>/integer.compiler.obj")
set(NR2003_VORBISFILE_INTEGER_OBJECT
    "${CMAKE_CURRENT_BINARY_DIR}/vorbisfile/$<CONFIG>/vorbisfile_integer_runtime.obj")
add_custom_command(OUTPUT "${NR2003_VORBISFILE_INTEGER_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/vorbisfile/$<CONFIG>"
    COMMAND "${CMAKE_CXX_COMPILER}" /nologo /std:c++17 /O2 /Ob2 /GR- /EHs-c- /GS- /Gy /Zl /MD
        "$<$<CONFIG:Debug>:/Z7>"
        "/I${NR2003_MSVC_INCLUDE}" "/I${NR2003_UCRT_INCLUDE}"
        /c "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/vorbisfile_integer_runtime.cpp"
        "/Fo${NR2003_VORBISFILE_INTEGER_COMPILER_OBJECT}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/lower-vorbisfile-abi.py"
        "${NR2003_VORBISFILE_INTEGER_COMPILER_OBJECT}" "${NR2003_VORBISFILE_INTEGER_OBJECT}"
        --integer-runtime
        --manifest "${CMAKE_CURRENT_BINARY_DIR}/vorbisfile/$<CONFIG>/integer.abi.json"
    DEPENDS src/runtime/vorbisfile_integer_runtime.cpp tools/lower-vorbisfile-abi.py
        "${CMAKE_CXX_COMPILER}" "${CMAKE_CURRENT_LIST_FILE}"
    BYPRODUCTS "${NR2003_VORBISFILE_INTEGER_COMPILER_OBJECT}"
        "${CMAKE_CURRENT_BINARY_DIR}/vorbisfile/$<CONFIG>/integer.abi.json"
    COMMAND_EXPAND_LISTS VERBATIM)
set_source_files_properties("${NR2003_VORBISFILE_INTEGER_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
list(APPEND NR2003_VORBISFILE_OBJECTS "${NR2003_VORBISFILE_INTEGER_OBJECT}")

add_library(vorbisfile SHARED ${NR2003_VORBISFILE_OBJECTS} src/runtime/vorbisfile_exports.def)
add_dependencies(vorbisfile vorbisfile_import_libraries)
target_link_libraries(vorbisfile PRIVATE ${NR2003_VORBISFILE_IMPORTS} kernel32)
target_link_options(vorbisfile PRIVATE /NODEFAULTLIB "/ENTRY:vorbisfile_dll_entry_100034a5@12"
    /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /OPT:NOICF /OPT:NOREF /MANIFEST:NO
    /DYNAMICBASE:NO /NXCOMPAT:NO /BASE:0x10000000
    "/MAP:${NR2003_VORBISFILE_BUILD}/$<CONFIG>/vorbisfile.map")
add_custom_command(TARGET vorbisfile PRE_LINK
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${NR2003_VORBISFILE_BUILD}/$<CONFIG>"
    VERBATIM)
set_target_properties(vorbisfile PROPERTIES
    LINKER_LANGUAGE CXX
    OUTPUT_NAME vorbisfile
    PREFIX ""
    WINDOWS_EXPORT_ALL_SYMBOLS FALSE
    INTERPROCEDURAL_OPTIMIZATION FALSE
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    ARCHIVE_OUTPUT_DIRECTORY "${NR2003_VORBISFILE_BUILD}/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${NR2003_VORBISFILE_BUILD}/$<CONFIG>")

set(NR2003_VORBIS_BUILD "${CMAKE_CURRENT_SOURCE_DIR}/.local/vorbis-build")
set(NR2003_VORBIS_IMPORTS)
foreach(provider IN ITEMS msvcrt ogg compiler_crt)
    if(provider STREQUAL "ogg")
        set(definition "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/ogg_exports.def")
    elseif(provider STREQUAL "compiler_crt")
        set(definition "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/vorbis_compiler_crt.def")
    else()
        set(definition "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/vorbis_msvcrt.def")
    endif()
    set(import_library "${NR2003_VORBIS_BUILD}/${provider}.lib")
    add_custom_command(OUTPUT "${import_library}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${NR2003_VORBIS_BUILD}"
        COMMAND "${CMAKE_AR}" /nologo "/def:${definition}" /machine:x86 "/out:${import_library}"
        DEPENDS "${definition}" "${CMAKE_AR}"
        BYPRODUCTS "${NR2003_VORBIS_BUILD}/${provider}.exp"
        VERBATIM)
    list(APPEND NR2003_VORBIS_IMPORTS "${import_library}")
endforeach()
add_custom_target(vorbis_import_libraries DEPENDS ${NR2003_VORBIS_IMPORTS})
file(GLOB NR2003_VORBIS_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/vorbis/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/ogg/*.h")
set(NR2003_VORBIS_OBJECTS)
foreach(unit IN ITEMS info block analysis synthesis codebook sharedbook bitbuffer registry
        time0 floor0 floor1 res0 mapping0 mdct smallft window lpc lsp envelope psy vorbis_module)
    if(unit STREQUAL "vorbis_module")
        set(source "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/vorbis_module.cpp")
    else()
        set(source "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/vorbis/${unit}.cpp")
    endif()
    # Loader argument homes require real call boundaries.
    # Keep native residue entries 1000D1F0/1000DCB0 distinct.
    set(object "${CMAKE_CURRENT_BINARY_DIR}/vorbis/$<CONFIG>/${unit}.obj")
    add_custom_command(OUTPUT "${object}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/vorbis/$<CONFIG>"
        COMMAND "${CMAKE_CXX_COMPILER}" /nologo /std:c++17 /Gd /Zp8
            "/O$<IF:$<CONFIG:Debug>,1,2>" "/Ob$<IF:$<STREQUAL:${unit},vorbis_module>,0,2>" /Oi /arch:IA32 /fp:fast
            /GR- /EHs-c- /GS- "$<IF:$<STREQUAL:${unit},res0>,/Gy-,/Gy>" /Zl /MD
            /DWIN32=1 /DWIN32_LEAN_AND_MEAN /DNOMINMAX /DNDEBUG
            /D_CRT_SECURE_NO_WARNINGS /D_CRT_NONSTDC_NO_WARNINGS
            "$<$<CONFIG:Debug>:/Z7>"
            "/I${NR2003_MSVC_INCLUDE}" "/I${NR2003_UCRT_INCLUDE}"
            "/I${CMAKE_CURRENT_SOURCE_DIR}/src/runtime"
            "/I${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/vorbis"
            /c "${source}" "/Fo${object}"
        # Preserve the native ST0 -> EDX:EAX conversion ABI.
        COMMAND "${NR2003_COFF_COPY}" --redefine-sym=__ftol2_sse=__ftol "${object}"
        DEPENDS "${source}" ${NR2003_VORBIS_HEADERS}
            src/runtime/vorbis/iir.inc src/runtime/ogg_native.h
            "${CMAKE_CXX_COMPILER}" "${NR2003_COFF_COPY}" "${CMAKE_CURRENT_LIST_FILE}"
        COMMAND_EXPAND_LISTS VERBATIM)
    set_source_files_properties("${object}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    list(APPEND NR2003_VORBIS_OBJECTS "${object}")
endforeach()
add_library(vorbis SHARED ${NR2003_VORBIS_OBJECTS} src/runtime/vorbis_exports.def)
add_dependencies(vorbis vorbis_import_libraries)
target_link_libraries(vorbis PRIVATE ${NR2003_VORBIS_IMPORTS} kernel32
    "${NR2003_MSVC_INCLUDE}/../lib/x86/libvcruntime.lib"
    "${NR2003_MSVC_INCLUDE}/../lib/x86/libcmt.lib")
target_link_options(vorbis PRIVATE /NODEFAULTLIB "/ENTRY:vorbis_dll_entry_10011e4d@12"
    /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /OPT:REF /OPT:ICF /MANIFEST:NO
    /DYNAMICBASE:NO /NXCOMPAT:NO /BASE:0x10000000
    "/MAP:${NR2003_VORBIS_BUILD}/$<CONFIG>/vorbis.map")
add_custom_command(TARGET vorbis PRE_LINK
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${NR2003_VORBIS_BUILD}/$<CONFIG>"
    VERBATIM)
set_target_properties(vorbis PROPERTIES
    LINKER_LANGUAGE CXX
    OUTPUT_NAME vorbis
    PREFIX ""
    WINDOWS_EXPORT_ALL_SYMBOLS FALSE
    INTERPROCEDURAL_OPTIMIZATION FALSE
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    ARCHIVE_OUTPUT_DIRECTORY "${NR2003_VORBIS_BUILD}/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${NR2003_VORBIS_BUILD}/$<CONFIG>")

add_library(rts SHARED src/runtime/rts_component_entry.cpp "${NR2003_RTS_EXPORTS}")
target_sources(rts PRIVATE "${NR2003_RTS_ARCHIVE_BINDINGS_OBJECT}")
add_dependencies(rts nr2003_recovered)
target_compile_features(rts PRIVATE cxx_std_17)
target_include_directories(rts PRIVATE src)
target_compile_definitions(rts PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
target_link_libraries(rts PRIVATE "$<TARGET_FILE:nr2003_recovered>" nr2003_transport_rts_compat
    kernel32 user32 version
    "ucrt$<$<CONFIG:Debug>:d>" "vcruntime$<$<CONFIG:Debug>:d>")
target_link_options(rts PRIVATE "/ENTRY:rts_component_entry@12"
    /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /OPT:REF /OPT:NOICF /MANIFEST:NO /SAFESEH)
set_target_properties(rts PROPERTIES
    LINKER_LANGUAGE CXX WINDOWS_EXPORT_ALL_SYMBOLS FALSE
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>")

set(NR2003_PSAPI_BUILD "${CMAKE_CURRENT_SOURCE_DIR}/.local/psapi-build")
set(NR2003_PSAPI_RESOURCES "${NR2003_PSAPI_BUILD}/psapi.res")
add_custom_command(OUTPUT "${NR2003_PSAPI_RESOURCES}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-component-resources.py"
        "${CMAKE_CURRENT_SOURCE_DIR}/NR_stock/Papyrus/NASCAR Racing 2003 Season/psapi.dll"
        "${NR2003_PSAPI_RESOURCES}"
    DEPENDS tools/make-component-resources.py
        "NR_stock/Papyrus/NASCAR Racing 2003 Season/psapi.dll"
    BYPRODUCTS "${NR2003_PSAPI_RESOURCES}.json"
    VERBATIM)
add_custom_target(psapi_resources DEPENDS "${NR2003_PSAPI_RESOURCES}")
add_library(psapi SHARED src/runtime/psapi.cpp src/runtime/psapi_exports.def)
add_dependencies(psapi psapi_resources)
target_compile_features(psapi PRIVATE cxx_std_17)
target_compile_definitions(psapi PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
target_compile_options(psapi PRIVATE /W4 /WX)
target_link_libraries(psapi PRIVATE "${NR2003_PSAPI_RESOURCES}" ntdll imagehlp delayimp)
target_link_options(psapi PRIVATE /INCREMENTAL:NO /MANIFEST:NO /SUBSYSTEM:CONSOLE
    /BASE:0x690A0000 /DELAYLOAD:IMAGEHLP.dll)
set_target_properties(psapi PROPERTIES
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    ARCHIVE_OUTPUT_DIRECTORY "${NR2003_PSAPI_BUILD}/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${NR2003_PSAPI_BUILD}/$<CONFIG>")

add_executable(validate src/core/validate.cpp)
target_compile_features(validate PRIVATE cxx_std_17)
target_compile_definitions(validate PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
target_compile_options(validate PRIVATE /W4 /WX)
target_link_options(validate PRIVATE /INCREMENTAL:NO /MANIFEST:NO)
set_target_properties(validate PROPERTIES
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/validate/$<CONFIG>")
