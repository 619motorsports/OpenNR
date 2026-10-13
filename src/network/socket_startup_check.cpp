#include "socket_startup.h"

#include <array>
#include <cassert>
#include <cstring>

namespace nr2003::network {

void check_network_startup_primitives() {
    NetworkPacketConfig previous_config[4];
    std::memcpy(previous_config, packet_config_0075316c, sizeof(previous_config));
    const auto previous_override = port_override_00f542e8;
    const auto previous_port = port_value_00f542de;
    const auto previous_ready = port_ready_00f542dc;
    const auto previous_ipv4 = ipv4_ready_00f542cd;
    const auto previous_ipx = ipx_ready_00f542d4;
    packet_config_0075316c[0] = {INT32_MIN, 0};
    packet_config_0075316c[1] = {0, UINT32_MAX};
    packet_config_0075316c[2] = {2, 0x14};
    packet_config_0075316c[3] = {INT32_MAX, 0x304};
    port_override_00f542e8 = 0x1FFFF;
    ipv4_ready_00f542cd = ipx_ready_00f542d4 = 1;
    normalize_network_config_005c4b40();
    assert(packet_config_0075316c[0].count == 1 && packet_config_0075316c[0].bytes == 0x14);
    assert(packet_config_0075316c[1].count == 1 && packet_config_0075316c[1].bytes == 0x304);
    assert(packet_config_0075316c[2].count == 2 && packet_config_0075316c[2].bytes == 0x14);
    assert(packet_config_0075316c[3].count == INT32_MAX && packet_config_0075316c[3].bytes == 0x304);
    assert(ipv4_ready_00f542cd == 0 && ipx_ready_00f542d4 == 0);
    assert(port_ready_00f542dc == 1 && port_value_00f542de == 0xFFFF);
    port_override_00f542e8 = 0;
    normalize_network_config_005c4b40();
    assert(port_ready_00f542dc == 0 && port_value_00f542de == 0xFFFF);
    std::memcpy(packet_config_0075316c, previous_config, sizeof(previous_config));
    port_override_00f542e8 = previous_override;
    port_value_00f542de = previous_port;
    port_ready_00f542dc = previous_ready;
    ipv4_ready_00f542cd = previous_ipv4;
    ipx_ready_00f542d4 = previous_ipx;

    std::array<std::uint8_t, 0x128D> context;
    context.fill(0x5A);
    set_context_state_005c3480(context.data(), -1);
    std::int32_t state;
    std::int32_t counter;
    std::memcpy(&state, context.data() + 1, 4);
    std::memcpy(&counter, context.data() + 5, 4);
    assert(state == -1 && counter == 0 && context[0] == 0x5A && context[9] == 0x5A);
    assert(primary_socket_context_00f0d698 + 0x128D == socket_contexts_00f0e925[0]);
    assert(context_index_005c2e10(primary_socket_context_00f0d698) == 0);
    assert(context_index_005c2e10(socket_contexts_00f0e925[0]) == 1);
    assert(context_index_005c2e10(socket_contexts_00f0e925[42]) == 43);
    assert(!alternative_context_005c2e00(primary_socket_context_00f0d698));
    assert(alternative_context_005c2e00(socket_contexts_00f0e925[42]));
    std::array<std::uint8_t, sizeof(socket_contexts_00f0e925)> previous_contexts;
    std::memcpy(previous_contexts.data(), socket_contexts_00f0e925, previous_contexts.size());
    std::memset(socket_contexts_00f0e925, 0, previous_contexts.size());
    socket_contexts_00f0e925[0][0] = 1;
    set_context_state_005c3480(socket_contexts_00f0e925[42], -1);
    std::uint8_t* current = nullptr;
    assert(next_state_context_005c2db0(&current) && current == socket_contexts_00f0e925[42]);
    assert(!next_state_context_005c2db0(&current) && current == nullptr);
    std::memcpy(socket_contexts_00f0e925, previous_contexts.data(), previous_contexts.size());
}

}
