# Configure SDL3 (static library) for cross-platform video, Vulkan, audio, input & haptics.
# Prefers the pinned third_party/SDL git submodule and falls back to FetchContent if uninitialized.

set(NR2003_SDL3_TAG "release-3.2.8" CACHE STRING "Pinned SDL3 release tag")
set(NR2003_SDL3_SUBMODULE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/SDL")

set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SDL_DISABLE_INSTALL ON CACHE BOOL "" FORCE)
set(SDL_DISABLE_UNINSTALL ON CACHE BOOL "" FORCE)

# Enable core video, Vulkan, audio, input, haptic, and event subsystems.
set(SDL_VIDEO ON CACHE BOOL "" FORCE)
set(SDL_VULKAN ON CACHE BOOL "" FORCE)
set(SDL_AUDIO ON CACHE BOOL "" FORCE)
set(SDL_EVENTS ON CACHE BOOL "" FORCE)
set(SDL_JOYSTICK ON CACHE BOOL "" FORCE)
set(SDL_HAPTIC ON CACHE BOOL "" FORCE)
set(SDL_GAMEPAD ON CACHE BOOL "" FORCE)

# Disable unneeded backends for faster builds.
set(SDL_RENDER OFF CACHE BOOL "" FORCE)
set(SDL_CAMERA OFF CACHE BOOL "" FORCE)
set(SDL_SENSOR OFF CACHE BOOL "" FORCE)
set(SDL_DIALOG OFF CACHE BOOL "" FORCE)
set(SDL_GPU OFF CACHE BOOL "" FORCE)
set(SDL_POWER OFF CACHE BOOL "" FORCE)
set(SDL_TRAY OFF CACHE BOOL "" FORCE)

if(EXISTS "${NR2003_SDL3_SUBMODULE_DIR}/CMakeLists.txt")
    message(STATUS "Using SDL3 git submodule: ${NR2003_SDL3_SUBMODULE_DIR}")
    add_subdirectory("${NR2003_SDL3_SUBMODULE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/_deps/sdl3-build" EXCLUDE_FROM_ALL)
else()
    message(STATUS "third_party/SDL submodule not initialized; falling back to FetchContent (${NR2003_SDL3_TAG})")
    include(FetchContent)
    FetchContent_Declare(
        SDL3
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG "${NR2003_SDL3_TAG}"
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(SDL3)
endif()
