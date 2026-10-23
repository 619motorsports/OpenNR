#include "ogl_configuration_filter.h"
#include "menus/bff_input.h"

namespace nr2003::menus {
// NR2003.exe 005D44A0..005D44B3. The renderer is captured before its argument word.
__declspec(naked) std::uint32_t __cdecl apply_renderer_draw_settings_005d44a0(const void*) {
    __asm {
        mov ecx, renderer_00f5e874
        mov edx, [esp + 4]
        push edx
        mov eax, [ecx]
        call dword ptr [eax + 0xa8]
        ret
    }
}

// NR2003.exe 005D44C0..005D44CD. Preserve the complete pointer result and tail packet.
__declspec(naked) const std::uint32_t* __cdecl get_renderer_draw_settings_005d44c0() {
    __asm {
        mov ecx, renderer_00f5e874
        mov eax, [ecx]
        jmp dword ptr [eax + 0xac]
    }
}
}
