#include "main_renderer.h"
#include "menus/bff_input.h"
namespace nr2003::menus {
// NR2003.exe 005D4510..005D4522. Preserve the actual no-argument virtual tail call.
__declspec(naked) void __cdecl warm_renderer_textures_005d4510() {
    __asm {
        mov ecx, renderer_00f5e874
        test ecx, ecx
        jz finished
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax+108h]
    finished:
        ret
    }
}
}
