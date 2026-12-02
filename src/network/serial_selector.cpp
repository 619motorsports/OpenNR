#include "serial_transport.h"
#include "tapi_pool.h"
#include "core/game_server.h"

namespace nr2003::network {
using core::prepare_game_server_channel_005cf120;
// NR2003.exe 005C35A0, 72 bytes.
int __cdecl create_server_transport_005c35a0(SocketObject** output, std::uint8_t* configuration) {
    const auto kind = *reinterpret_cast<const std::uint32_t*>(configuration);
    switch (kind) {
    case 1: return prepare_game_server_channel_005cf120(output);
    case 2: return create_socket_object_005c51f0(output, reinterpret_cast<const SocketAddressList*>(configuration + 4));
    case 3: return create_serial_server_005caa00(output, configuration + 4);
    case 4: return create_tapi_server_005c8900(output, configuration + 4);
    default: return 0;
    }
}
}
