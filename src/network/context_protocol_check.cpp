#include "context_protocol_internal.h"

#include <array>
#include <cassert>

namespace nr2003::network {

void check_context_protocol_primitives() {
    std::array<std::uint8_t, 0x128D> context{};
    assert(context_mode_005c2d20(context.data()) == 0);
    SocketObject socket{};
    const auto mode = std::int32_t{-7};
    std::memcpy(&socket, &mode, 4);
    context_store(context.data(), 9, &socket);
    assert(context_mode_005c2d20(context.data()) == mode);
    context[4] = 0xAA;
    context[9] = 0xBB;
    set_context_phase_005c34a0(context.data(), -1);
    assert(context_load<std::int32_t>(context.data(), 5) == -1);
    assert(context[4] == 0xAA && context[9] == 0xBB);
    context[0x1288] = 0xCC;
    set_context_error_005c3160(context.data(), 0x3F6);
    assert(context_load<std::int32_t>(context.data(), 0x1289) == 0x3F6);
    assert(context[0x1288] == 0xCC);
    context_store(context.data(), 0x42, 0u);
    assert(context_add(context.data(), 0x42, UINT32_MAX) == -1);
    context_store(context.data(), 0x42, 0x80000000u);
    assert(context_add(context.data(), 0x42, UINT32_MAX) == INT32_MAX);
    assert(!context_send_fault_005c4090(nullptr));
    assert(!context_receive_fault_005c40a0(nullptr));
    std::uint8_t packet[] = {0xFF, 0xA5, 0xCC};
    set_packet_count_005c3670(packet, 0);
    assert(packet[0] == 0xFE && packet[1] == 0xA5 && packet[2] == 0xCC);
    for (std::uint32_t count = 1; count <= 256; ++count) {
        for (std::uint32_t low = 0; low < 256; ++low) {
            packet[0] = static_cast<std::uint8_t>(low);
            packet[1] = 0xA5;
            set_packet_count_005c3670(packet, count);
            assert(packet[0] == ((low & 0xC0) | ((count * 2 - 1) & 0x3F)));
            assert(packet[1] == 0xA5 && packet[2] == 0xCC);
        }
    }
    const auto previous_count = core::task_signals_007559b8.counter_c0;
    core::task_signals_007559b8.counter_c0 = -123;
    assert(server_count_005f7cc0() == -123);
    core::task_signals_007559b8.counter_c0 = previous_count;
}

}
