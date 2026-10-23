#include "ogl_gamma_control.h"
#include "../menus/bff_input.h"

namespace nr2003::menus {
// NR2003.exe 005D4F10, 20 bytes.
__declspec(naked) std::uint32_t __cdecl set_renderer_gamma_005d4f10(std::uint32_t) {
    __asm {
        mov ecx, dword ptr [renderer_00f5e874]
        mov edx, dword ptr [esp + 4]
        push edx
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 0x168]
        ret
    }
}
// NR2003.exe 005D4F30, 14 bytes.
__declspec(naked) double __cdecl get_renderer_gamma_005d4f30() {
    __asm {
        mov ecx, dword ptr [renderer_00f5e874]
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax + 0x164]
    }
}
// NR2003.exe 005D4F40, 20 bytes.
__declspec(naked) std::uint32_t __cdecl set_renderer_brightness_005d4f40(std::uint32_t) {
    __asm {
        mov ecx, dword ptr [renderer_00f5e874]
        mov edx, dword ptr [esp + 4]
        push edx
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 0x170]
        ret
    }
}
// NR2003.exe 005D4F60, 14 bytes.
__declspec(naked) double __cdecl get_renderer_brightness_005d4f60() {
    __asm {
        mov ecx, dword ptr [renderer_00f5e874]
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax + 0x16c]
    }
}
}
