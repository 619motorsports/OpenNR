#include "transport_client.h"
#include "session_socket_release.h"

namespace nr2003::network {
// NR2003.exe 005C34F0, 72 code bytes. Preserve the actual incoming-word tails.
__declspec(naked) int __cdecl create_client_transport_005c34f0(SocketObject**, std::uint8_t*) {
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
        jmp create_tapi_client_005c8870
    memory_transport:
        mov eax, dword ptr [esp + 4]
        push eax
        call create_loopback_client_005cef60
        add esp, 4
        ret
    socket_transport:
        add ecx, 4
        mov dword ptr [esp + 8], ecx
        jmp create_socket_client_005c4ce0
    serial_transport:
        add ecx, 4
        mov dword ptr [esp + 8], ecx
        jmp create_serial_client_005ca970
    invalid_transport:
        xor eax, eax
        ret
    }
}
// NR2003.exe 005C3550, 56 bytes. The invalid-kind path does not define EAX.
__declspec(naked) void __cdecl release_client_transport_005c3550(SocketObject*) {
    __asm {
        mov ecx, dword ptr [esp + 4]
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
        mov dword ptr [esp + 4], ecx
        jmp release_tapi_client_005c88f0
    memory_transport:
        mov dword ptr [esp + 4], ecx
        jmp release_loopback_client_005cf110
    socket_transport:
        mov dword ptr [esp + 4], ecx
        jmp release_socket_client_005c51e0
    serial_transport:
        mov dword ptr [esp + 4], ecx
        jmp release_serial_client_005ca9f0
    invalid_transport:
        ret
    }
}
// NR2003.exe 005CA9F0 and 005C88F0, complete five-byte tail entries.
__declspec(naked) void __cdecl release_serial_client_005ca9f0(SocketObject*) {
    __asm jmp destroy_serial_socket_005caec0
}
__declspec(naked) void __cdecl release_tapi_client_005c88f0(SocketObject*) {
    __asm jmp destroy_tapi_connection_005c8ac0
}
}
