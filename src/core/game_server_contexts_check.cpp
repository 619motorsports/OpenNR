#include "game_server.h"
#include "../network/socket_startup.h"
#include <cstdio>
#include <cstring>

namespace nr2003::core {

bool check_game_server_empty_contexts() {
    std::uint8_t saved[43][5];
    for (std::uint32_t i = 0; i != 43; ++i) {
        std::memcpy(saved[i], network::socket_contexts_00f0e925[i], 5);
        std::memset(network::socket_contexts_00f0e925[i], 0, 5);
    }
    // Empty native iterators do not call the null callback.
    visit_server_state_contexts_00544de0(nullptr);
    visit_server_socket_contexts_00544e20(nullptr);
    bool good = true;
    for (std::uint32_t i = 0; i != 43; ++i) {
        for (std::uint32_t j = 0; j != 5; ++j) good &= network::socket_contexts_00f0e925[i][j] == 0;
        std::memcpy(network::socket_contexts_00f0e925[i], saved[i], 5);
    }
    if (!good) std::fputs("Empty server context iteration changed a context\n", stderr);
    return good;
}

}
