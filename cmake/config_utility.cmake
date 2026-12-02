add_library(nr2003_config_source OBJECT EXCLUDE_FROM_ALL src/menus/config_application.cpp)
add_library(nr2003_config_entry_source OBJECT EXCLUDE_FROM_ALL src/menus/config_application.cpp)
add_library(nr2003_config_seh_source OBJECT EXCLUDE_FROM_ALL
    src/core/crt_seh_handler.cpp src/core/crt_seh_guard.cpp
    src/core/crt_seh_local.cpp src/core/crt_seh_notify.cpp)
add_library(nr2003_config_section_data_source OBJECT EXCLUDE_FROM_ALL
    src/menus/config_section_data.cpp)
add_library(nr2003_config_crt_data_source OBJECT EXCLUDE_FROM_ALL
    src/menus/config_crt_data.cpp)
add_library(nr2003_config_descriptor_source OBJECT EXCLUDE_FROM_ALL
    src/menus/config_object_descriptors.cpp src/menus/config_track_descriptors.cpp
    src/menus/config_scene_descriptors.cpp src/menus/config_material_descriptors.cpp
    src/menus/config_stamp_callbacks.cpp
    src/menus/config_primitive_descriptors.cpp src/menus/config_vertex_descriptors.cpp)
add_library(nr2003_config_float_engine OBJECT EXCLUDE_FROM_ALL
    src/menus/config_float_conversion.cpp
    src/graphics/ogl_float_format.cpp src/graphics/ogl_float_digits.cpp
    src/graphics/ogl_float_parse.cpp src/graphics/ogl_numeric_binary.cpp
    src/graphics/ogl_numeric_words.cpp src/graphics/ogl_numeric_decimal_words.cpp
    src/graphics/ogl_numeric_scale.cpp src/graphics/ogl_numeric_digits.cpp
    src/graphics/ogl_numeric_parse.cpp src/graphics/ogl_numeric_data.cpp)
foreach(target nr2003_config_source nr2003_config_entry_source nr2003_config_seh_source
        nr2003_config_section_data_source nr2003_config_crt_data_source
        nr2003_config_descriptor_source nr2003_config_float_engine)
    target_include_directories(${target} PRIVATE src src/menus)
    target_compile_features(${target} PRIVATE cxx_std_17)
    target_compile_definitions(${target} PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN)
    set_target_properties(${target} PROPERTIES
        MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
        INTERPROCEDURAL_OPTIMIZATION FALSE)
endforeach()
foreach(target nr2003_config_source nr2003_config_entry_source nr2003_config_section_data_source
        nr2003_config_crt_data_source nr2003_config_descriptor_source nr2003_config_float_engine)
    target_compile_options(${target} PRIVATE /W4 /WX /EHsc /arch:IA32 /fp:strict /Oy-)
