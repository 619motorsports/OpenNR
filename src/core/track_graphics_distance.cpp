#include "track_graphics_profile.h"
#include "menus/bff_input.h"

namespace nr2003::core {
using nr2003::menus::renderer_00f5e874;

// Main 005D5300 and 005D5330, 20 bytes each. Keep both public argument copies.
__declspec(naked) std::uint32_t __cdecl set_renderer_shadow_distance_005d5300(std::uint32_t) {
    __asm {
        mov ecx, dword ptr [renderer_00f5e874]
        mov edx, dword ptr [esp + 4]
        push edx
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 0200h]
        ret
    }
}

__declspec(naked) std::uint32_t __cdecl set_renderer_light_distance_005d5330(std::uint32_t) {
    __asm {
        mov ecx, dword ptr [renderer_00f5e874]
        mov edx, dword ptr [esp + 4]
        push edx
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 0208h]
        ret
    }
}
}
