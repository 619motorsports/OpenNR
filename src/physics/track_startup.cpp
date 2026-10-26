#include "track_startup.h"

#include <intrin.h>

// Keep both captures separate from the public argument homes.
#pragma runtime_checks("", off)
#pragma optimize("", off)

namespace nr::physics {
using nr2003::core::set_failed_load_callback_005cff24;

// Main 00573010, 199 bytes. The request is captured after graphics initialization.
std::uint32_t __cdecl start_track_00573010(const char*, const void*) {
    auto* home=reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    const char* const name=reinterpret_cast<const char*>(home[0]);
    if (load_track_paths_0050c8d0(name)==0)return 0;
    initialize_track_materials_00579cd0();
    load_track_graphics_profile_00573af0();
    const void* const request=reinterpret_cast<const void*>(home[1]);
    populate_track_surface_samples_005105c0(request);
    static_cast<const char* volatile&>(track_load_name_00c721d4)=name;
    set_failed_load_callback_005cff24(track_failed_load_00572fd0);
    if (change_track_directory_00572760(name)==0)goto release_paths;
    if (initialize_track_sections_00598820(request)==0)goto release_paths;
    if (initialize_track_environment_00593150()==0)goto release_sections;
    initialize_track_models_00525510();
    initialize_track_objects_00453080();
    if (initialize_track_camera_00567d10()==0)goto release_models;
    if (initialize_track_view_0043e9b0()==0)goto release_camera;
    if (load_track_scene_005730e0(name,request)==0)goto release_view;
    set_failed_load_callback_005cff24(nullptr);
    return 1;

release_view:
    release_track_view_0043e9d0();
release_camera:
    release_track_camera_00567e00();
release_models:
    release_track_models_00525870();
release_sections:
    release_track_sections_00598560(0);
release_paths:
    set_failed_load_callback_005cff24(nullptr);
    release_track_paths_0050d050();
    return 0;
}

}

#pragma optimize("", on)
#pragma runtime_checks("", restore)
