#include "socket_handshake.h"
#include "crc32.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) bool __cdecl poll_socket_handshake_005c6f30() {
    __asm {
        sub esp, 0x310
        push esi
        call socket_list_open_005c6ec0
        test al, al
        je handshake_5c7044
        call interrupt_count_005f7cd0
        cmp dword ptr [last_network_interrupt_00f48b5c], eax
        je handshake_5c7044
        mov eax, dword ptr [current_socket_index_00f48b94]
        mov ecx, dword ptr [socket_count_00f48b58]
        cmp eax, ecx
        jge handshake_5c7030
    handshake_5c6f68:
        mov esi, dword ptr [4*eax + sockets_00f48b60]
        lea eax, [esp + 0x8]
        push eax
        push 0x4004667f
        push esi
        call ioctl_native_socket_006c377c
        cmp eax, -0x1
        je handshake_5c7017
        mov eax, dword ptr [esp + 0x8]
        test eax, eax
        jbe handshake_5c7017
        mov ecx, dword ptr [packet_config_0075316c + 0x4]
        push offset socket_received_address_size_00f48b90
        push offset socket_received_address_00f48b80
        push 0x0
        lea edx, [esp + 0x18]
        push ecx
        push edx
        push esi
        mov dword ptr [socket_received_address_size_00f48b90], 0x10
        call receive_native_datagram_006c37b2
        cmp eax, -0x1
        mov dword ptr [esp + 0x4], eax
        je handshake_5c7017
        lea eax, [esp + 0x4]
        lea ecx, [esp + 0xc]
        push eax
        push ecx
        call accept_packet_crc_005c5a00
        add esp, 0x8
        test al, al
        je handshake_5c6ffd
        mov edx, dword ptr [socket_received_address_size_00f48b90]
        push edx
        push offset socket_received_address_00f48b80
        call socket_address_exists_005c7050
        add esp, 0x8
        test al, al
        jne handshake_5c7017
        mov al, 0x1
        pop esi
        add esp, 0x310
        ret
    handshake_5c6ffd:
        mov al, byte ptr [connection_log_flag_00f45ed9]
        test al, al
        je handshake_5c7017
        push 0x0
        push 0x3fa
        push 0x0
        call report_socket_005c2ff0
        add esp, 0xc
    handshake_5c7017:
        mov eax, dword ptr [current_socket_index_00f48b94]
        mov ecx, dword ptr [socket_count_00f48b58]
        inc eax
        cmp eax, ecx
        mov dword ptr [current_socket_index_00f48b94], eax
        jl handshake_5c6f68
    handshake_5c7030:
        call interrupt_count_005f7cd0
        mov dword ptr [last_network_interrupt_00f48b5c], eax
        mov dword ptr [current_socket_index_00f48b94], 0x0
    handshake_5c7044:
        xor al, al
        pop esi
        add esp, 0x310
        ret
    }
}

}

