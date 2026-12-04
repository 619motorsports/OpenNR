find_program(NR2003_X87_CXX NAMES clang++ REQUIRED)

foreach(wear_unit IN ITEMS model_wear damage_condition_input model_initialize pit_lane_map_dispatch)
set(wear_source "src/physics/${wear_unit}.cpp")
set(wear_object "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/${wear_unit}.obj")
add_custom_command(OUTPUT "${wear_object}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH
        -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
        -fno-omit-frame-pointer -fno-delete-null-pointer-checks
        -mlong-double-80 -mno-sse -mno-sse2 -mfpmath=387 -fno-fast-math -fno-math-errno
        -ffp-contract=off -frounding-math -ffp-exception-behavior=strict
        -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX
        "-O$<IF:$<CONFIG:Debug>,0,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
        "$<$<CONFIG:Debug>:-g;-gcodeview>" -Wall -Wextra -Werror "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
        -MD -MF "${wear_object}.d" -c "${CMAKE_CURRENT_SOURCE_DIR}/${wear_source}" -o "${wear_object}"
    DEPENDS "${wear_source}" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${wear_object}.d"
    COMMAND_EXPAND_LISTS VERBATIM)
set_source_files_properties("${wear_object}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${wear_object}")
endforeach()

find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(NR2003_RTS_DATA_RAW "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>/rts-image-data.raw.obj")
set(NR2003_RTS_DATA_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>/rts-image-data.views.obj")
add_custom_command(OUTPUT "${NR2003_RTS_DATA_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH
        -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
        -Werror=section -Werror=unknown-pragmas -O0
        -c "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/rts_image_data_static.cpp"
        -o "${NR2003_RTS_DATA_RAW}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/publish-coff-views.py"
        "${NR2003_RTS_DATA_RAW}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/rts-data-views.json"
        --output "${NR2003_RTS_DATA_OBJECT}"
    DEPENDS src/runtime/rts_image_data_static.cpp tools/rts-data-views.json
        tools/publish-coff-views.py "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    BYPRODUCTS "${NR2003_RTS_DATA_RAW}" "${NR2003_RTS_DATA_OBJECT}.views.json"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    VERBATIM)
set_source_files_properties("${NR2003_RTS_DATA_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_RTS_DATA_OBJECT}" src/physics/rts_native_return_callbacks.cpp)
set(NR2003_RTS_INITIALIZERS_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>/rts_native_module_initializers.obj")
add_custom_command(OUTPUT "${NR2003_RTS_INITIALIZERS_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH -fms-extensions
        -fno-exceptions -fno-rtti -fno-addrsig -fno-omit-frame-pointer -fno-delete-null-pointer-checks
        -DWIN32=1 -DWIN32_LEAN_AND_MEAN -Werror=section
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
        "-O$<IF:$<CONFIG:Debug>,0,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
        -MMD -MF "${NR2003_RTS_INITIALIZERS_OBJECT}.d"
        -c "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/rts_native_module_initializers.cpp"
        -o "${NR2003_RTS_INITIALIZERS_OBJECT}"
    DEPENDS src/physics/rts_native_module_initializers.cpp "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_RTS_INITIALIZERS_OBJECT}.d"
    VERBATIM)
set_source_files_properties("${NR2003_RTS_INITIALIZERS_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_RTS_INITIALIZERS_OBJECT}")
foreach(NR2003_RTS_STRING_UNIT IN ITEMS rts_string_profiles rts_cstring64)
    set(NR2003_RTS_STRING_SOURCE "src/physics/${NR2003_RTS_STRING_UNIT}.cpp")
    set(NR2003_RTS_STRING_DEFINE)
    if(NR2003_RTS_STRING_UNIT STREQUAL "rts_string_profiles")
        set(NR2003_RTS_STRING_SOURCE src/physics/rts_native_module_initializers.cpp)
        set(NR2003_RTS_STRING_DEFINE -DNR2003_RTS_STRING_PROFILES_ONLY=1)
    endif()
    set(NR2003_RTS_STRING_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>/${NR2003_RTS_STRING_UNIT}.obj")
    add_custom_command(OUTPUT "${NR2003_RTS_STRING_OBJECT}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH -fms-extensions
            -fno-exceptions -fno-rtti -fno-addrsig -fomit-frame-pointer -fno-delete-null-pointer-checks
            -DWIN32=1 -DWIN32_LEAN_AND_MEAN ${NR2003_RTS_STRING_DEFINE}
            "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
            "-O$<IF:$<CONFIG:Debug>,1,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
            "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
            -MMD -MF "${NR2003_RTS_STRING_OBJECT}.d"
            -c "${CMAKE_CURRENT_SOURCE_DIR}/${NR2003_RTS_STRING_SOURCE}" -o "${NR2003_RTS_STRING_OBJECT}"
        DEPENDS "${NR2003_RTS_STRING_SOURCE}" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
        DEPFILE "${NR2003_RTS_STRING_OBJECT}.d"
        VERBATIM)
    set_source_files_properties("${NR2003_RTS_STRING_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    target_sources(nr2003_recovered PRIVATE "${NR2003_RTS_STRING_OBJECT}")
endforeach()
foreach(NR2003_RTS_DIRECTORY_UNIT IN ITEMS rts_directory_frames rts_public_file_operations
        rts_profile_file_open_dispatch rts_public_profile_io rts_conventional_memory
        rts_streaming_source_single rts_archive_bindings rts_session_token transport_file_bindings
        rts_pdevice_import_bindings)
    set(NR2003_RTS_DIRECTORY_SOURCE "src/physics/${NR2003_RTS_DIRECTORY_UNIT}.cpp")
    if(NR2003_RTS_DIRECTORY_UNIT STREQUAL "rts_directory_frames")
        set(NR2003_RTS_DIRECTORY_SOURCE src/physics/rts_directory_operation.cpp)
    elseif(NR2003_RTS_DIRECTORY_UNIT STREQUAL "rts_streaming_source_single")
        set(NR2003_RTS_DIRECTORY_SOURCE src/menus/rts_streaming_source_single.cpp)
    elseif(NR2003_RTS_DIRECTORY_UNIT STREQUAL "transport_file_bindings")
        set(NR2003_RTS_DIRECTORY_SOURCE src/network/transport_file_bindings.cpp)
    elseif(NR2003_RTS_DIRECTORY_UNIT STREQUAL "rts_pdevice_import_bindings")
        set(NR2003_RTS_DIRECTORY_SOURCE src/network/rts_pdevice_import_bindings.cpp)
    endif()
    set(NR2003_RTS_DIRECTORY_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>/${NR2003_RTS_DIRECTORY_UNIT}.obj")
    set(NR2003_RTS_DIRECTORY_IR "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>/${NR2003_RTS_DIRECTORY_UNIT}.ll")
    add_custom_command(OUTPUT "${NR2003_RTS_DIRECTORY_OBJECT}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH -fms-extensions
            -fno-exceptions -fno-rtti -fno-addrsig -fno-stack-protector
            -fomit-frame-pointer -fno-delete-null-pointer-checks -ffunction-sections
            -ftrivial-auto-var-init=uninitialized
            -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX -D_MT -D_DLL
            -DNR2003_RTS_DIRECTORY_FRAMES=1
            "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
            "-O$<IF:$<CONFIG:Debug>,1,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
            "$<$<CONFIG:Debug>:-g;-gcodeview>"
            "-I${CMAKE_CURRENT_SOURCE_DIR}/src" "-I${CMAKE_CURRENT_SOURCE_DIR}/src/physics"
            -MD -MF "${NR2003_RTS_DIRECTORY_OBJECT}.d"
            -S -emit-llvm "${CMAKE_CURRENT_SOURCE_DIR}/${NR2003_RTS_DIRECTORY_SOURCE}" -o "${NR2003_RTS_DIRECTORY_IR}"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -fno-addrsig -fomit-frame-pointer
            "-O$<IF:$<CONFIG:Debug>,1,2>" -c "${NR2003_RTS_DIRECTORY_IR}" -o "${NR2003_RTS_DIRECTORY_OBJECT}"
        DEPENDS "${NR2003_RTS_DIRECTORY_SOURCE}" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
        DEPFILE "${NR2003_RTS_DIRECTORY_OBJECT}.d"
        BYPRODUCTS "${NR2003_RTS_DIRECTORY_IR}"
        COMMAND_EXPAND_LISTS VERBATIM)
    set_source_files_properties("${NR2003_RTS_DIRECTORY_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    if(NR2003_RTS_DIRECTORY_UNIT STREQUAL "transport_file_bindings")
        target_sources(nr2003_transport_rts_compat PRIVATE "${NR2003_RTS_DIRECTORY_OBJECT}")
    elseif(NR2003_RTS_DIRECTORY_UNIT STREQUAL "rts_archive_bindings")
        set(NR2003_RTS_ARCHIVE_BINDINGS_OBJECT "${NR2003_RTS_DIRECTORY_OBJECT}")
    else()
        target_sources(nr2003_recovered PRIVATE "${NR2003_RTS_DIRECTORY_OBJECT}")
    endif()
endforeach()
set(NR2003_WORKER_REFERENCE_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/worker_reference_lifetime.obj")
add_custom_command(OUTPUT "${NR2003_WORKER_REFERENCE_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH -fms-extensions
        -fno-exceptions -fno-rtti -fno-addrsig -fno-stack-protector
        -fno-omit-frame-pointer -fno-delete-null-pointer-checks
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
        "-O$<IF:$<CONFIG:Debug>,1,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "$<$<CONFIG:Debug>:-g;-gcodeview>"
        -MMD -MF "${NR2003_WORKER_REFERENCE_OBJECT}.d"
        -c "${CMAKE_CURRENT_SOURCE_DIR}/src/network/worker_reference_lifetime.cpp"
        -o "${NR2003_WORKER_REFERENCE_OBJECT}"
    DEPENDS src/network/worker_reference_lifetime.cpp src/network/worker_reference_lifetime.h
        "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_WORKER_REFERENCE_OBJECT}.d"
    COMMAND_EXPAND_LISTS VERBATIM)
set_source_files_properties("${NR2003_WORKER_REFERENCE_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_WORKER_REFERENCE_OBJECT}")
set(NR2003_RTS_FLOAT_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>/rts_native_float_startup.obj")
add_custom_command(OUTPUT "${NR2003_RTS_FLOAT_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH
        -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
        -fno-omit-frame-pointer -fno-delete-null-pointer-checks
        -mlong-double-80 -mno-sse -mno-sse2 -mfpmath=387 -mfxsr
        -fno-fast-math -ffp-contract=off -ffp-exception-behavior=ignore
        -DWIN32=1 -DWIN32_LEAN_AND_MEAN -D_MT -D_DLL -Werror=section
        "-O$<IF:$<CONFIG:Debug>,0,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
        -MMD -MF "${NR2003_RTS_FLOAT_OBJECT}.d"
        -c "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/rts_native_float_startup.cpp"
        -o "${NR2003_RTS_FLOAT_OBJECT}"
    DEPENDS src/physics/rts_native_float_startup.cpp "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_RTS_FLOAT_OBJECT}.d"
    VERBATIM)
set_source_files_properties("${NR2003_RTS_FLOAT_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_RTS_FLOAT_OBJECT}")
foreach(NR2003_EXTENDED_SOURCE IN ITEMS
        src/core/task_clock_math.cpp
        src/core/platform_input_calibration_math.cpp
        src/graphics/dxg_surface_filter_math.cpp
        src/menus/sound_bank_resource_metrics.cpp
        src/menus/sound_bank_playback_bridge.cpp
        src/menus/sound_bank_transition.cpp
        src/menus/sound_bank_transition_children.cpp
        src/menus/sound_bank_weights.cpp
        server_sound_bank_playback_bridge
        server_sound_bank_transition
        server_sound_bank_weights
        src/network/recording_ambient.cpp
        src/menus/audio_tick.cpp
        server_audio_tick
        src/menus/audio_buffer_scalar_math.cpp
        server_audio_buffer_scalar_math
        src/menus/sound_bank_primary_mix.cpp
        src/menus/sound_bank_secondary_mix.cpp
        src/menus/sound_bank_zero_render.cpp
        server_sound_bank_primary_mix
        server_sound_bank_secondary_mix
        server_sound_bank_zero_render)
    get_filename_component(NR2003_EXTENDED_UNIT "${NR2003_EXTENDED_SOURCE}" NAME_WE)
    string(REGEX REPLACE "^server_" "" NR2003_EXTENDED_PROFILE_UNIT "${NR2003_EXTENDED_UNIT}")
    if(NOT NR2003_EXTENDED_PROFILE_UNIT STREQUAL NR2003_EXTENDED_UNIT)
        set(NR2003_EXTENDED_SOURCE "src/menus/${NR2003_EXTENDED_PROFILE_UNIT}.cpp")
    endif()
    set(NR2003_EXTENDED_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/${NR2003_EXTENDED_UNIT}.obj")
    if(NR2003_EXTENDED_UNIT STREQUAL "task_clock_math")
        set(NR2003_EXTENDED_DEFINE -DNR2003_TASK_CLOCK_ARITHMETIC=1)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "platform_input_calibration_math")
        set(NR2003_EXTENDED_DEFINE -DNR2003_INPUT_CALIBRATION_X87=1)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "dxg_surface_filter_math")
        set(NR2003_EXTENDED_DEFINE -DNR2003_DXG_EXTENDED_FILTER_MATH=1)
    elseif(NR2003_EXTENDED_PROFILE_UNIT STREQUAL "sound_bank_playback_bridge")
        set(NR2003_EXTENDED_DEFINE -fomit-frame-pointer -fno-rounding-math -ffp-exception-behavior=ignore)
    elseif(NR2003_EXTENDED_UNIT STREQUAL "recording_ambient")
        set(NR2003_EXTENDED_DEFINE -DNR2003_EXTENDED_X87=1 "-I${CMAKE_CURRENT_SOURCE_DIR}/src")
    elseif(NR2003_EXTENDED_PROFILE_UNIT STREQUAL "sound_bank_weights" OR NR2003_EXTENDED_PROFILE_UNIT STREQUAL "audio_tick"
            OR NR2003_EXTENDED_PROFILE_UNIT STREQUAL "audio_buffer_scalar_math")
        set(NR2003_EXTENDED_DEFINE -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX "-I${CMAKE_CURRENT_SOURCE_DIR}/src")
    else()
        unset(NR2003_EXTENDED_DEFINE)
    endif()
    if(NOT NR2003_EXTENDED_PROFILE_UNIT STREQUAL NR2003_EXTENDED_UNIT)
        list(APPEND NR2003_EXTENDED_DEFINE -DNR2003_SERVER_AUDIO=1)
    endif()
    add_custom_command(OUTPUT "${NR2003_EXTENDED_OBJECT}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH
            -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig -fno-omit-frame-pointer
            -mlong-double-80 -mno-sse -mno-sse2 -mfpmath=387 -fno-fast-math -fno-math-errno
            -ffp-contract=off -frounding-math -ffp-exception-behavior=strict
            ${NR2003_EXTENDED_DEFINE} -Wall -Wextra -Werror
            "-O$<IF:$<CONFIG:Debug>,0,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
            "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
            "$<$<CONFIG:Debug>:-g;-gcodeview>"
            "-I${CMAKE_CURRENT_SOURCE_DIR}/src/core"
            -MMD -MF "${NR2003_EXTENDED_OBJECT}.d"
            -c "${CMAKE_CURRENT_SOURCE_DIR}/${NR2003_EXTENDED_SOURCE}"
            -o "${NR2003_EXTENDED_OBJECT}"
        DEPENDS "${NR2003_EXTENDED_SOURCE}" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
        DEPFILE "${NR2003_EXTENDED_OBJECT}.d"
        COMMAND_EXPAND_LISTS VERBATIM)
    set_source_files_properties("${NR2003_EXTENDED_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    target_sources(nr2003_recovered PRIVATE "${NR2003_EXTENDED_OBJECT}")
endforeach()
set(NR2003_TASK_FEEDBACK_RESET_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/task_feedback_reset.cpp")
set(NR2003_TASK_FEEDBACK_RESET_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/task_feedback_reset.obj")
set(NR2003_TASK_FEEDBACK_RESET_IR "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/task_feedback_reset.ll")
add_custom_command(OUTPUT "${NR2003_TASK_FEEDBACK_RESET_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH
        -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
        -fomit-frame-pointer -fno-delete-null-pointer-checks
        -mlong-double-80 -mno-sse -mno-sse2 -mfpmath=387
        -fno-fast-math -fno-math-errno -ffp-contract=off
        -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX -D_MT -D_DLL
        -Wall -Wextra -Werror
        "-O$<IF:$<CONFIG:Debug>,1,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
        "$<$<CONFIG:Debug>:-g;-gcodeview>"
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
        -MD -MF "${NR2003_TASK_FEEDBACK_RESET_OBJECT}.d"
        -S -emit-llvm "${NR2003_TASK_FEEDBACK_RESET_SOURCE}"
        -o "${NR2003_TASK_FEEDBACK_RESET_IR}"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc
        "-O$<IF:$<CONFIG:Debug>,1,2>" -fno-addrsig
        -c "${NR2003_TASK_FEEDBACK_RESET_IR}" -o "${NR2003_TASK_FEEDBACK_RESET_OBJECT}"
    DEPENDS "${NR2003_TASK_FEEDBACK_RESET_SOURCE}" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_TASK_FEEDBACK_RESET_OBJECT}.d"
    BYPRODUCTS "${NR2003_TASK_FEEDBACK_RESET_IR}"
    COMMAND_EXPAND_LISTS VERBATIM)
set_source_files_properties("${NR2003_TASK_FEEDBACK_RESET_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_TASK_FEEDBACK_RESET_OBJECT}")
# Keep physical caller homes opaque to cross-module argument elimination.
set(NR2003_LAYOUT_PRIMITIVES_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/menus/layout_primitives.cpp")
set(NR2003_LAYOUT_PRIMITIVES_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/layout_primitives.obj")
set(NR2003_LAYOUT_PRIMITIVES_IR "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/layout_primitives.ll")
add_custom_command(OUTPUT "${NR2003_LAYOUT_PRIMITIVES_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH
        -fno-lto -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
        -fno-omit-frame-pointer -fno-delete-null-pointer-checks
        -mlong-double-80 -mno-sse -mfpmath=387 -fno-fast-math -ffp-contract=off
        -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX -D_MT -D_DLL
        "-O$<IF:$<CONFIG:Debug>,1,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
        "$<$<CONFIG:Debug>:-g;-gcodeview>"
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src" "-I${CMAKE_CURRENT_SOURCE_DIR}/src/graphics"
        -MD -MF "${NR2003_LAYOUT_PRIMITIVES_OBJECT}.d"
        -S -emit-llvm "${NR2003_LAYOUT_PRIMITIVES_SOURCE}" -o "${NR2003_LAYOUT_PRIMITIVES_IR}"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc
        -fno-lto "-O$<IF:$<CONFIG:Debug>,1,2>" -fno-addrsig
        -c "${NR2003_LAYOUT_PRIMITIVES_IR}" -o "${NR2003_LAYOUT_PRIMITIVES_OBJECT}"
    DEPENDS "${NR2003_LAYOUT_PRIMITIVES_SOURCE}" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_LAYOUT_PRIMITIVES_OBJECT}.d"
    BYPRODUCTS "${NR2003_LAYOUT_PRIMITIVES_IR}"
    COMMAND_EXPAND_LISTS VERBATIM)
set_source_files_properties("${NR2003_LAYOUT_PRIMITIVES_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_LAYOUT_PRIMITIVES_OBJECT}")
# O1 keeps the setter's argument read after EnterCriticalSection.
set(NR2003_GAME_VIEW_NATIVE_CLOSE_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/game_server_view_transfer.obj")
add_custom_command(OUTPUT "${NR2003_GAME_VIEW_NATIVE_CLOSE_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH
        -fms-extensions -fexceptions -fcxx-exceptions -fno-addrsig
        -fno-omit-frame-pointer -DWIN32=1 -DWIN32_LEAN_AND_MEAN
        -DNR2003_GAME_VIEW_NATIVE_CLOSE=1 -Wall -Wextra -H
        "-O$<IF:$<CONFIG:Debug>,1,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
        "$<$<CONFIG:Debug>:-g;-gcodeview>"
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src/core"
        -MMD -MF "${NR2003_GAME_VIEW_NATIVE_CLOSE_OBJECT}.d"
        -c "${CMAKE_CURRENT_SOURCE_DIR}/src/core/game_server_view_transfer.cpp"
        -o "${NR2003_GAME_VIEW_NATIVE_CLOSE_OBJECT}"
    DEPENDS src/core/game_server_view_transfer.cpp "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_GAME_VIEW_NATIVE_CLOSE_OBJECT}.d"
    COMMAND_EXPAND_LISTS
    VERBATIM)
set_source_files_properties("${NR2003_GAME_VIEW_NATIVE_CLOSE_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_GAME_VIEW_NATIVE_CLOSE_OBJECT}")
# Clang keeps the nine native-thiscall entries in one readable source unit.
set(NR2003_OGL_RESOURCE_RECORDS_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/ogl_resource_records.obj")
set(NR2003_OGL_RESOURCE_RECORDS_IR "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/ogl_resource_records.ll")
add_custom_command(OUTPUT "${NR2003_OGL_RESOURCE_RECORDS_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH
        -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
        -fno-omit-frame-pointer -fno-delete-null-pointer-checks
        -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX -D_MT -D_DLL
        "-O$<IF:$<CONFIG:Debug>,0,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
        "$<$<CONFIG:Debug>:-g;-gcodeview>"
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src/graphics"
        -MD -MF "${NR2003_OGL_RESOURCE_RECORDS_OBJECT}.d"
        -S -emit-llvm "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/ogl_resource_records.cpp"
        -o "${NR2003_OGL_RESOURCE_RECORDS_IR}"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc
        "-O$<IF:$<CONFIG:Debug>,0,2>" -fno-addrsig
        -c "${NR2003_OGL_RESOURCE_RECORDS_IR}" -o "${NR2003_OGL_RESOURCE_RECORDS_OBJECT}"
    DEPENDS src/graphics/ogl_resource_records.cpp "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_OGL_RESOURCE_RECORDS_OBJECT}.d"
    BYPRODUCTS "${NR2003_OGL_RESOURCE_RECORDS_IR}"
    COMMAND_EXPAND_LISTS
    VERBATIM)
set_source_files_properties("${NR2003_OGL_RESOURCE_RECORDS_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_OGL_RESOURCE_RECORDS_OBJECT}")
set(NR2003_OGL_NATIVE_OBJECTS "${NR2003_OGL_RESOURCE_RECORDS_OBJECT}")
foreach(NR2003_OGL_NATIVE_UNIT IN ITEMS
        ogl_base_three_word_leaf ogl_auxiliary_vector ogl_transform_delete ogl_character_search
        ogl_compiled_state_tables ogl_node_descriptor_factories ogl_point_light_data
        ogl_white_resource_data ogl_material_lifetime_table)
    set(NR2003_OGL_NATIVE_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/${NR2003_OGL_NATIVE_UNIT}.cpp")
    set(NR2003_OGL_NATIVE_DEBUG_OPT 0)
    set(NR2003_OGL_NATIVE_FRAME_FLAG -fno-omit-frame-pointer)
    set(NR2003_OGL_NATIVE_DEFINES -Werror=section)
    if(NR2003_OGL_NATIVE_UNIT STREQUAL "ogl_base_three_word_leaf")
        set(NR2003_OGL_NATIVE_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/ogl_compiled_state_values.cpp")
        set(NR2003_OGL_NATIVE_DEBUG_OPT 1)
        set(NR2003_OGL_NATIVE_FRAME_FLAG -fomit-frame-pointer)
        set(NR2003_OGL_NATIVE_DEFINES -DNR2003_OGL_BASE_THREE_WORD_LEAF=1)
    endif()
    if(NR2003_OGL_NATIVE_UNIT STREQUAL "ogl_material_lifetime_table")
        set(NR2003_OGL_NATIVE_DEBUG_OPT 1)
        set(NR2003_OGL_NATIVE_FRAME_FLAG -fomit-frame-pointer)
    endif()
    if(NR2003_OGL_NATIVE_UNIT STREQUAL "ogl_auxiliary_vector")
        set(NR2003_OGL_NATIVE_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/ogl_resource_view.cpp")
        set(NR2003_OGL_NATIVE_DEBUG_OPT 1)
        set(NR2003_OGL_NATIVE_FRAME_FLAG -fomit-frame-pointer)
        set(NR2003_OGL_NATIVE_DEFINES -DNR2003_OGL_AUXILIARY_VECTOR_ONLY=1)
    endif()
    if(NR2003_OGL_NATIVE_UNIT STREQUAL "ogl_transform_delete")
        set(NR2003_OGL_NATIVE_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/ogl_resource_view.cpp")
        set(NR2003_OGL_NATIVE_DEBUG_OPT 1)
        set(NR2003_OGL_NATIVE_FRAME_FLAG -fomit-frame-pointer)
        set(NR2003_OGL_NATIVE_DEFINES -DNR2003_OGL_TRANSFORM_DELETE_ONLY=1)
    endif()
    if(NR2003_OGL_NATIVE_UNIT STREQUAL "ogl_character_search")
        set(NR2003_OGL_NATIVE_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/ogl_crt_strings.cpp")
        set(NR2003_OGL_NATIVE_DEBUG_OPT 1)
        set(NR2003_OGL_NATIVE_FRAME_FLAG -fomit-frame-pointer)
        set(NR2003_OGL_NATIVE_DEFINES -DNR2003_OGL_CHARACTER_ONLY=1)
    endif()
    set(NR2003_OGL_NATIVE_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/${NR2003_OGL_NATIVE_UNIT}.obj")
    set(NR2003_OGL_NATIVE_IR "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/${NR2003_OGL_NATIVE_UNIT}.ll")
    set(NR2003_OGL_NATIVE_COMPILED_OBJECT "${NR2003_OGL_NATIVE_OBJECT}")
    if(NR2003_OGL_NATIVE_UNIT STREQUAL "ogl_compiled_state_tables")
        set(NR2003_OGL_NATIVE_COMPILED_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/${NR2003_OGL_NATIVE_UNIT}.raw.obj")
    endif()
    add_custom_command(OUTPUT "${NR2003_OGL_NATIVE_COMPILED_OBJECT}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH
            -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
            "${NR2003_OGL_NATIVE_FRAME_FLAG}" -fno-delete-null-pointer-checks
            -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX -D_MT -D_DLL
            "-O$<IF:$<CONFIG:Debug>,${NR2003_OGL_NATIVE_DEBUG_OPT},2>"
            "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
            "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
            "$<$<CONFIG:Debug>:-g;-gcodeview>"
            ${NR2003_OGL_NATIVE_DEFINES}
            "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
            "-I${CMAKE_CURRENT_SOURCE_DIR}/src/graphics"
            -MD -MF "${NR2003_OGL_NATIVE_OBJECT}.d"
            -S -emit-llvm "${NR2003_OGL_NATIVE_SOURCE}"
            -o "${NR2003_OGL_NATIVE_IR}"
        COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc
            "-O$<IF:$<CONFIG:Debug>,${NR2003_OGL_NATIVE_DEBUG_OPT},2>" -fno-addrsig
            -c "${NR2003_OGL_NATIVE_IR}" -o "${NR2003_OGL_NATIVE_COMPILED_OBJECT}"
        DEPENDS "${NR2003_OGL_NATIVE_SOURCE}" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
        DEPFILE "${NR2003_OGL_NATIVE_OBJECT}.d"
        BYPRODUCTS "${NR2003_OGL_NATIVE_IR}"
        COMMAND_EXPAND_LISTS
        VERBATIM)
    if(NR2003_OGL_NATIVE_UNIT STREQUAL "ogl_compiled_state_tables")
        add_custom_command(OUTPUT "${NR2003_OGL_NATIVE_OBJECT}"
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-ogl-interface-data.py"
                --object "${NR2003_OGL_NATIVE_COMPILED_OBJECT}" --output "${NR2003_OGL_NATIVE_OBJECT}"
            DEPENDS "${NR2003_OGL_NATIVE_COMPILED_OBJECT}" tools/make-ogl-interface-data.py
                tools/publish-coff-views.py
            BYPRODUCTS "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/${NR2003_OGL_NATIVE_UNIT}.recipe.json"
                "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/${NR2003_OGL_NATIVE_UNIT}.layout.json"
                "${NR2003_OGL_NATIVE_OBJECT}.views.json"
            WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
            VERBATIM)
    endif()
    set_source_files_properties("${NR2003_OGL_NATIVE_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    target_sources(nr2003_recovered PRIVATE "${NR2003_OGL_NATIVE_OBJECT}")
    list(APPEND NR2003_OGL_NATIVE_OBJECTS "${NR2003_OGL_NATIVE_OBJECT}")
endforeach()
add_custom_target(nr2003_ogl_native_objects DEPENDS ${NR2003_OGL_NATIVE_OBJECTS})
add_dependencies(nr2003_ogl_native_objects nr2003_recovered)
set(NR2003_RTS_FILE_TAIL_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/physics/rts_file_dispatch_closure.cpp")
set(NR2003_RTS_FILE_TAIL_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>/rts_file_tail_leaves.obj")
set(NR2003_RTS_FILE_TAIL_IR "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>/rts_file_tail_leaves.ll")
add_custom_command(OUTPUT "${NR2003_RTS_FILE_TAIL_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/rts/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH
        -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
        -fomit-frame-pointer -fno-delete-null-pointer-checks -ffunction-sections
        -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX -D_MT -D_DLL
        -DNR2003_RTS_FILE_TAIL_LEAVES=1
        "-O$<IF:$<CONFIG:Debug>,1,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
        "$<$<CONFIG:Debug>:-g;-gcodeview>"
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src" "-I${CMAKE_CURRENT_SOURCE_DIR}/src/physics"
        -MD -MF "${NR2003_RTS_FILE_TAIL_OBJECT}.d"
        -S -emit-llvm "${NR2003_RTS_FILE_TAIL_SOURCE}" -o "${NR2003_RTS_FILE_TAIL_IR}"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc
        "-O$<IF:$<CONFIG:Debug>,1,2>" -fno-addrsig
        -c "${NR2003_RTS_FILE_TAIL_IR}" -o "${NR2003_RTS_FILE_TAIL_OBJECT}"
    DEPENDS "${NR2003_RTS_FILE_TAIL_SOURCE}" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_RTS_FILE_TAIL_OBJECT}.d"
    BYPRODUCTS "${NR2003_RTS_FILE_TAIL_IR}"
    COMMAND_EXPAND_LISTS VERBATIM)
set_source_files_properties("${NR2003_RTS_FILE_TAIL_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_RTS_FILE_TAIL_OBJECT}")
add_custom_target(nr2003_rts_native_objects DEPENDS "${NR2003_RTS_FILE_TAIL_OBJECT}")
add_dependencies(nr2003_rts_native_objects nr2003_recovered)
set(NR2003_OGL_RESOURCE_MATRIX_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/ogl_resource_matrix.obj")
set(NR2003_OGL_RESOURCE_MATRIX_IR "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>/ogl_resource_matrix.ll")
add_custom_command(OUTPUT "${NR2003_OGL_RESOURCE_MATRIX_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/x87/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH
        -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
        -fno-omit-frame-pointer -fno-delete-null-pointer-checks
        -mlong-double-80 -mno-sse -mno-sse2 -mfpmath=387
        -fno-fast-math -ffp-contract=off -frounding-math -ffp-exception-behavior=strict
        -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX -D_MT -D_DLL -Werror=section
        -DNR2003_EXTENDED_X87=1
        "-O$<IF:$<CONFIG:Debug>,0,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
        "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
        "$<$<CONFIG:Debug>:-g;-gcodeview>"
        "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
        -MMD -MF "${NR2003_OGL_RESOURCE_MATRIX_OBJECT}.d"
        -S -emit-llvm "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/ogl_resource_matrix.cpp"
        -o "${NR2003_OGL_RESOURCE_MATRIX_IR}"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc
        "-O$<IF:$<CONFIG:Debug>,0,2>" -fno-addrsig
        -c "${NR2003_OGL_RESOURCE_MATRIX_IR}" -o "${NR2003_OGL_RESOURCE_MATRIX_OBJECT}"
    DEPENDS src/graphics/ogl_resource_matrix.cpp "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    DEPFILE "${NR2003_OGL_RESOURCE_MATRIX_OBJECT}.d"
    BYPRODUCTS "${NR2003_OGL_RESOURCE_MATRIX_IR}"
    COMMAND_EXPAND_LISTS
    VERBATIM)
set_source_files_properties("${NR2003_OGL_RESOURCE_MATRIX_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_OGL_RESOURCE_MATRIX_OBJECT}")
set(NR2003_MAIN_DATA_RAW "${CMAKE_CURRENT_BINARY_DIR}/main/$<CONFIG>/main-data.raw.obj")
set(NR2003_MAIN_DATA_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/main/$<CONFIG>/main-data.views.obj")
add_custom_command(OUTPUT "${NR2003_MAIN_DATA_OBJECT}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/main/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH
        -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
        -Werror=section -Werror=unknown-pragmas -O0
        -c "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/main_static_data.cpp"
        -o "${NR2003_MAIN_DATA_RAW}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/publish-coff-views.py"
        "${NR2003_MAIN_DATA_RAW}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/main-static-views.json"
        --output "${NR2003_MAIN_DATA_OBJECT}"
    DEPENDS src/runtime/main_static_data.cpp tools/main-static-views.json
        tools/publish-coff-views.py "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    BYPRODUCTS "${NR2003_MAIN_DATA_RAW}" "${NR2003_MAIN_DATA_OBJECT}.views.json"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    VERBATIM)
set_source_files_properties("${NR2003_MAIN_DATA_OBJECT}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_MAIN_DATA_OBJECT}")
set(NR2003_SERVER_STARTUP_RAW "${CMAKE_CURRENT_BINARY_DIR}/server/$<CONFIG>/server-startup-data.raw.obj")
set(NR2003_SERVER_STARTUP_DATA "${CMAKE_CURRENT_BINARY_DIR}/server/$<CONFIG>/server-startup-data.obj")
add_custom_command(OUTPUT "${NR2003_SERVER_STARTUP_DATA}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/server/$<CONFIG>"
    COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH
        -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig
        -Werror=section -Werror=unknown-pragmas -O0
        -c "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/server_static_data.cpp"
        -o "${NR2003_SERVER_STARTUP_RAW}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/publish-coff-views.py"
        "${NR2003_SERVER_STARTUP_RAW}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/server-static-views.json"
        --output "${NR2003_SERVER_STARTUP_DATA}"
    DEPENDS src/runtime/server_static_data.cpp tools/server-static-views.json
        tools/publish-coff-views.py "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
    BYPRODUCTS "${NR2003_SERVER_STARTUP_RAW}" "${NR2003_SERVER_STARTUP_DATA}.views.json"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    VERBATIM)
set_source_files_properties("${NR2003_SERVER_STARTUP_DATA}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
target_sources(nr2003_recovered PRIVATE "${NR2003_SERVER_STARTUP_DATA}")
foreach(module IN ITEMS main server)
    set(zero_source "src/runtime/${module}_image_data.cpp")
    set(zero_views "${CMAKE_CURRENT_SOURCE_DIR}/tools/${module}-data-views.json")
    set(zero_object "${CMAKE_CURRENT_BINARY_DIR}/${module}/$<CONFIG>/${module}-zero.views.obj")
    add_custom_command(OUTPUT "${zero_object}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/${module}/$<CONFIG>"
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-main-data.py"
            --build --compiler "${CMAKE_CXX_COMPILER}" --zero-views "${zero_views}"
            --zero-module "${module}" --output "${zero_object}"
        DEPENDS "${zero_source}" tools/make-main-data.py tools/publish-coff-views.py
            "${zero_views}" "${CMAKE_CXX_COMPILER}" "${CMAKE_CURRENT_LIST_FILE}"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        VERBATIM)
    set_source_files_properties("${zero_object}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    target_sources(nr2003_recovered PRIVATE "${zero_object}")
endforeach()

# Keep the native entry's SEH3 frame ABI and recovered dispatcher.
get_filename_component(NR2003_LLVM_DIRECTORY "${NR2003_X87_CXX}" DIRECTORY)
find_program(NR2003_COFF_COPY NAMES llvm-objcopy HINTS "${NR2003_LLVM_DIRECTORY}" REQUIRED)
find_program(NR2003_DLLTOOL NAMES llvm-dlltool HINTS "${NR2003_LLVM_DIRECTORY}" REQUIRED)
set(NR2003_D3D8_IMPORTS "${CMAKE_CURRENT_BINARY_DIR}/d3d8_legacy.lib")
add_custom_command(OUTPUT "${NR2003_D3D8_IMPORTS}"
    COMMAND "${NR2003_DLLTOOL}" -m i386 -k
        -d "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/d3d8_legacy.def" -l "${NR2003_D3D8_IMPORTS}"
    DEPENDS src/runtime/d3d8_legacy.def
    VERBATIM)
add_custom_target(d3d8_legacy_imports DEPENDS "${NR2003_D3D8_IMPORTS}")
set(NR2003_BINKW32_IMPORTS "${CMAKE_CURRENT_BINARY_DIR}/binkw32_imports.lib")
add_custom_command(OUTPUT "${NR2003_BINKW32_IMPORTS}"
    COMMAND "${NR2003_DLLTOOL}" -m i386
        -d "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/binkw32_imports.def" -l "${NR2003_BINKW32_IMPORTS}"
    DEPENDS src/runtime/binkw32_imports.def
    VERBATIM)
add_custom_target(binkw32_imports DEPENDS "${NR2003_BINKW32_IMPORTS}")
set(NR2003_main_ENTRY_SOURCE src/core/crt_process_entry.cpp)
set(NR2003_server_ENTRY_SOURCE src/core/server_process_entry.cpp)
foreach(module IN ITEMS main server)
    set(entry_target "nr2003_${module}_entry_source")
    set(entry_directory "${CMAKE_CURRENT_SOURCE_DIR}/.local/${module}-build/$<CONFIG>")
    set(entry_object "${entry_directory}/${module}-entry.obj")
    add_library(${entry_target} OBJECT EXCLUDE_FROM_ALL "${NR2003_${module}_ENTRY_SOURCE}")
    target_include_directories(${entry_target} PRIVATE src)
    target_compile_features(${entry_target} PRIVATE cxx_std_17)
    target_compile_definitions(${entry_target} PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN NOMINMAX)
    target_compile_options(${entry_target} PRIVATE /W4 /WX /EHsc /Oy- /GS- /Gy)
    set_property(TARGET ${entry_target} PROPERTY INTERPROCEDURAL_OPTIMIZATION FALSE)
    add_custom_command(OUTPUT "${entry_object}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${entry_directory}"
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make-main-entry.py"
            --module "${module}" --object "$<TARGET_OBJECTS:${entry_target}>"
            --objcopy "${NR2003_COFF_COPY}" --output "${entry_object}"
        DEPENDS ${entry_target} "$<TARGET_OBJECTS:${entry_target}>"
            tools/make-main-entry.py tools/publish-coff-views.py "${NR2003_COFF_COPY}"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        VERBATIM)
    set_source_files_properties("${entry_object}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    target_sources(nr2003_recovered PRIVATE "${entry_object}")
    add_dependencies(nr2003_recovered ${entry_target})

    # The EXEs use the same public names but different CRT and table owners.
    set(export_defines)
    if(module STREQUAL "server")
        set(export_defines -DNR2003_BUILD_SERVER_INITIALIZERS=1)
    endif()
    foreach(unit IN ITEMS profile_cstring_exports profile_single_value_exports
            autochat_profile_startup big_integer_startup native_class_exports)
        set(export_source "${CMAKE_CURRENT_SOURCE_DIR}/src/core/${unit}.cpp")
        set(export_object "${entry_directory}/${module}-${unit}.obj")
        add_custom_command(OUTPUT "${export_object}"
            COMMAND "${CMAKE_COMMAND}" -E make_directory "${entry_directory}"
            COMMAND "${NR2003_X87_CXX}" --target=i686-pc-windows-msvc -std=c++17 -D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH
                -fms-extensions -fno-exceptions -fno-rtti -fno-addrsig -fno-strict-aliasing
                -ffunction-sections -fno-omit-frame-pointer
                -DWIN32=1 -DWIN32_LEAN_AND_MEAN -DNOMINMAX ${export_defines}
                "-O$<IF:$<CONFIG:Debug>,0,2>" "$<IF:$<CONFIG:Debug>,-D_DEBUG,-DNDEBUG>"
                "-fms-runtime-lib=$<IF:$<CONFIG:Debug>,dll_dbg,dll>"
                "$<$<CONFIG:Debug>:-g;-gcodeview>"
                -Wall -Wextra -Werror "-I${CMAKE_CURRENT_SOURCE_DIR}/src"
                -MD -MF "${export_object}.d" -c "${export_source}" -o "${export_object}"
            DEPENDS "${export_source}" "${NR2003_X87_CXX}" "${CMAKE_CURRENT_LIST_FILE}"
            DEPFILE "${export_object}.d"
            COMMAND_EXPAND_LISTS VERBATIM)
        set_source_files_properties("${export_object}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
        if(unit STREQUAL "native_class_exports")
            set(NR2003_${module}_CLASS_EXPORT_OBJECT "${export_object}")
        else()
            target_sources(nr2003_recovered PRIVATE "${export_object}")
        endif()
    endforeach()
endforeach()

add_library(nr2003_server_crt_support OBJECT EXCLUDE_FROM_ALL src/core/server_startup.cpp src/core/server_startup_data.cpp)
target_include_directories(nr2003_server_crt_support PRIVATE src)
target_compile_features(nr2003_server_crt_support PRIVATE cxx_std_17)
target_compile_definitions(nr2003_server_crt_support PRIVATE WIN32=1 WIN32_LEAN_AND_MEAN NOMINMAX)
target_compile_options(nr2003_server_crt_support PRIVATE /W4 /WX /EHsc /Oy- /GS- /Gy)
set_property(TARGET nr2003_server_crt_support PROPERTY INTERPROCEDURAL_OPTIMIZATION FALSE)
target_sources(nr2003_recovered PRIVATE $<TARGET_OBJECTS:nr2003_server_crt_support>)

# Keep Config objects separate from Main and its notification storage.
