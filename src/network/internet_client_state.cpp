#include "internet_client_fields.h"

namespace nr2003::network {
// NR2003.exe 005C7D20, 6 bytes. Only AL is the result.
__declspec(noinline) std::uint8_t __cdecl network_started_005c7d20() {
    return client_field<std::uint8_t>(&network_started_00f542cc, 0);
}
// NR2003.exe 005C51E0, 15 bytes. This client release only clears its active byte.
__declspec(noinline) void __cdecl release_socket_client_005c51e0(SocketObject* object) {
    auto* data = client_field<std::uint8_t*>(object, 8);
    client_field<std::uint8_t>(data, 0xF4) = 0;
}
}
