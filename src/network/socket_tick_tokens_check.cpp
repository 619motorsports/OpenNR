#include "socket_ticks.h"

#include <cassert>
#include <cstring>

namespace nr2003::network {

void check_socket_port_tokens() {
    SocketObject saved_objects[42];
    std::memcpy(saved_objects, socket_object_storage_00f540c8, sizeof(saved_objects));
    const auto saved_started = network_started_00f542cc;
    const auto saved_ready = port_ready_00f542dc;
    const auto saved_port = port_value_00f542de;
    const std::uint8_t flags[] = {0, 1, 0x80};
    const std::uint16_t ports[] = {0, 1, 0x7FFE, 0xFFFF};
    for (const auto started : flags) {
        for (const auto ready : flags) {
            for (const auto port : ports) {
                network_started_00f542cc = started;
                port_ready_00f542dc = ready;
                port_value_00f542de = port;
                const std::uint32_t effective_port = started != 0 && ready != 0 ? port : 0;
                for (unsigned index = 0; index < 42; ++index) {
                    auto* object = &socket_object_storage_00f540c8[index];
                    assert(socket_object_index_005c6b50(object) == static_cast<int>(index));
                    assert(socket_port_token_005c6b30(object) == effective_port + index + 2);
                    assert(network_started_00f542cc == started && port_ready_00f542dc == ready);
                    assert(port_value_00f542de == port);
                }
            }
        }
    }
    assert(std::memcmp(socket_object_storage_00f540c8, saved_objects, sizeof(saved_objects)) == 0);
    network_started_00f542cc = saved_started;
    port_ready_00f542dc = saved_ready;
    port_value_00f542de = saved_port;
}

}
