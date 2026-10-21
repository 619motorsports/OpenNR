#include "window_dialog_events.h"

namespace nr2003::menus {

// Main 0060B1D0..0060B1F2 must retain the caller's argument word and tail transfer.
__declspec(naked) void __fastcall set_layout_child_state_0060b1d0(void*, void*, std::uint32_t) {
    __asm {
        mov eax, [esp + 4]
        mov edx, [ecx + 1AEh]
        cmp edx, eax
        je unchanged
        mov edx, [ecx]
        mov [ecx + 1AEh], eax
        mov [esp + 4], eax
        jmp dword ptr [edx + 80h]
    unchanged:
        ret 4
    }
}
}
