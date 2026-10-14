#include "session_queues.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) std::int32_t __cdecl context_receive_used_005c2ea0(std::uint8_t*) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        add eax, 0x11f9
        mov dword ptr [esp + 0x4], eax
        jmp ring_used_005cfcde
    }
}

__declspec(naked) void __cdecl read_context_received_005c2f70(std::uint8_t*, std::int32_t, void*) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        mov ecx, dword ptr [esp + 0x8]
        mov edx, dword ptr [esp + 0xc]
        add eax, 0x11f9
        push eax
        push ecx
        push edx
        call ring_read_005cff60
        add esp, 0xc
        ret
    }
}

__declspec(naked) void __cdecl context_receive_tail_005c2f90(std::uint8_t*, void**) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        add eax, 0x11f9
        push eax
        call ring_tail_005cff66
        mov ecx, dword ptr [esp + 0xc]
        add esp, 0x4
        mov dword ptr [ecx], eax
        ret
    }
}

__declspec(naked) void __cdecl clear_context_received_005c2fb0(std::uint8_t*) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 0x8]
        push esi
        call context_receive_used_005c2ea0
        add esi, 0x11f9
        push eax
        push esi
        call ring_advance_tail_005cff6c
        add esp, 0xc
        pop esi
        ret
    }
}

}

