#include "context_packets.h"
#include "context_protocol_internal.h"
#include "runtime/rts.h"

namespace nr2003::network {

void __cdecl process_context_packet_005cea70(std::uint8_t* context) {
    const auto slots = packet_slots_005c34b0(context_receive_size_005c31e0(context));
    auto* socket = context_socket(context);
    auto* packet = socket->dispatch->receive_buffer(socket);
    auto cursor = reinterpret_cast<std::uintptr_t>(packet) + 4;
    const auto end = cursor + slots * 16;
    while (cursor < end) {
        auto* record = reinterpret_cast<std::uint8_t*>(cursor);
        const auto type = packet_type_005c3650(record);
        if (type == 0x20) {
            const auto extra = (context_load<std::uint16_t>(record, 0) & 0x3C0) >> 6;
            const auto count = extra + 1;
            if (cursor + count * 16 <= end && ::ringbufAvail(context + 0x11F9) > extra)
                ::ringbufWrite(context + 0x11F9, count, record);
            // The native write can affect the record. Reload the length field.
            cursor += (((context_load<std::uint16_t>(record, 0) & 0x3C0) >> 6) + 1) * 16;
        } else {
            if (type == 1 || type == 2 || type == 3) {
                if (cursor >= end) return;
                if (packet_type_005c3650(record) != 2 && packet_type_005c3650(record) != 3) return;
                const auto bytes = static_cast<std::int32_t>(static_cast<std::uint32_t>(end - cursor));
                receive_context_transfer_005c3b30(context, record, bytes >> 4);
                return;
            }
            if (type == 0x11) read_context_address_005c3410(context, record);
            else if (::ringbufAvail(context + 0x11F9) > 0) ::ringbufWrite(context + 0x11F9, 1, record);
            cursor += 16;
        }
    }
}

}
