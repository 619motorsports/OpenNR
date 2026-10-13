#include "context_packets.h"
#include "context_protocol_internal.h"
#include "runtime/rts.h"

namespace nr2003::network {

void __cdecl build_context_packet_005cded0(std::uint8_t* context, std::uint8_t* packet,
    std::uint32_t* length, std::int32_t* special_count) {
    *length = 0;
    *special_count = 0;
    std::uint32_t used_slots = 0;
    std::uint32_t sequence;
    if (alternative_context_005c2e00(context)) {
        const auto adjustment = context[0x22];
        packet[0] = 3;
        packet[1] = adjustment;
        sequence = count16_005cebe0(server_count_005f7cc0());
    } else {
        const auto baseline = context_load<std::uint32_t>(context, 0x1D);
        packet[0] = 4;
        packet[1] = 0;
        const auto interrupt = static_cast<std::uint32_t>(interrupt_count_005f7cd0()) - 1;
        const auto delta = difference16_005cebc0(count16_005cebe0(interrupt), baseline);
        sequence = count16_005cebe0(static_cast<std::uint32_t>(delta) + context_load<std::uint32_t>(context, 0x19));
    }
    context_store(packet, 2, static_cast<std::uint16_t>(sequence));
    *length = 4;
    const auto capacity = context_send_capacity_005c31a0(context);
    const auto slots = packet_slots_005c34b0(capacity);
    const auto reserve = reserve_context_slots_005c3ec0(context);
    const auto available = ::ringbufUsed(context + 0xA2);
    auto ordinary = static_cast<std::int32_t>(slots - reserve);
    if (available < ordinary) ordinary = available;
    const auto discarded = static_cast<std::int32_t>(static_cast<std::uint32_t>(available) - ordinary);
    const auto transfer_slots = context_transfer_slots_005c3f00(context);
    auto remaining = static_cast<std::int32_t>(slots - ordinary);
    if (static_cast<std::int32_t>(transfer_slots) <= remaining) remaining = static_cast<std::int32_t>(transfer_slots);
    while (ordinary > 0) {
        auto* record = packet + used_slots * 16 + 4;
        ::ringbufRead(record, 1, context + 0xA2);
        if (packet_type_005c3650(record) == 0x20) {
            const auto extra = (context_load<std::uint16_t>(record, 0) & 0x3C0) >> 6;
            if (extra < ordinary) {
                ::ringbufRead(record + 16, extra, context + 0xA2);
                *length += (extra + 1) * 16;
                used_slots += extra + 1;
            } else {
                ordinary = static_cast<std::int32_t>(static_cast<std::uint32_t>(ordinary) - 1 - extra);
                ::ringbufAdvanceTail(context + 0xA2, extra);
                continue;
            }
            ordinary = static_cast<std::int32_t>(static_cast<std::uint32_t>(ordinary) - 1 - extra);
        } else {
            ++used_slots;
            *length += 16;
            ordinary = static_cast<std::int32_t>(static_cast<std::uint32_t>(ordinary) - 1);
        }
    }
    if (discarded > 0) ::ringbufAdvanceTail(context + 0xA2, discarded);
    if (context_copy_pending_005c40b0(context) != 0) {
        auto* record = packet + used_slots * 16 + 4;
        set_packet_count_005c3670(record, 3);
        const auto complete = context[0x5EC] != 0;
        auto word = context_load<std::uint16_t>(record, 0);
        context[0x11F7] = 0;
        context_store(record, 4, context_load<std::uint32_t>(context, 0x5E3));
        const auto tag = context[0x11F6];
        word ^= ((static_cast<std::uint32_t>(complete) << 6) ^ word) & 0x40;
        context_store(record, 0, word);
        record[2] = tag;
        remaining = static_cast<std::int32_t>(static_cast<std::uint32_t>(remaining) - 1);
        ++used_slots;
        *length += 16;
    }
    if (remaining > 0) {
        auto* transfer = static_cast<std::uint8_t*>(::ringbufTail(context + 0xB6));
        auto* record = packet + used_slots * 16 + 4;
        set_packet_count_005c3670(record, 2);
        const auto old_length = *length;
        const auto first_tag = transfer[0x21];
        record[2] = transfer[0x22];
        const auto position = context_load<std::uint32_t>(transfer, 4);
        record[3] = first_tag;
        *length = old_length + 8;
        context_store(record, 4, position);
        auto* destination = record + 8;
        if (position == 0) {
            context_store(destination, 0, context_load<std::uint32_t>(transfer, 0));
            destination += 4;
            *length = old_length + 12;
        }
        const auto header_length = *length;
        const auto space = static_cast<std::int32_t>(capacity - header_length);
        auto amount = static_cast<std::int32_t>(context_load<std::uint32_t>(transfer, 0) - context_load<std::uint32_t>(transfer, 4));
        if (space <= amount) amount = space;
        const auto encoded = static_cast<std::uint16_t>((record[0] & 0x3F) ^ (static_cast<std::uint32_t>(amount) << 6));
        context_store(record, 0, encoded);
        if ((encoded & 0xFFC0) != 0) {
            auto* source = context_load<std::uint8_t*>(transfer, 0x14) + context_load<std::uint32_t>(transfer, 4);
            auto words = (encoded >> 6) >> 2;
            while (words-- != 0) {
                context_store(destination, 0, context_load<std::uint32_t>(source, 0));
                destination += 4;
                source += 4;
            }
            auto bytes = (encoded >> 6) & 3;
            while (bytes-- != 0) *destination++ = *source++;
        }
        const auto copied = context_load<std::uint16_t>(record, 0) >> 6;
        const auto advanced = context_load<std::uint32_t>(transfer, 4) + copied;
        context_store(transfer, 4, advanced);
        if (context_load<std::uint32_t>(transfer, 8) < advanced) context_store(transfer, 8, advanced);
        *length = header_length + copied;
        *special_count = copied;
    }
    if (remaining == 0 && static_cast<std::int32_t>(used_slots) < static_cast<std::int32_t>(slots)) {
        set_packet_count_005c3670(packet + used_slots * 16 + 4, 1);
        *length += 16;
    }
}

}
