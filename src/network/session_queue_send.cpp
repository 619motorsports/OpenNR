#include "session_queues.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) std::int32_t __cdecl context_send_available_005c2e40(std::uint8_t*) {
    __asm {
        push ebx
        push esi
        push edi
        mov edi, dword ptr [esp + 0x10]
        push edi
        call context_state_005c2d40
        add esp, 0x4
        cmp eax, 0x2
        jne session_5c2e8f
        mov eax, dword ptr [edi + 0x2e]
        test eax, eax
        jg session_5c2e8f
        push edi
        call context_send_capacity_005c31a0
        push eax
        call packet_slots_005c34b0
        mov ebx, eax
        lea eax, [edi + 0xa2]
        push eax
        call ring_used_005cfcde
        push edi
        mov esi, eax
        call reserve_context_slots_005c3ec0
        add esi, eax
        add esp, 0x10
        cmp ebx, esi
        jle session_5c2e8f
        mov eax, ebx
        pop edi
        sub eax, esi
        pop esi
        pop ebx
        ret
    session_5c2e8f:
        pop edi
        pop esi
        xor eax, eax
        pop ebx
        ret
    }
}

__declspec(naked) void __cdecl enqueue_context_packets_005c2ec0(std::uint8_t*, std::int32_t, const std::uint8_t*) {
    __asm {
        mov eax, dword ptr [esp + 0x8]
        push ebx
        xor ebx, ebx
        test eax, eax
        jle session_5c2f63
        push ebp
        mov ebp, dword ptr [esp + 0xc]
        push esi
        push edi
    session_5c2ed6:
        mov ecx, dword ptr [esp + 0x1c]
        mov eax, ebx
        shl eax, 0x4
        lea edi, [eax + ecx]
        push edi
        call packet_type_005c3650
        add esp, 0x4
        cmp eax, 0x20
        jne session_5c2f27
        mov si, word ptr [edi]
        push ebp
        shr esi, 0x6
        and esi, 0xf
        call context_send_available_005c2e40
        add esp, 0x4
        cmp eax, esi
        jle session_5c2f18
        inc esi
        push edi
        lea edx, [ebp + 0xa2]
        push esi
        push edx
        call ring_write_005cff2a
        add esp, 0xc
    session_5c2f18:
        mov ax, word ptr [edi]
        shr eax, 0x6
        and eax, 0xf
        lea ebx, [ebx + eax + 0x1]
        jmp session_5c2f56
    session_5c2f27:
        push edi
        call packet_type_005c3650
        add esp, 0x4
        cmp eax, 0x1
        je session_5c2f55
        push ebp
        call context_send_available_005c2e40
        add esp, 0x4
        cmp eax, 0x1
        jl session_5c2f55
        push edi
        lea ecx, [ebp + 0xa2]
        push 0x1
        push ecx
        call ring_write_005cff2a
        add esp, 0xc
    session_5c2f55:
        inc ebx
    session_5c2f56:
        cmp ebx, dword ptr [esp + 0x18]
        jl session_5c2ed6
        pop edi
        pop esi
        pop ebp
    session_5c2f63:
        pop ebx
        ret
    }
}

}

