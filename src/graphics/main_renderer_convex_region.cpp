#include "ogl_convex_region.h"
#include "../menus/bff_input.h"

namespace nr2003::menus {
// Main 005D4460..005D4473, actual renderer slot 90h.
__declspec(naked) std::uint32_t __cdecl create_renderer_convex_region_005d4460(void**) {
    __asm {
        mov ecx, dword ptr [renderer_00f5e874]
        mov edx, [esp + 4]
        push edx
        mov eax, [ecx]
        call dword ptr [eax + 90h]
        ret
    }
}
}
