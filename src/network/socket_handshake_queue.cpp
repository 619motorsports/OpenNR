#include "socket_handshake.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) int __cdecl queue_socket_handshake_005c7330() {
    __asm {
        mov ecx, dword ptr [network_counter_00f48e98]
        cmp ecx, 0x4
        jge handshake_5c737d
        mov edx, dword ptr [current_socket_index_00f48b94]
        lea eax, [ecx + 4*ecx]
        shl eax, 0x2
        inc ecx
        mov dword ptr [eax + pending_socket_addresses_00f48418], edx
        mov edx, dword ptr [socket_received_address_00f48b80]
        lea eax, [eax + pending_socket_addresses_00f48418 + 0x4]
        mov dword ptr [network_counter_00f48e98], ecx
        mov dword ptr [eax], edx
        mov edx, dword ptr [socket_received_address_00f48b80 + 0x4]
        mov dword ptr [eax + 0x4], edx
        mov edx, dword ptr [socket_received_address_00f48b80 + 0x8]
        mov dword ptr [eax + 0x8], edx
        mov edx, dword ptr [socket_received_address_00f48b80 + 0xC]
        mov dword ptr [eax + 0xc], edx
    handshake_5c737d:
        mov eax, 0x1
        ret
    }
}

}

