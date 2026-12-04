find_package(Git REQUIRED)
set(revision 21d28f727ad395b59394815ef76012e432f7e4e5)
set(build "${WORK_DIR}/build")

if(DEFINED SOURCE_DIR AND EXISTS "${SOURCE_DIR}/CMakeLists.txt")
    set(source "${SOURCE_DIR}")
    set(using_submodule TRUE)
elseif(EXISTS "${CMAKE_CURRENT_LIST_DIR}/../third_party/DirectXShaderCompiler/CMakeLists.txt")
    set(source "${CMAKE_CURRENT_LIST_DIR}/../third_party/DirectXShaderCompiler")
    set(using_submodule TRUE)
else()
    set(source "${WORK_DIR}/source")
    set(using_submodule FALSE)
endif()

function(run_git)
    execute_process(COMMAND "${GIT_EXECUTABLE}" -C "${source}" ${ARGN}
        COMMAND_ERROR_IS_FATAL ANY)
endfunction()

if(NOT using_submodule)
    file(MAKE_DIRECTORY "${source}")
    if(NOT EXISTS "${source}/.git")
        run_git(init -q)
    endif()
    execute_process(COMMAND "${GIT_EXECUTABLE}" -C "${source}" rev-parse HEAD
        RESULT_VARIABLE head_status OUTPUT_VARIABLE head OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
    if(head_status)
        run_git(fetch --depth=1 https://github.com/microsoft/DirectXShaderCompiler.git "${revision}")
        run_git(checkout --detach "${revision}")
    elseif(NOT head STREQUAL revision)
        message(FATAL_ERROR "The DXC source under ${source} does not match ${revision}.")
    endif()
endif()

if(NOT EXISTS "${source}/external/DirectX-Headers/CMakeLists.txt"
    OR NOT EXISTS "${source}/external/SPIRV-Headers/CMakeLists.txt"
    OR NOT EXISTS "${source}/external/SPIRV-Tools/CMakeLists.txt")
    run_git(submodule update --init --depth=1 external/DirectX-Headers external/SPIRV-Headers external/SPIRV-Tools)
endif()

# Both stock DLLs export the allocator form at ordinal 1.
# Save originals so the submodule working tree is restored cleanly after building.
set(dxc_def_files dxcompiler/DXCompiler.def dxildll/dxildll.def)
foreach(definition IN LISTS dxc_def_files)
    set(path "${source}/tools/clang/tools/${definition}")
    file(READ "${path}" exports)
    set("orig_${definition}" "${exports}")
    string(REPLACE "DxcCreateInstance\n    DxcCreateInstance2" "DxcCreateInstance @2\n    DxcCreateInstance2 @1" patched "${exports}")
    if(NOT patched MATCHES "DxcCreateInstance @2\n    DxcCreateInstance2 @1")
        message(FATAL_ERROR "Unexpected DXC export list in ${path}.")
    endif()
    if(NOT exports STREQUAL patched)
        file(WRITE "${path}" "${patched}")
    endif()
endforeach()

set(dxc_configure_args
    -S "${source}" -B "${build}"
    -C "${source}/cmake/caches/PredefinedParams.cmake"
    -DCMAKE_POLICY_VERSION_MINIMUM=3.10
    "-DPython3_EXECUTABLE=${PYTHON}"
    -DHLSL_INCLUDE_TESTS=OFF
    -DLLVM_INCLUDE_TESTS=OFF
    -DLLVM_INCLUDE_EXAMPLES=OFF
    -DLLVM_INCLUDE_DOCS=OFF
    -DSPIRV_BUILD_TESTS=OFF
    -DHLSL_BUILD_DXILCONV=OFF
    -DENABLE_SPIRV_CODEGEN=ON
    -DLLVM_ENABLE_LTO=OFF
    "-DHLSL_FIXED_VERSION_LOCATION=${CMAKE_CURRENT_LIST_DIR}/dxc-resource-version"
)
if(DEFINED GENERATOR AND NOT GENERATOR STREQUAL "")
    list(APPEND dxc_configure_args -G "${GENERATOR}")
    if(GENERATOR MATCHES "^Visual Studio")
        list(APPEND dxc_configure_args -A Win32)
        if(DEFINED VS_INSTANCE AND NOT VS_INSTANCE STREQUAL "")
            list(APPEND dxc_configure_args "-DCMAKE_GENERATOR_INSTANCE=${VS_INSTANCE}")
        endif()
    endif()
elseif(WIN32)
    list(APPEND dxc_configure_args -A Win32)
endif()
if(DEFINED CMAKE_BUILD_TYPE AND NOT CMAKE_BUILD_TYPE STREQUAL "")
    list(APPEND dxc_configure_args "-DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}")
endif()

# The default HLSL_EMBED_VERSION mode copies version.inc from this location.
# Do not enable HLSL_ENABLE_FIXED_VER: it also changes the dxcversion.inc generator mode.
execute_process(COMMAND "${CMAKE_COMMAND}" ${dxc_configure_args}
    RESULT_VARIABLE configure_status)

if(configure_status EQUAL 0)
    execute_process(COMMAND "${CMAKE_COMMAND}" --build "${build}" --config Release
        --target dxc dxcompiler dxildll --parallel
        RESULT_VARIABLE build_status)
else()
    set(build_status "${configure_status}")
endif()

# Restore .def files so third_party/DirectXShaderCompiler remains clean.
if(using_submodule)
    foreach(definition IN LISTS dxc_def_files)
        set(path "${source}/tools/clang/tools/${definition}")
        file(WRITE "${path}" "${orig_${definition}}")
    endforeach()
endif()

if(NOT configure_status EQUAL 0)
    message(FATAL_ERROR "DXC CMake configure failed with exit code ${configure_status}.")
endif()
if(NOT build_status EQUAL 0)
    message(FATAL_ERROR "DXC build failed with exit code ${build_status}.")
endif()
