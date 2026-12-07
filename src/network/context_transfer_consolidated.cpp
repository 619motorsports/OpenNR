#include "../platform/ptr32.h"
#include "context_transfers.h"
#include "context_protocol_internal.h"
#include "runtime/rts.h"

// === src/network/context_transfer_primitives.cpp ===
namespace nr2003::network {

// Main 005C3FF0..005C4001. Copy the acknowledged position before rereading retries.
__declspec(noinline) void __cdecl rewind_transfer_005c3ff0(std::uint8_t*, std::uint8_t* transfer) {
    using Word = std::uint32_t;
    const Word object = nr::platform::ptr_to_u32(transfer);
    const Word acknowledged = *reinterpret_cast<const volatile Word*>(object + 0x0Cu);
    *reinterpret_cast<volatile Word*>(object + 4u) = acknowledged;
    auto* const retries = reinterpret_cast<volatile Word*>(object + 0x10u);
    *retries += 1u;
}

void __cdecl acknowledge_transfer_position_005c4010(std::uint8_t*, std::uint8_t* transfer, std::uint32_t position) {
    if (context_load<std::uint32_t>(transfer, 0xC) < position)
        context_store(transfer, 0x1C, interrupt_count_005f7cd0());
    context_store(transfer, 0xC, position);
    context_store(transfer, 0x10, 0u);
}

void __cdecl advance_context_copy_005c4040(std::uint8_t* context, std::uint32_t bytes) {
    context_add(context, 0x5E3, bytes);
    const auto count = alternative_context_005c2e00(context) ? server_count_005f7cc0() : background_count_005f7cb0();
    context_store(context, 0x11ED, count10_005cebb0(count));
}

void __cdecl flush_context_copy_005c3e60(std::uint8_t* context) {
    if (context_load<std::int32_t>(context, 0x11F1) != 1 || context[0x5EB] == 0) return;
    const auto bytes = context_load<std::uint32_t>(context, 0x5E3);
    if (bytes != 0) {
        auto* destination = context_load<std::uint8_t*>(context, 0x5E7);
        const auto* source = context + 0x5ED;
        for (auto words = bytes >> 2; words != 0; --words) {
            context_store(destination, 0, context_load<std::uint32_t>(source, 0));
            source += 4;
            destination += 4;
        }
        for (auto tail = bytes & 3; tail != 0; --tail) *destination++ = *source++;
    }
    const auto received = context_load<std::uint32_t>(context, 0x5E3);
    const auto expected = context_load<std::uint32_t>(context, 0x5DF);
    context_store(context, 0x11F1, 3u - static_cast<std::uint32_t>(received != expected));
}

}

// === src/network/context_transfer_timeout.cpp ===


// === src/network/context_transfer_ack.cpp ===
namespace nr2003::network {

void __cdecl receive_transfer_ack_005c3de0(std::uint8_t* context, std::uint8_t tag,
    std::uint32_t position, std::uint8_t complete) {
    auto* transfer = static_cast<std::uint8_t*>(::ringbufTail(context + 0xB6));
    if (transfer == nullptr) return;
    if (tag == transfer[0x22]) {
        if (complete != 0) {
            context_store(transfer, 4, position);
            context_store(transfer, 8, position);
        } else {
            const auto high_position = context_load<std::uint32_t>(transfer, 8);
            if (high_position < position) position = high_position;
        }
        acknowledge_transfer_position_005c4010(context, transfer, position);
        transfer[0x20] = 1;
    } else {
        acknowledge_transfer_position_005c4010(context, transfer, 0);
        rewind_transfer_005c3ff0(context, transfer);
    }
}

void __cdecl receive_context_transfer_005c3b30(std::uint8_t* context, std::uint8_t* packet, std::int32_t slots) {
    if (packet_type_005c3650(packet) == 3) {
        const auto complete = static_cast<std::uint8_t>((packet[0] >> 6) & 1);
        const auto position = context_load<std::uint32_t>(packet, 4);
        const auto tag = packet[2];
        receive_transfer_ack_005c3de0(context, tag, position, complete);
        packet += 16;
        slots = static_cast<std::int32_t>(static_cast<std::uint32_t>(slots) - 1);
    }
    if (slots > 0 && packet_type_005c3650(packet) == 2) {
        const auto bytes = context_load<std::uint16_t>(packet, 0) >> 6;
        const auto position = context_load<std::uint32_t>(packet, 4);
        receive_transfer_bytes_005c3bb0(context, packet[2], packet[3], position, bytes, packet + 8);
    }
}

}

