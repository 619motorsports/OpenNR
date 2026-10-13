#include "context_packets.h"
#include "context_protocol_internal.h"
#include "runtime/rts.h"

namespace nr2003::network {

std::uint32_t __cdecl context_send_capacity_005c31a0(std::uint8_t* context) {
    auto* socket = context_socket(context);
    if (socket->dispatch->state(socket) != 2) return 0;
    const auto bytes = socket->dispatch->send_capacity(socket);
    return bytes > 0x404 ? 0x404 : bytes;
}

std::uint32_t __cdecl context_receive_size_005c31e0(std::uint8_t* context) {
    auto* socket = context_socket(context);
    if (socket->dispatch->state(socket) != 2) return 0;
    const auto bytes = socket->dispatch->receive_size(socket);
    return bytes > 0x404 ? 0x404 : bytes;
}

std::uint32_t __cdecl reserve_context_slots_005c3ec0(std::uint8_t* context) {
    if (context_load<std::int32_t>(context, 0x2A) < 1) {
        const auto transfer = context_transfer_slots_005c3f00(context);
        const auto slots = packet_slots_005c34b0(context_send_capacity_005c31a0(context));
        return static_cast<std::int32_t>(transfer) <= static_cast<std::int32_t>(slots) ? transfer : slots;
    }
    return context_copy_pending_005c40b0(context) != 0;
}

std::uint32_t __cdecl context_transfer_slots_005c3f00(std::uint8_t* context) {
    const auto pending = context_copy_pending_005c40b0(context) != 0;
    auto* transfer = static_cast<std::uint8_t*>(::ringbufTail(context + 0xB6));
    if (transfer == nullptr) return pending;
    update_transfer_timeout_005c3f60(context, transfer);
    const auto position = context_load<std::uint32_t>(transfer, 4);
    auto remaining = context_load<std::uint32_t>(transfer, 0) - position;
    if (position == 0) remaining += 4;
    return pending + 1 + ((remaining + 7) >> 4);
}

void __cdecl read_context_address_005c3410(std::uint8_t* context, std::uint8_t* packet) {
    auto* socket = context_socket(context);
    socket->dispatch->read_address(socket, packet);
}

}
