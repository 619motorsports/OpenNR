#pragma once

#include "track_surface_population.h"
#include "runtime/rts.h"

namespace nr2003::core {
std::int32_t __cdecl set_failed_load_callback_005cff24(eFailedLoadReturnFlags (__cdecl*)(int));
}

namespace nr::physics {

extern const char* track_load_name_00c721d4;

std::uint32_t __cdecl allocate_track_0050f780(const void*);
void __cdecl release_track_0050f7c0();
std::uint32_t __cdecl start_track_00573010(const char*, const void*);
std::uint32_t __cdecl load_session_track_0055a7b0(const std::uint8_t*);

struct ForegroundTrackBackground {
    void __thiscall publish_track_0053faa0(void*);
};

// Genuine original dependencies. No replacement scene or allocator implements them.
std::uint32_t __cdecl load_track_paths_0050c8d0(const char*);
void __cdecl initialize_track_materials_00579cd0();
void __cdecl load_track_graphics_profile_00573af0();
std::uint32_t __cdecl track_scene_is_night_00573d20();
eFailedLoadReturnFlags __cdecl track_failed_load_00572fd0(int);
std::uint32_t __cdecl change_track_directory_00572760(const char*);
std::uint32_t __cdecl initialize_track_sections_00598820(const void*);
std::uint32_t __cdecl initialize_track_environment_00593150();
std::uint32_t __cdecl initialize_track_models_00525510();
inline void __cdecl initialize_track_objects_00453080() {} // RET in both images.
std::uint32_t __cdecl initialize_track_camera_00567d10();
std::uint32_t __cdecl initialize_track_view_0043e9b0();
std::uint32_t __cdecl load_track_scene_005730e0(const char*, const void*);
inline void __cdecl release_track_view_0043e9d0() {} // Jumps to RET at 004531C0.
void __cdecl release_track_camera_00567e00();
void __cdecl release_track_models_00525870();
void __cdecl release_track_sections_00598560(std::int32_t);
void __cdecl release_track_paths_0050d050();

}

namespace nr::physics::detail {
void apply_track_weather(float (&)[7], const char (*)[64], const std::uint8_t*,
                         int (__cdecl*)(const char*, float&));
bool starting_grid_x_valid(const volatile float&);
void set_default_grid_x(float&, const volatile float&, std::int32_t pair);
void set_default_pit_x(float&, const volatile float&, std::int32_t stall);
void set_pit_board_bounds(float*, const volatile float&);
}

namespace nr2003::server {

const char* volatile& track_load_name_00c71244();
std::uint32_t __cdecl start_track_00572b20(const char*, const void*);
void __cdecl load_track_foreground_005727c0(void*, void*);
std::uint32_t __cdecl load_session_track_0055a2c0(const std::uint8_t*);
std::uint32_t __cdecl track_scene_is_night_00573830();
std::uint32_t __cdecl load_track_paths_0050c3e0(const char*);
eFailedLoadReturnFlags __cdecl track_failed_load_00572ae0(int);

}