// === src/network/context_transfer_receive.cpp ===
namespace nr2003::network {

void __cdecl receive_transfer_bytes_005c3bb0(std::uint8_t* context, std::uint8_t tag,
    std::uint8_t target, std::uint32_t position, std::uint32_t encoded_bytes, const std::uint8_t* source) {
    const auto bytes = encoded_bytes & 0xFFFF;
    auto copy_forward = [](std::uint8_t* destination, const std::uint8_t* input, std::uint32_t count) {
        for (auto words = count >> 2; words != 0; --words) {
            context_store(destination, 0, context_load<std::uint32_t>(input, 0));
            destination += 4;
            input += 4;
        }
        for (auto tail = count & 3; tail != 0; --tail) *destination++ = *input++;
    };
    switch (context_load<std::uint32_t>(context, 0x11F1)) {
    case 0:
        goto begin_transfer;
    case 1:
        goto inspect_transfer;
    case 2:
        if (context[0x11F6] == tag && position == context_load<std::uint32_t>(context, 0x5E3)) {
            if (bytes != 0) {
                auto* destination = context_load<std::uint8_t*>(context, 0x5E7) + position;
                copy_forward(destination, source, bytes);
                advance_context_copy_005c4040(context, bytes);
            }
            if (context_load<std::uint32_t>(context, 0x5E3) == context_load<std::uint32_t>(context, 0x5DF))
                context_store(context, 0x11F1, 3u);
        }
        break;
    case 3:
        break;
    default:
        return;
    }
    context[0x11F7] = 1;
    return;

begin_transfer:
    if (context[0x11F6] == tag || position != 0) {
        context[0x11F7] = 1;
        return;
    }
    context_store(context, 0x5DF, context_load<std::uint32_t>(source, 0));
    source += 4;
    context_store(context, 0x5E3, 0u);
    {
        const auto count = alternative_context_005c2e00(context) ? server_count_005f7cc0() : background_count_005f7cb0();
        context_store(context, 0x11ED, count10_005cebb0(count));
    }
    context_store(context, 0x5E7, 0u);
    context[0x5EB] = 0;
    context[0x5EC] = 0;
    context[0x11F5] = target;
    context[0x11F6] = tag;
    context[0x11F7] = 1;
    context[0x11F8] = 1;
    context_store(context, 0x11F1, 1u);

inspect_transfer:
    if (context[0x11F6] != tag) {
        if (context[0x5EC] != 0) {
            context_store(context, 0x11F1, 0u);
            context[0x5EC] = 0;
            goto begin_transfer;
        }
    } else if (context[0x5EC] != 0) {
        const auto received = context_load<std::uint32_t>(context, 0x5E3);
        const auto expected = context_load<std::uint32_t>(context, 0x5DF);
        if (received != expected) advance_context_copy_005c4040(context, expected - received);
        if (bytes + position == context_load<std::uint32_t>(context, 0x5DF)) {
            context_store(context, 0x11F1, 0u);
            context[0x5EC] = 0;
        }
        context[0x11F7] = 1;
        return;
    }
    if (context[0x11F6] == tag && position == context_load<std::uint32_t>(context, 0x5E3)) {
        auto amount = static_cast<std::int32_t>(0xC00u - context_load<std::uint32_t>(context, 0x5E3));
        if (static_cast<std::int32_t>(bytes) <= amount) amount = static_cast<std::int32_t>(bytes);
        if (amount > 0) {
            copy_forward(context + position + 0x5ED, source, amount);
            advance_context_copy_005c4040(context, amount);
        }
    }
    context[0x11F7] = 1;
}

}
