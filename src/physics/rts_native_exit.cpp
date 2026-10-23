#include "rts_profile_native_error.h"

namespace nr::physics {

// RTS 10018D75: 9 bytes. Preserve original public homes and pending call words.
__declspec(naked) void __cdecl rts_lockexit() {
    __asm {
        push 0dh
        call rts_profile_lock_1001a7ec
        pop ecx
        ret
    }
}
// RTS 10018D7E: 9 bytes. Preserve original public homes and pending call words.
__declspec(naked) void __cdecl rts_unlockexit() {
    __asm {
        push 0dh
        call rts_profile_unlock_1001a84d
        pop ecx
        ret
    }
}

// RTS 10018D87: 26 bytes. Preserve original public homes and pending call words.
__declspec(naked) void __cdecl rts_initterm(RtsTermFunction*, RtsTermFunction*) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 8h]
    branch_8d8c:
        cmp esi, dword ptr [esp + 0ch]
        jae branch_8d9f
        mov eax, dword ptr [esi]
        test eax, eax
        je branch_8d9a
        call eax
    branch_8d9a:
        add esi, 4h
        jmp branch_8d8c
    branch_8d9f:
        pop esi
        ret
    }
}

// RTS 10018CD0: 165 bytes. Retain exit arguments and callback frames.
__declspec(naked) void __cdecl rts_doexit(std::int32_t, std::int32_t, std::int32_t) {
    __asm {
        push edi
        call rts_lockexit
        push 1h
        pop edi
        cmp dword ptr [rts_process_exit_10058b9c], edi
        jne branch_8cf2
        push dword ptr [esp + 8h]
        call dword ptr [GetCurrentProcess]
        push eax
        call dword ptr [TerminateProcess]
    branch_8cf2:
        cmp dword ptr [esp + 0ch], 0h
        push ebx
        mov ebx, dword ptr [esp + 14h]
        mov dword ptr [rts_exit_in_progress_10058b98], edi
        mov byte ptr [rts_callable_exit_10058b94], bl
        jne branch_8d46
        mov eax, dword ptr [rts_onexit_begin_1005a390]
        test eax, eax
        je branch_8d35
        mov ecx, dword ptr [rts_onexit_end_1005a38c]
        push esi
        lea esi, [ecx - 4h]
        cmp esi, eax
        jb branch_8d34
    branch_8d21:
        mov eax, dword ptr [esi]
        test eax, eax
        je branch_8d29
        call eax
    branch_8d29:
        sub esi, 4h
        cmp esi, dword ptr [rts_onexit_begin_1005a390]
        jae branch_8d21
    branch_8d34:
        pop esi
    branch_8d35:
        push offset rts_preterm_1002b0f4 + 8h
        push offset rts_preterm_1002b0f4
        call rts_initterm
        pop ecx
        pop ecx
    branch_8d46:
        push offset rts_term_1002b100 + 4h
        push offset rts_term_1002b100
        call rts_initterm
        pop ecx
        pop ecx
        test ebx, ebx
        pop ebx
        je branch_8d63
        call rts_unlockexit
        pop edi
        ret
    branch_8d63:
        push dword ptr [esp + 8h]
        mov dword ptr [rts_process_exit_10058b9c], edi
        call dword ptr [ExitProcess]
        pop edi
        ret
    }
}

// RTS 10018CA1: 17 bytes. Preserve original public homes and pending call words.
__declspec(naked) void __cdecl rts_exit(std::int32_t) {
    __asm {
        push 0h
        push 1h
        push dword ptr [esp + 0ch]
        call rts_doexit
        add esp, 0ch
        ret
    }
}

}