endforeach()
target_compile_options(nr2003_config_seh_source PRIVATE /W1 /WX- /EHsc /Oy-)
target_compile_definitions(nr2003_config_seh_source PRIVATE NR2003_CONFIG_SEH_IMPORT=1)
target_compile_definitions(nr2003_config_entry_source PRIVATE NR2003_CONFIG_ENTRY_ONLY=1)
target_compile_options(nr2003_config_entry_source PRIVATE /GS-)
set(NR2003_CONFIG_BOUND_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/.local/config-build/$<CONFIG>")
set(NR2003_CONFIG_SECTION_DATA_OBJECT "${NR2003_CONFIG_BOUND_DIRECTORY}/config-section-data.obj")
add_custom_command(OUTPUT "${NR2003_CONFIG_SECTION_DATA_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${NR2003_CONFIG_BOUND_DIRECTORY}"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "$<TARGET_OBJECTS:nr2003_config_section_data_source>" "${NR2003_CONFIG_SECTION_DATA_OBJECT}"
    DEPENDS nr2003_config_section_data_source "$<TARGET_OBJECTS:nr2003_config_section_data_source>"
    COMMAND_EXPAND_LISTS
    VERBATIM)
add_custom_target(nr2003_config_section_data DEPENDS "${NR2003_CONFIG_SECTION_DATA_OBJECT}")
set(NR2003_CONFIG_ENTRY_OBJECT "${NR2003_CONFIG_BOUND_DIRECTORY}/config-entry.obj")
set(NR2003_CONFIG_BOUND_OBJECTS "${NR2003_CONFIG_ENTRY_OBJECT}")
foreach(role handler guard local_unwind notify)
    list(APPEND NR2003_CONFIG_BOUND_OBJECTS "${NR2003_CONFIG_BOUND_DIRECTORY}/seh/${role}.obj")
endforeach()
set(NR2003_CONFIG_FLOAT_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/menus/config_application.cpp")
set(NR2003_CONFIG_FLOAT_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/config_float_initializer.obj")
set(NR2003_CONFIG_FLOAT_IR "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/config_float_initializer.ll")
add_custom_command(OUTPUT "${NR2003_CONFIG_FLOAT_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
        -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
        -fomit-frame-pointer -ffunction-sections -fno-stack-protector
        -mlong-double-80 -mno-sse -mno-sse2 -mfpmath=387
        -fno-fast-math -ffp-contract=off -frounding-math -ffp-exception-behavior=strict
        -DNR2003_CONFIG_FLOAT_INITIALIZER_ONLY=1
        -O2 "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
        "$<$<CONFIG:Debug>:-g;-gcodeview>"
        -MMD -MF "${NR2003_CONFIG_FLOAT_OBJECT}.d"
        -S -emit-llvm "${NR2003_CONFIG_FLOAT_SOURCE}" -o "${NR2003_CONFIG_FLOAT_IR}"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -O2 -fno-addrsig
        -c "${NR2003_CONFIG_FLOAT_IR}" -o "${NR2003_CONFIG_FLOAT_OBJECT}"
    DEPENDS "${NR2003_CONFIG_FLOAT_SOURCE}" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_CONFIG_FLOAT_OBJECT}.d"
    BYPRODUCTS "${NR2003_CONFIG_FLOAT_IR}"
    COMMAND_EXPAND_LISTS VERBATIM)
set(NR2003_CONFIG_HEAP_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/config/$<CONFIG>/config_heap_resize.obj")
set(NR2003_CONFIG_HEAP_IR "${CMAKE_CURRENT_BINARY_DIR}/config/$<CONFIG>/config_heap_resize.ll")
add_custom_command(OUTPUT "${NR2003_CONFIG_HEAP_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/config/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
        -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
        -fomit-frame-pointer -ffunction-sections -fno-stack-protector
        -mno-sse -mno-sse2 -DNR2003_CONFIG_HEAP_RESIZE_ONLY=1
        -O2 "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
        "$<$<CONFIG:Debug>:-g;-gcodeview>"
        -MMD -MF "${NR2003_CONFIG_HEAP_OBJECT}.d"
        -S -emit-llvm "${NR2003_CONFIG_FLOAT_SOURCE}" -o "${NR2003_CONFIG_HEAP_IR}"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -O2 -fno-addrsig
        -c "${NR2003_CONFIG_HEAP_IR}" -o "${NR2003_CONFIG_HEAP_OBJECT}"
    DEPENDS "${NR2003_CONFIG_FLOAT_SOURCE}" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_CONFIG_HEAP_OBJECT}.d"
    BYPRODUCTS "${NR2003_CONFIG_HEAP_IR}"
    COMMAND_EXPAND_LISTS VERBATIM)
set(NR2003_CONFIG_STRICT_OBJECTS)
foreach(unit config_descriptor_math config_native_exports config_float_startup)
    set(object "${CMAKE_CURRENT_BINARY_DIR}/config/$<CONFIG>/${unit}.obj")
    list(APPEND NR2003_CONFIG_STRICT_OBJECTS "${object}")
    add_custom_command(OUTPUT "${object}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/config/$<CONFIG>"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17
            -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig -ffunction-sections
            -DNR2003_EXTENDED_X87=1 -DWIN32_LEAN_AND_MEAN -DWIN32=1 -D_MT -D_DLL
            -mlong-double-80 -mno-sse -mno-sse2 -mfpmath=387
            -fno-fast-math -ffp-contract=off -frounding-math -ffp-exception-behavior=strict
            -O2 "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
            "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
            "$<$<CONFIG:Debug>:-g;-gcodeview>"
        -MMD -MF "${object}.d"
        -c "${CMAKE_CURRENT_SOURCE_DIR}/src/menus/${unit}.cpp"
        -o "${object}"
        DEPENDS "src/menus/${unit}.cpp" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
        DEPFILE "${object}.d"
        COMMAND_EXPAND_LISTS VERBATIM)
endforeach()
add_custom_command(OUTPUT ${NR2003_CONFIG_BOUND_OBJECTS}
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-main-entry.py"
        --module config --object "$<TARGET_OBJECTS:nr2003_config_entry_source>"
        --provider-object "$<TARGET_OBJECTS:nr2003_config_source>"
        --helper-objects "$<TARGET_OBJECTS:nr2003_config_seh_source>"
        --objcopy "${NR2003_COFF_COPY}" --output "${NR2003_CONFIG_ENTRY_OBJECT}"
    DEPENDS nr2003_config_source nr2003_config_entry_source nr2003_config_seh_source
        "$<TARGET_OBJECTS:nr2003_config_source>" "$<TARGET_OBJECTS:nr2003_config_entry_source>"
        "$<TARGET_OBJECTS:nr2003_config_seh_source>" tools/make-main-entry.py
        "${NR2003_COFF_COPY}" "${CMAKE_CURRENT_LIST_FILE}"
    BYPRODUCTS "${NR2003_CONFIG_BOUND_DIRECTORY}/config-entry.abi.obj"
        "${NR2003_CONFIG_BOUND_DIRECTORY}/config-entry.binding.json"
        "${NR2003_CONFIG_BOUND_DIRECTORY}/module.binding.json"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    COMMAND_EXPAND_LISTS
    VERBATIM)
set(NR2003_CONFIG_DATA_OBJECT "${NR2003_CONFIG_BOUND_DIRECTORY}/config-image-data.views.obj")
set(NR2003_CONFIG_DATA_VIEWS "${CMAKE_CURRENT_SOURCE_DIR}/tools/config-data-views.json")
add_custom_command(OUTPUT "${NR2003_CONFIG_DATA_OBJECT}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-config-data.py"
        --compiler "${CMAKE_CXX_COMPILER}" --views "${NR2003_CONFIG_DATA_VIEWS}"
        --output "${NR2003_CONFIG_DATA_OBJECT}"
    DEPENDS src/menus/config_image_data.cpp src/menus/config_descriptors.inc
        tools/make-config-data.py tools/publish-coff-views.py
        "${NR2003_CONFIG_DATA_VIEWS}" "${CMAKE_CXX_COMPILER}"
        "NR_stock/Papyrus/NASCAR Racing 2003 Season/config.exe"
    BYPRODUCTS "${NR2003_CONFIG_BOUND_DIRECTORY}/config-image-data.views.recipe.json"
        "${NR2003_CONFIG_BOUND_DIRECTORY}/config-image-data.views.layout.json"
        "${NR2003_CONFIG_BOUND_DIRECTORY}/config-image-data.views.obj.views.json"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    VERBATIM)
add_custom_target(nr2003_config_recovered_objects
    DEPENDS ${NR2003_CONFIG_BOUND_OBJECTS} "${NR2003_CONFIG_DATA_OBJECT}"
        "${NR2003_CONFIG_SECTION_DATA_OBJECT}" "${NR2003_CONFIG_FLOAT_OBJECT}"
        "${NR2003_CONFIG_HEAP_OBJECT}" ${NR2003_CONFIG_STRICT_OBJECTS})
add_dependencies(nr2003_config_recovered_objects
    nr2003_config_descriptor_source nr2003_config_crt_data_source nr2003_config_float_engine)

set(NR2003_CONFIG_RESOURCES "${CMAKE_CURRENT_SOURCE_DIR}/.local/config-build/config.res")
add_custom_command(OUTPUT "${NR2003_CONFIG_RESOURCES}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-component-resources.py"
        "${CMAKE_CURRENT_SOURCE_DIR}/NR_stock/Papyrus/NASCAR Racing 2003 Season/config.exe"
        "${NR2003_CONFIG_RESOURCES}"
    DEPENDS tools/make-component-resources.py
        "NR_stock/Papyrus/NASCAR Racing 2003 Season/config.exe"
    BYPRODUCTS "${NR2003_CONFIG_RESOURCES}.json"
    VERBATIM)
add_custom_target(nr2003_config_resources DEPENDS "${NR2003_CONFIG_RESOURCES}")

set(NR2003_CONFIG_LINK_OBJECTS ${NR2003_CONFIG_BOUND_OBJECTS} ${NR2003_CONFIG_STRICT_OBJECTS}
    "${NR2003_CONFIG_DATA_OBJECT}" "${NR2003_CONFIG_SECTION_DATA_OBJECT}"
    "${NR2003_CONFIG_FLOAT_OBJECT}" "${NR2003_CONFIG_HEAP_OBJECT}")
set_source_files_properties(${NR2003_CONFIG_LINK_OBJECTS} PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
add_executable(nr2003_config WIN32
    ${NR2003_CONFIG_LINK_OBJECTS}
    $<TARGET_OBJECTS:nr2003_config_source>
    $<TARGET_OBJECTS:nr2003_config_crt_data_source>
    $<TARGET_OBJECTS:nr2003_config_descriptor_source>
    $<TARGET_OBJECTS:nr2003_config_float_engine>
    src/menus/config_exports.def)
add_dependencies(nr2003_config nr2003_config_recovered_objects
    nr2003_config_resources msvcrt_legacy_imports rts rts_named_imports)
target_link_options(nr2003_config PRIVATE
    "/ENTRY:?config_process_entry_00424e82@@YAXXZ"
    "/DEF:${CMAKE_CURRENT_SOURCE_DIR}/src/menus/config_exports.def"
    /MANIFEST:NO /INCREMENTAL:NO)
target_link_libraries(nr2003_config PRIVATE "${NR2003_RTS_IMPORTS}"
    "${CMAKE_CURRENT_BINARY_DIR}/msvcrt_legacy.lib"
    "${NR2003_CONFIG_RESOURCES}"
    kernel32 user32 gdi32 version comctl32
    "ucrt$<$<CONFIG:Debug>:d>" "vcruntime$<$<CONFIG:Debug>:d>")
set_target_properties(nr2003_config PROPERTIES
    OUTPUT_NAME config LINKER_LANGUAGE CXX
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/Papyrus/NASCAR Racing 2003 Season"
    ARCHIVE_OUTPUT_DIRECTORY "${NR2003_CONFIG_BOUND_DIRECTORY}"
    PDB_OUTPUT_DIRECTORY "${NR2003_CONFIG_BOUND_DIRECTORY}")
