#include "game_background.h"

namespace nr2003::core {

// NR2003.exe 005676F0, twenty bytes. FSTCW retains the native waiting instruction.
__declspec(naked) std::uint32_t __cdecl game_control_word_005676f0() {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 4
        xor eax, eax
        fstcw word ptr [ebp-4]
        mov ax, word ptr [ebp-4]
        mov esp, ebp
        pop ebp
        ret
    }
}

// NR2003.exe 00567704, forty-two bytes. FNINIT resets the complete native x87 state.
__declspec(naked) void __cdecl reset_game_control_word_00567704(std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 4
        mov eax, dword ptr [ebp+8]
        mov edx, dword ptr [ebp+12]
        fninit
        and eax, 3
        shl eax, 0Ah
        and edx, 3
        shl edx, 8
        or eax, edx
        or eax, 3Fh
        mov word ptr [ebp-4], ax
        fldcw word ptr [ebp-4]
        mov esp, ebp
        pop ebp
        ret
    }
}

}
