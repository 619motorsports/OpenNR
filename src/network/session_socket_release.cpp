#include "session_socket_release.h"
#include "socket_pool.h"
#include "tapi_pool.h"

namespace nr2003::network {

// NR2003.exe 005C3600, 56 bytes. The four original cases tail-dispatch by the first DWORD.
void __cdecl release_session_socket_005c3600(SocketObject* socket) {
    switch (*reinterpret_cast<volatile std::uint32_t*>(socket)) {
    case 1: release_local_socket_005cf2c0(socket); return;
    case 2: release_socket_object_005c53b0(socket); return;
    case 3: release_serial_socket_005caa80(socket); return;
    case 4: release_tapi_socket_005c8980(socket); return;
    default: return;
    }
}

// NR2003.exe 005CF2C0, 15 bytes. This byte store does not establish the complete record extent.
void __cdecl release_local_socket_005cf2c0(SocketObject* socket) {
    auto* data = reinterpret_cast<std::uint8_t*>(static_cast<SocketData* volatile&>(socket->data));
    *reinterpret_cast<volatile std::uint8_t*>(data + 0x631) = 0;
}

// NR2003.exe 005CAA80 is a five-byte jump to 005CAEC0.
// NR2003.exe 005C8980 is a separate five-byte tail entry.
__declspec(noinline) void __cdecl release_serial_socket_005caa80(SocketObject* socket) {
    destroy_serial_socket_005caec0(socket);
}

__declspec(noinline) void __cdecl release_tapi_socket_005c8980(SocketObject* socket) {
    destroy_tapi_connection_005c8ac0(socket);
}

}
