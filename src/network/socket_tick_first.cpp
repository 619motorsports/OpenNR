#include "socket_ticks.h"
#include "crc32.h"
#include "core/series_profiles.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

using nr2003::core::format_006c4f81;

__declspec(naked) void __cdecl socket_first_tick_005c60d0(SocketObject*) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        sub esp, 0x24
        push ebp
        mov ebp, dword ptr [eax + 0x8]
        mov al, byte ptr [ebp + 0xf5]
        test al, al
        je tick_5c6174
        mov eax, dword ptr [network_counter_00f48e98]
        push ebx
        xor ebx, ebx
        test eax, eax
        jle tick_5c6169
        push esi
        push edi
        mov esi, offset pending_socket_addresses_00f48418
    tick_5c60fc:
        call socket_port_005c7ff0
        and eax, 0xffff
        lea ecx, [esp + 0x14]
        push eax
        push offset full_reply_format_00753794
        push ecx
        call format_006c4f81
        lea edi, [esp + 0x20]
        or ecx, -0x1
        xor eax, eax
        lea edx, [esp + 0x1c]
        repne scasb
        lea eax, [esp + 0x20]
        push edx
        not ecx
        push eax
        mov dword ptr [esp + 0x24], ecx
        call append_packet_crc_005c5890
        mov edx, dword ptr [esp + 0x24]
        add esp, 0x14
        lea ecx, [esi + 0x4]
        lea eax, [esp + 0x14]
        push 0x10
        push ecx
        mov ecx, dword ptr [esi]
        push 0x0
        push edx
        push eax
        mov edx, dword ptr [4*ecx + sockets_00f48b60]
        push edx
        call send_native_datagram_006c37a0
        mov eax, dword ptr [network_counter_00f48e98]
        inc ebx
        add esi, 0x14
        cmp ebx, eax
        jl tick_5c60fc
        pop edi
        pop esi
    tick_5c6169:
        mov dword ptr [network_counter_00f48e98], 0x0
        pop ebx
    tick_5c6174:
        mov edx, dword ptr [ebp + 0xb4]
        dec edx
        mov dword ptr [ebp + 0xb4], edx
        mov eax, dword ptr [ebp]
        dec eax
        pop ebp
        jne tick_5c6195
        mov eax, dword ptr [esp + 0x28]
        push eax
        call socket_send_phase_005c61a0
        add esp, 0x4
    tick_5c6195:
        add esp, 0x24
        ret
    }
}

}

