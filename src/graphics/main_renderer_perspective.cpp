#include "ogl_perspective_view.h"
#include "menus/bff_input.h"
namespace nr2003::menus {
// NR2003.exe 005D4010..005D4023. Preserve the original packet and instruction order.
__declspec(naked) std::uint32_t __cdecl create_renderer_perspective_view_005d4010(void**) {
    __asm {
        mov ecx, dword ptr [renderer_00f5e874]
        mov edx, dword ptr [esp + 04h]
        push edx
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 094h]
        ret 
    }
}
}
