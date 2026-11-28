#include "transport_client.h"
#include "session_socket_release.h"

namespace nr2003::network {
// NR2003.exe 005C34F0..005C3537 dispatches by one captured transport kind.
__declspec(noinline) int __cdecl create_client_transport_005c34f0(SocketObject** output, std::uint8_t* input) {
    switch (*reinterpret_cast<const volatile std::uint32_t*>(input)) {
    case 1: return create_loopback_client_005cef60(output);
    case 2: return create_socket_client_005c4ce0(output, input + 4);
    case 3: return create_serial_client_005ca970(output, input + 4);
    case 4: return create_tapi_client_005c8870(output, input + 4);
    default: return 0;
    }
}
// NR2003.exe 005C3550, 56 bytes. The invalid-kind path does not define EAX.
__declspec(noinline) void __cdecl release_client_transport_005c3550(SocketObject* socket) {
    switch (*reinterpret_cast<const volatile std::uint32_t*>(socket)) {
    case 1: release_loopback_client_005cf110(socket); return;
    case 2: release_socket_client_005c51e0(socket); return;
    case 3: release_serial_client_005ca9f0(socket); return;
    case 4: release_tapi_client_005c88f0(socket); return;
    default: return;
    }
}
// NR2003.exe 005CA9F0 and 005C88F0, complete five-byte tail entries.
__declspec(noinline) void __cdecl release_serial_client_005ca9f0(SocketObject* socket) {
    destroy_serial_socket_005caec0(socket);
}
__declspec(noinline) void __cdecl release_tapi_client_005c88f0(SocketObject* socket) {
    destroy_tapi_connection_005c8ac0(socket);
}
}
