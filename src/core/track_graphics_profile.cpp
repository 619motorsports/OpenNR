#include "track_graphics_profile.h"
#include "series_profiles.h"

namespace nr::physics {
using namespace nr2003::core;

// Main 00573AF0. Registration callbacks observe the original caller frame.
__declspec(naked) void __cdecl load_track_graphics_profile_00573af0() {
    __asm {
        push 02h
        push 02h
        push offset track_shadow_description_00c721d8
        push offset track_shadow_key_0074f5cc
        push offset track_shadow_section_0074f5e0
        push 028h
        mov ecx, offset track_shadow_profile_00c71f58
        mov dword ptr [track_shadow_distance_00c71fd8], 041f00000h
        mov dword ptr [track_light_distance_00c71f88], 0447a0000h
        call SeriesProfileValue::initialize_005cfcc6
        mov eax, dword ptr [track_shadow_distance_00c71fd8]
        push 02h
        push 02h
        mov ecx, eax
        push offset track_light_description_00c721d9
        push offset track_light_key_0074f5ec
        mov dword ptr [track_shadow_profile_00c71f58 + 02ah], ecx
        push offset track_light_section_0074f5fc
        push 028h
        mov ecx, offset track_light_profile_00c71f98
        mov dword ptr [track_shadow_profile_00c71f58 + 026h], eax
        mov dword ptr [track_shadow_profile_00c71f58 + 022h], offset track_shadow_distance_00c71fd8
        call SeriesProfileValue::initialize_005cfcc6
        mov edx, dword ptr [track_light_distance_00c71f88]
        push offset track_graphics_filename_0074f608
        mov eax, edx
        push 028h
        mov dword ptr [track_light_profile_00c71f98 + 026h], edx
        mov dword ptr [track_light_profile_00c71f98 + 022h], offset track_light_distance_00c71f88
        mov dword ptr [track_light_profile_00c71f98 + 02ah], eax
        call load_profile_005cfd26
        add esp, 08h
        mov ecx, offset track_shadow_profile_00c71f58
        call SeriesProfileValue::uninitialize_005cfcc0
        mov ecx, offset track_light_profile_00c71f98
        call SeriesProfileValue::uninitialize_005cfcc0
        mov ecx, dword ptr [track_shadow_distance_00c71fd8]
        push ecx
        call set_renderer_shadow_distance_005d5300
        mov edx, dword ptr [track_light_distance_00c71f88]
        push edx
        call set_renderer_light_distance_005d5330
        add esp, 08h
        ret
    }
}
}
