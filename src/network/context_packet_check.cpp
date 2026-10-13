#include "context_packets.h"
#include "context_protocol_internal.h"

#include <array>
#include <cassert>

namespace nr2003::network {

void check_context_packet_primitives() {
    assert(packet_slots_005c34b0(0) == 0);
    assert(packet_slots_005c34b0(4) == 0);
    assert(packet_slots_005c34b0(5) == 0);
    assert(packet_slots_005c34b0(19) == 0);
    assert(packet_slots_005c34b0(20) == 1);
    assert(packet_slots_005c34b0(0x404) == 64);
    assert(packet_slots_005c34b0(UINT32_MAX) == 0x0FFFFFFF);
    std::uint8_t packet[2];
    for (std::uint32_t word = 0; word != 0x10000; ++word) {
        context_store(packet, 0, static_cast<std::uint16_t>(word));
        const auto expected = word & 1 ? static_cast<std::int32_t>((word & 0x3E) / 2 + 1) : 0;
        assert(packet_type_005c3650(packet) == expected);
    }
    std::array<std::uint8_t, 0x128D> context{};
    assert(context_copy_pending_005c40b0(context.data()) == 0);
    context[0x11F7] = 0x80;
    assert(context_copy_pending_005c40b0(context.data()) == 0x80);
    auto& signals = core::task_signals_007559b8;
    const auto previous_count = signals.counter_bc;
    const auto previous_signal = signals.third_signal;
    signals.third_signal = -1;
    set_background_count_005f7d00(-32768);
    assert(signals.counter_bc == -32768 && signals.third_signal == 0);
    set_background_count_005f7d00(INT32_MAX);
    assert(signals.counter_bc == INT32_MAX && signals.third_signal == 1);
    signals.counter_bc = previous_count;
    signals.third_signal = previous_signal;
}

}
