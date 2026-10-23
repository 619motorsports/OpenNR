#include "ogl_texture_dimensions.h"
#include "../menus/bff_input.h"

namespace nr2003::menus {
// Main 005D5160..005D5178. Height is sampled before the receiver and width.
__declspec(naked) std::uint32_t __cdecl set_renderer_texture_dimensions_005d5160(std::uint32_t, std::uint32_t) {
    __asm {
        mov edx, [esp + 8]
        mov ecx, dword ptr [renderer_00f5e874]
        push edx
        mov edx, [esp + 8]
        mov eax, [ecx]
        push edx
        call dword ptr [eax + 1c8h]
        ret
    }
}

// Main 005D5180..005D5193. Keep the complete virtual result in EAX.
__declspec(naked) std::uint32_t __cdecl set_renderer_texture_quantum_005d5180(std::uint32_t) {
    __asm {
        mov ecx, dword ptr [renderer_00f5e874]
        mov edx, [esp + 4]
        push edx
        mov eax, [ecx]
        call dword ptr [eax + 1cch]
        ret
    }
}
}
