#include "ogl_texture_budget.h"
#include "../menus/bff_input.h"

namespace nr2003::menus {
// Main 005D34D0..005D34E8. Copy both original double words in native order.
__declspec(naked) void __cdecl set_renderer_texture_budget_005d34d0(double) {
    __asm {
        mov edx, [esp + 8]
        mov ecx, renderer_00f5e874
        push edx
        mov edx, [esp + 8]
        mov eax, [ecx]
        push edx
        call dword ptr [eax + 0b0h]
        ret
    }
}
// Main 005D34F0..005D34FD. Preserve the raw ST0 tail result.
__declspec(naked) double __cdecl get_renderer_texture_budget_005d34f0() {
    __asm {
        mov ecx, renderer_00f5e874
        mov eax, [ecx]
        jmp dword ptr [eax + 0b4h]
    }
}
// Main 005D3500..005D350D.
__declspec(naked) double __cdecl query_renderer_texture_budget_005d3500() {
    __asm {
        mov ecx, renderer_00f5e874
        mov eax, [ecx]
        jmp dword ptr [eax + 0b8h]
    }
}
}
