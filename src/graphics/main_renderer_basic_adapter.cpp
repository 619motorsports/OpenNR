#include "ogl_basic_adapter.h"
#include "../menus/bff_input.h"

namespace nr2003::menus {
// Main 005D3580..005D359C. Publish the pending argument before clearing its target.
__declspec(naked) std::uint32_t __cdecl create_renderer_basic_adapter_005d3580(void**) {
    __asm {
        mov eax, [esp + 4]
        push eax
        mov dword ptr [eax], 0
        mov ecx, renderer_00f5e874
        mov edx, [ecx]
        call dword ptr [edx + 34h]
        dec eax
        neg eax
        sbb eax, eax
        inc eax
        ret
    }
}
}
