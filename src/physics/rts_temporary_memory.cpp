#include "rts_temporary_memory.h"
#include "rts_custom_memory.h"

#pragma runtime_checks("", off)
namespace nr::physics {
// RTS 1000C640, 97 bytes in two ranges. Keep the original result word.
__declspec(naked) void __cdecl rts_memory_free_temp_1000c640(void*) {
    __asm {
        call dword ptr [rts_memory_direct_enabled_1002bb9c]
        test al, al
        je check_dispatch_free
        jmp rts_memory_query_direct_1000c270
    check_dispatch_free:
        call dword ptr [rts_memory_dispatch_enabled_1002bb98]
        test al, al
        je unavailable_free
        _emit 0e9h
        _emit 002h
        _emit 000h
        _emit 000h
        _emit 000h
    unavailable_free:
        ret
        nop
    dispatch_free:
        sub esp, 01ch
        mov eax, dword ptr [esp + 020h]
        // Native LEA ECX,[ESP+0] retains its explicit zero displacement.
        _emit 08dh
        _emit 04ch
        _emit 024h
        _emit 000h
        lea edx, [esp + 020h]
        mov dword ptr [esp + 04h], eax
        push ecx
        xor eax, eax
        push edx
        push offset rts_memory_operation_1000c110
        mov dword ptr [esp + 0ch], 07h
        mov dword ptr [esp + 014h], eax
        mov dword ptr [esp + 018h], eax
        mov dword ptr [esp + 01ch], eax
        mov dword ptr [esp + 020h], eax
        mov dword ptr [esp + 024h], eax
        call dword ptr [rts_memory_dispatch_1002bba0]
        add esp, 028h
        ret
    }
}

// RTS 1000C6B0, 107 bytes in two ranges. Reload the published result.
__declspec(naked) std::int32_t __cdecl rts_memory_allocate_temp_1000c6b0(void**, std::uint32_t) {
    __asm {
        call dword ptr [rts_memory_direct_enabled_1002bb9c]
        test al, al
        je check_dispatch_allocate
        jmp rts_memory_resize_direct_1000c290
    check_dispatch_allocate:
        call dword ptr [rts_memory_dispatch_enabled_1002bb98]
        test al, al
        je unavailable_allocate
        _emit 0e9h
        _emit 012h
        _emit 000h
        _emit 000h
        _emit 000h
    unavailable_allocate:
        xor eax, eax
        ret
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
    dispatch_allocate:
        sub esp, 01ch
        mov eax, dword ptr [esp + 020h]
        mov ecx, dword ptr [esp + 024h]
        mov dword ptr [esp + 04h], eax
        xor eax, eax
        mov dword ptr [esp + 0ch], eax
        mov dword ptr [esp + 010h], eax
        mov dword ptr [esp + 014h], eax
        mov dword ptr [esp + 018h], eax
        // Native LEA EDX,[ESP+0] retains its explicit zero displacement.
        _emit 08dh
        _emit 054h
        _emit 024h
        _emit 000h
        lea eax, [esp + 020h]
        push edx
        push eax
        push offset rts_memory_operation_1000c110
        mov dword ptr [esp + 0ch], 06h
        mov dword ptr [esp + 014h], ecx
        call dword ptr [rts_memory_dispatch_1002bba0]
        mov eax, dword ptr [esp + 02ch]
        add esp, 028h
        ret
    }
}
}

#pragma runtime_checks("", restore)
