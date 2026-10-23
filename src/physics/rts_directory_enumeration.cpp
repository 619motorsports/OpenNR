#include "rts_directory_enumeration.h"
#include "rts_directory_find.h"

#pragma runtime_checks("", off)
namespace nr::physics {

// rts.dll 10005F70, 105 code bytes. Retain the public words and native dispatch packet.
__declspec(naked) std::uint32_t __cdecl rts_directory_first_10005f70(char*, const char*) {
    __asm {
        call dword ptr [rts_memory_direct_enabled_1002bb9c]
        cmp al, 01h
        jne L_10005f7f
        jmp rts_directory_raw_10005800
    L_10005f7f:
        call dword ptr [rts_memory_dispatch_enabled_1002bb98]
        cmp al, 01h
        jne L_10005f8e
        jmp L_10005fa0
    L_10005f8e:
        call dword ptr [rts_memory_unavailable_1002bb94]
        xor eax, eax
        ret
    L_10005fa0:
        sub esp, 018h
        lea eax, [esp + 01ch]
        lea edx, [esp + 04h]
        mov dword ptr [esp + 04h], eax
        xor eax, eax
        mov dword ptr [esp + 0ch], eax
        mov dword ptr [esp + 010h], eax
        lea eax, [esp]
        push edx
        lea ecx, [esp + 024h]
        push eax
        push offset rts_directory_operation_10005290
        mov dword ptr [esp + 020h], 0bh
        mov dword ptr [esp + 014h], ecx
        call dword ptr [rts_memory_dispatch_1002bba0]
        mov eax, dword ptr [esp + 0ch]
        add esp, 024h
        ret
    }
}

// rts.dll 10006060, 101 code bytes. Retain the public words and native dispatch packet.
__declspec(naked) std::uint32_t __cdecl rts_directory_next_10006060(char*) {
    __asm {
        call dword ptr [rts_memory_direct_enabled_1002bb9c]
        cmp al, 01h
        jne L_1000606f
        jmp rts_directory_raw_10005850
    L_1000606f:
        call dword ptr [rts_memory_dispatch_enabled_1002bb98]
        cmp al, 01h
        jne L_1000607e
        jmp L_10006090
    L_1000607e:
        call dword ptr [rts_memory_unavailable_1002bb94]
        xor eax, eax
        ret
    L_10006090:
        sub esp, 018h
        lea eax, [esp + 01ch]
        lea ecx, [esp + 04h]
        lea edx, [esp]
        mov dword ptr [esp + 04h], eax
        push ecx
        xor eax, eax
        push edx
        push offset rts_directory_operation_10005290
        mov dword ptr [esp + 020h], 0dh
        mov dword ptr [esp + 014h], eax
        mov dword ptr [esp + 018h], eax
        mov dword ptr [esp + 01ch], eax
        call dword ptr [rts_memory_dispatch_1002bba0]
        mov eax, dword ptr [esp + 0ch]
        add esp, 024h
        ret
    }
}

}
#pragma runtime_checks("", restore)
