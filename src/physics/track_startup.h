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

// Genuine original dependencies. No replacement scene or allocator implements them.
std::uint32_t __cdecl load_track_paths_0050c8d0(const char*);
void __cdecl initialize_track_materials_00579cd0();
void __cdecl load_track_graphics_profile_00573af0();
eFailedLoadReturnFlags __cdecl track_failed_load_00572fd0(int);
std::uint32_t __cdecl change_track_directory_00572760(const char*);
std::uint32_t __cdecl initialize_track_sections_00598820(const void*);
std::uint32_t __cdecl initialize_track_environment_00593150();
std::uint32_t __cdecl initialize_track_models_00525510();
void __cdecl initialize_track_objects_00453080();
std::uint32_t __cdecl initialize_track_camera_00567d10();
std::uint32_t __cdecl initialize_track_view_0043e9b0();
std::uint32_t __cdecl load_track_scene_005730e0(const char*, const void*);
void __cdecl release_track_view_0043e9d0();
void __cdecl release_track_camera_00567e00();
void __cdecl release_track_models_00525870();
void __cdecl release_track_sections_00598560(std::int32_t);
void __cdecl release_track_paths_0050d050();

}
