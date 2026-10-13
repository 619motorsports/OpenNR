#include "context_transfers.h"
#include "context_protocol_internal.h"

#include <array>
#include <cassert>
#include <cmath>

namespace nr2003::network {

void check_context_transfer_primitives() {
    auto* context = primary_socket_context_00f0d698;
    std::array<std::uint8_t, 0x128D> previous_context;
    std::memcpy(previous_context.data(), context, previous_context.size());
    auto& signals = core::task_signals_007559b8;
    const auto previous_interrupt = signals.interrupt_count;
    const auto previous_background = signals.counter_bc;
    const auto previous_server = signals.counter_c0;
    const auto previous_rate = task_rate_value_007559b4;
    const auto previous_override = task_rate_override_00755a18;
    std::memset(context, 0, previous_context.size());
    signals.interrupt_count = 100;
    signals.counter_bc = 1027;
    signals.counter_c0 = 2053;
    std::array<std::uint8_t, 0x23> transfer{};
    context_store(transfer.data(), 0xC, 7u);
    context_store(transfer.data(), 0x10, UINT32_MAX);
    rewind_transfer_005c3ff0(context, transfer.data());
    assert(context_load<std::uint32_t>(transfer.data(), 4) == 7);
    assert(context_load<std::uint32_t>(transfer.data(), 0x10) == 0);
    acknowledge_transfer_position_005c4010(context, transfer.data(), 8);
    assert(context_load<std::uint32_t>(transfer.data(), 0x1C) == 100);
    signals.interrupt_count = 101;
    acknowledge_transfer_position_005c4010(context, transfer.data(), 7);
    assert(context_load<std::uint32_t>(transfer.data(), 0x1C) == 100);
    assert(context_load<std::uint32_t>(transfer.data(), 0xC) == 7);
    context_store(context, 0x5E3, UINT32_MAX);
    advance_context_copy_005c4040(context, 2);
    assert(context_load<std::uint32_t>(context, 0x5E3) == 1);
    assert(context_load<std::uint32_t>(context, 0x11ED) == 3);
    std::uint8_t fragment[] = {10, 0, 0, 0, 1, 2, 3, 4, 5, 6, 7};
    context_store(context, 0x11F1, 0u);
    context[0x11F6] = 0;
    receive_transfer_bytes_005c3bb0(context, 1, 9, 0, 7, fragment);
    assert(context_load<std::uint32_t>(context, 0x11F1) == 1);
    assert(context_load<std::uint32_t>(context, 0x5DF) == 10);
    assert(context_load<std::uint32_t>(context, 0x5E3) == 7);
    assert(context[0x11F5] == 9 && context[0x11F6] == 1);
    assert(context[0x11F7] == 1 && context[0x11F8] == 1);
    assert(std::memcmp(context + 0x5ED, fragment + 4, 7) == 0);
    std::uint8_t output[12]{};
    context_store(context, 0x5E7, output);
    context[0x5EB] = 1;
    flush_context_copy_005c3e60(context);
    assert(context_load<std::uint32_t>(context, 0x11F1) == 2);
    assert(std::memcmp(output, fragment + 4, 7) == 0);
    const std::uint8_t tail[] = {8, 9, 10};
    receive_transfer_bytes_005c3bb0(context, 1, 9, 7, 0x10003, tail);
    assert(context_load<std::uint32_t>(context, 0x5E3) == 10);
    assert(context_load<std::uint32_t>(context, 0x11F1) == 3);
    for (unsigned index = 0; index != 10; ++index) assert(output[index] == index + 1);
    assert(output[10] == 0 && output[11] == 0);
    context_store(context, 0x11F1, 1u);
    context[0x5EC] = 1;
    context_store(context, 0x5E3, 3u);
    receive_transfer_bytes_005c3bb0(context, 1, 9, 7, 3, tail);
    assert(context_load<std::uint32_t>(context, 0x11F1) == 0);
    assert(context_load<std::uint32_t>(context, 0x5E3) == 10);
    assert(context[0x5EC] == 0);
    context_store(context, 0x11F1, 1u);
    context_store(context, 0x5E3, 0xBFFu);
    context[0x11F6] = 1;
    receive_transfer_bytes_005c3bb0(context, 1, 9, 0xBFF, 2, tail);
    assert(context_load<std::uint32_t>(context, 0x5E3) == 0xC00);
    assert(context[0x11EC] == tail[0]);
    receive_transfer_bytes_005c3bb0(context, 1, 9, 0xC00, 2, nullptr);
    assert(context_load<std::uint32_t>(context, 0x5E3) == 0xC00);
    context_store(context, 0x11F1, 9u);
    context[0x11F7] = 0;
    receive_transfer_bytes_005c3bb0(context, 1, 9, 0, 0, nullptr);
    assert(context[0x11F7] == 0);
    task_rate_override_00755a18 = 0;
    task_rate_value_007559b4 = 36;
    context_store(context, 0x46, 216.0f);
    set_context_state_005c3480(context, 2);
    assert(std::abs(context_latency_005c32d0(context) - 1.0 / 18) < 1e-15);
    set_context_state_005c3480(context, 1);
    assert(context_latency_005c32d0(context) == 0);
    std::memcpy(context, previous_context.data(), previous_context.size());
    signals.interrupt_count = previous_interrupt;
    signals.counter_bc = previous_background;
    signals.counter_c0 = previous_server;
    task_rate_value_007559b4 = previous_rate;
    task_rate_override_00755a18 = previous_override;
}

}
