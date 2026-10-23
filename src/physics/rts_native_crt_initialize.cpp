#include "rts_native_crt_startup.h"

namespace nr::physics {

// RTS 10017C2F: 217 bytes. Retain CRT caller words and RET12.
__declspec(naked) std::int32_t __stdcall rts_CRT_INIT(HINSTANCE, std::uint32_t, void*) {
    __asm {
        mov eax, dword ptr [esp + 8h]
        cmp eax, 1h
        jne branch_7cc4
        call dword ptr [GetVersion]
        push 1h
        mov dword ptr [rts_osver], eax
        call rts_profile_initialize_heap_1001c732
        test eax, eax
        pop ecx
        je branch_7c8f
        mov eax, dword ptr [rts_osver]
        xor ecx, ecx
        mov cl, byte ptr [rts_osver + 1h]
        and eax, 0ffh
        shr dword ptr [rts_osver], 10h
        mov dword ptr [rts_winmajor], eax
        mov dword ptr [rts_winminor], ecx
        shl eax, 8h
        add eax, ecx
        mov dword ptr [rts_winver], eax
        call rts_mtinit
        test eax, eax
        jne branch_7c93
        call rts_profile_destroy_heap_1001c78f
    branch_7c8f:
        xor eax, eax
        jmp branch_7d05
    branch_7c93:
        call dword ptr [GetCommandLineA]
        mov dword ptr [rts_acmdln], eax
        call rts_crtGetEnvironmentStringsA
        mov dword ptr [rts_environment_block], eax
        call rts_ioinit
        call rts_setargv
        call rts_setenvp
        call rts_cinit
        inc dword ptr [rts_dll_process_attach_count]
        jmp branch_7d02
    branch_7cc4:
        xor ecx, ecx
        cmp eax, ecx
        jne branch_7cf6
        cmp dword ptr [rts_dll_process_attach_count], ecx
        jle branch_7c8f
        dec dword ptr [rts_dll_process_attach_count]
        cmp dword ptr [rts_exit_in_progress_10058b98], ecx
        jne branch_7ce5
        call rts_cexit
    branch_7ce5:
        call rts_ioterm
        call rts_mtterm
        call rts_profile_destroy_heap_1001c78f
        jmp branch_7d02
    branch_7cf6:
        cmp eax, 3h
        jne branch_7d02
        push ecx
        call rts_freeptd
        pop ecx
    branch_7d02:
        push 1h
        pop eax
    branch_7d05:
        ret 0ch
    }
}

// RTS 10018C63: 45 bytes. Retain all four pending initializer words.
__declspec(naked) void __cdecl rts_cinit() {
    __asm {
        mov eax, dword ptr [rts_fp_initialization]
        test eax, eax
        je branch_8c6e
        call eax
    branch_8c6e:
        push offset rts_crt_initializers + 10h
        push offset rts_crt_initializers
        call rts_initterm
        push offset rts_cpp_initializers + 0dch
        push offset rts_cpp_initializers
        call rts_initterm
        add esp, 10h
        ret
    }
}

// RTS 10018CB2: 15 bytes. Retain the three pending exit words.
__declspec(naked) void __cdecl rts_cexit() {
    __asm {
        push 1h
        push 0h
        push 0h
        call rts_doexit
        add esp, 0ch
        ret
    }
}

// rts.dll 0x10021a15, 28 bytes (__initmbctable). The original ignores the real backend result.
void __cdecl rts_initmbctable() {
    if (rts_mbctable_initialized == 0) {
        rts_setmbcp_1002162d(-3);
        rts_mbctable_initialized = 1;
    }
}

}
