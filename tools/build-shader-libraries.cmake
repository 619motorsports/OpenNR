find_package(Git REQUIRED)
set(revision 21d28f727ad395b59394815ef76012e432f7e4e5)
set(source "${WORK_DIR}/source")
set(build "${WORK_DIR}/build")
file(MAKE_DIRECTORY "${source}")

function(run_git)
    execute_process(COMMAND "${GIT_EXECUTABLE}" -C "${source}" ${ARGN}
        COMMAND_ERROR_IS_FATAL ANY)
endfunction()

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
run_git(submodule update --init --depth=1 external/DirectX-Headers external/SPIRV-Headers external/SPIRV-Tools)

# Both stock DLLs export the allocator form at ordinal 1.
foreach(definition IN ITEMS dxcompiler/DXCompiler.def dxildll/dxildll.def)
    set(path "${source}/tools/clang/tools/${definition}")
    file(READ "${path}" exports)
    string(REPLACE "DxcCreateInstance\n    DxcCreateInstance2" "DxcCreateInstance @2\n    DxcCreateInstance2 @1" patched "${exports}")
    if(NOT patched MATCHES "DxcCreateInstance @2\n    DxcCreateInstance2 @1")
        message(FATAL_ERROR "Unexpected DXC export list in ${path}.")
    endif()
    if(NOT exports STREQUAL patched)
        file(WRITE "${path}" "${patched}")
    endif()
endforeach()

# The default HLSL_EMBED_VERSION mode copies version.inc from this location.
# Do not enable HLSL_ENABLE_FIXED_VER: it also changes the dxcversion.inc generator mode.
execute_process(COMMAND "${CMAKE_COMMAND}" -S "${source}" -B "${build}"
    -G "${GENERATOR}" -A Win32 "-DCMAKE_GENERATOR_INSTANCE=${VS_INSTANCE}"
    -C "${source}/cmake/caches/PredefinedParams.cmake"
    -DCMAKE_POLICY_VERSION_MINIMUM=3.10 "-DPython3_EXECUTABLE=${PYTHON}"
    -DHLSL_INCLUDE_TESTS=OFF -DLLVM_INCLUDE_TESTS=OFF -DSPIRV_BUILD_TESTS=OFF
    -DHLSL_BUILD_DXILCONV=OFF -DENABLE_SPIRV_CODEGEN=ON -DLLVM_ENABLE_LTO=OFF
    "-DHLSL_FIXED_VERSION_LOCATION=${CMAKE_CURRENT_LIST_DIR}/dxc-resource-version"
    COMMAND_ERROR_IS_FATAL ANY)
execute_process(COMMAND "${CMAKE_COMMAND}" --build "${build}" --config Release
    --target dxcompiler dxildll --parallel 6 COMMAND_ERROR_IS_FATAL ANY)
