#include "serial_transport.h"
#include "tapi_pool.h"
#include "core/game_server.h"

namespace nr2003::network {
using core::prepare_game_server_channel_005cf120;
// NR2003.exe 005C35A0, 72 bytes. Tail branches modify the actual second incoming word.
__declspec(naked) int __cdecl create_server_transport_005c35a0(SocketObject**, std::uint8_t*) {
    __asm {
        mov ecx, dword ptr [esp + 8]
        mov eax, dword ptr [ecx]
        dec eax
        cmp eax, 3
        ja invalid_transport
        test eax, eax
        jz memory_transport
        cmp eax, 1
        je socket_transport
        cmp eax, 2
        je serial_transport
        add ecx, 4
        mov dword ptr [esp + 8], ecx
        jmp create_tapi_server_005c8900
    memory_transport:
        mov eax, dword ptr [esp + 4]
        push eax
        call prepare_game_server_channel_005cf120
        add esp, 4
        ret
    socket_transport:
        add ecx, 4
        mov dword ptr [esp + 8], ecx
        jmp create_socket_object_005c51f0
    serial_transport:
        add ecx, 4
        mov dword ptr [esp + 8], ecx
        jmp create_serial_server_005caa00
    invalid_transport:
        xor eax, eax
        ret
    }
}
}
