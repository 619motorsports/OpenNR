#include "game_server.h"
#include "../network/session_queues.h"
#include "../network/session_socket_release.h"

namespace nr2003::core {

// NR2003.exe 00547250, 22 bytes. The final jump enters the separate socket dispatcher.
void __cdecl close_game_server_socket_00547250(std::uint8_t* context) {
    network::release_session_socket_005c3600(network::context_socket_005c2e30(context));
}

}
