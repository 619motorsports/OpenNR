#include "game_server.h"
#include "../network/socket_startup.h"

namespace nr2003::core {

// NR2003.exe 00544DE0 and 00544E20, 58 bytes each.
void __cdecl visit_server_state_contexts_00544de0(ServerContextCallback callback) {
    std::uint8_t* context = nullptr;
    while (network::next_state_context_005c2db0(&context)) callback(context);
}

void __cdecl visit_server_socket_contexts_00544e20(ServerContextCallback callback) {
    std::uint8_t* context = nullptr;
    while (network::next_socket_context_005c2d60(&context)) callback(context);
}

}
