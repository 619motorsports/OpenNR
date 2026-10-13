#include "context_protocol_internal.h"
#include "runtime/rts.h"

namespace nr2003::network {

void __cdecl context_first_state2_005cdac0(std::uint8_t* context) {
    auto* socket = context_socket(context);
    if (socket->dispatch->state(socket) != 2 || !check_context_rates_005ce510(context)
        || context_send_fault_005c4090(context)) {
        set_context_state_005c3480(context, 4);
        copy_close_timeout(context);
        return;
    }
    if (context[0x24] != 0) {
        context_store(context, 0x26, 4u);
        copy_close_timeout(context);
        set_context_state_005c3480(context, 3);
        return;
    }
    bool attempted = false;
    if (context_load<std::int32_t>(context, 0x2E) < 1) {
        socket = context_socket(context);
        if (socket->dispatch->ready(socket)) {
            attempted = true;
            auto* packet = socket->dispatch->send_buffer(socket);
            // The length output occupies the original context argument's slot.
            auto length = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(context));
            std::int32_t special_count;
            build_context_packet_005cded0(context, packet, &length, &special_count);
            socket = context_socket(context);
            if (socket->dispatch->send(socket, length)) {
                context_add(context, 0x3A, 1);
                const auto interval = socket->dispatch->send_interval(socket);
                context_store(context, 0x2E, interval);
                if (special_count > 0) context_store(context, 0x2A, static_cast<std::uint32_t>(interval) * 5);
            }
        }
    }
    if (!attempted) {
        const auto used = ::ringbufUsed(context + 0xA2);
        if (used > 0) ::ringbufAdvanceTail(context + 0xA2, used);
    }
    context_add(context, 0x2E, UINT32_MAX);
    context_add(context, 0x2A, UINT32_MAX);
}

}
