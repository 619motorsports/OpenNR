#include "context_transfers.h"
#include "context_protocol_internal.h"
#include "runtime/rts.h"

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
