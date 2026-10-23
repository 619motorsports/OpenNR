#include "rts_native_heap_resize.h"

namespace nr::physics {

// RTS 1001673B: 126 bytes. Preserve original public homes and pending call words.
__declspec(naked) RtsTermFunction __cdecl rts_onexit_1001673b(RtsTermFunction) {
    __asm {
        push esi
        call rts_lockexit
        push dword ptr [rts_onexit_begin_1005a390]
        call rts_heap_size_100190d0
        mov edx, dword ptr [rts_onexit_begin_1005a390]
        pop ecx
        mov ecx, dword ptr [rts_onexit_end_1005a38c]
        mov esi, ecx
        sub esi, edx
        add esi, 4h
        cmp eax, esi
        jae branch_67a1
        push edx
        call rts_heap_size_100190d0
        add eax, 10h
        push eax
        push dword ptr [rts_onexit_begin_1005a390]
        call rts_reallocate_10018da1
        add esp, 0ch
        test eax, eax
        jne branch_6784
        xor esi, esi
        jmp branch_67b0
    branch_6784:
        mov ecx, dword ptr [rts_onexit_end_1005a38c]
        sub ecx, dword ptr [rts_onexit_begin_1005a390]
        mov dword ptr [rts_onexit_begin_1005a390], eax
        sar ecx, 2h
        lea ecx, [eax + 4*ecx]
        mov dword ptr [rts_onexit_end_1005a38c], ecx
    branch_67a1:
        mov eax, dword ptr [esp + 8h]
        mov dword ptr [ecx], eax
        add dword ptr [rts_onexit_end_1005a38c], 4h
        mov esi, eax
    branch_67b0:
        call rts_unlockexit
        mov eax, esi
        pop esi
        ret
    }
}

// RTS 100167B9: 18 bytes. Preserve original public homes and pending call words.
__declspec(naked) std::int32_t __cdecl rts_register_exit_100167b9(RtsTermFunction) {
    __asm {
        push dword ptr [esp + 4h]
        call rts_onexit_1001673b
        neg eax
        sbb eax, eax
        pop ecx
        neg eax
        dec eax
        ret
    }
}

}
