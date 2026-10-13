#include "context_protocol_internal.h"

namespace nr2003::network {

void __cdecl context_first_state3_005ce210(std::uint8_t* context) {
    auto* socket = context_socket(context);
    const auto state = socket->dispatch->state(socket);
    if (state == 4) {
        set_context_state_005c3480(context, 4);
        copy_close_timeout(context);
        return;
    }
    switch (context_load<std::int32_t>(context, 5)) {
    case 0:
        if (state == 2 && context[0x25] == 0 && context_add(context, 0x26, UINT32_MAX) > 0) {
            if (socket->dispatch->ready(socket)) {
                auto* packet = socket->dispatch->send_buffer(socket);
                packet[0] = 0xF0;
                packet[1] = 0;
                context_store(packet, 2, std::uint16_t{0});
                set_packet_count_005c3670(packet + 4, 1);
                socket->dispatch->send(socket, 0x14);
            }
        } else {
            set_context_phase_005c34a0(context, 1);
            if (context_reports(context)) report_context_005c30f0(context, 0x406, nullptr);
        }
        return;
    case 1:
        if (state != 0) {
            if (context_load<std::int32_t>(context, 0x11) != 0 && socket->dispatch->progress(socket)
                && context_add(context, 0x15, UINT32_MAX) < 1) {
                set_context_state_005c3480(context, 4);
                if (context_reports(context)) report_context_005c30f0(context, 0x3F4, nullptr);
                return;
            }
            if (state != 3) socket->dispatch->close(socket);
            return;
        }
        if (context[0x24] == 0) {
            set_context_phase_005c34a0(context, 2);
            return;
        }
        break;
    case 2:
        if (context[0x24] == 0) return;
        break;
    default:
        return;
    }
    set_context_state_005c3480(context, 0);
    if (context_reports(context)) report_context_005c30f0(context, 0x404, nullptr);
}

void __cdecl context_second_state3_005ce3b0(std::uint8_t* context) {
    auto* socket = context_socket(context);
    const auto state = socket->dispatch->state(socket);
    if (state == 4) {
        set_context_state_005c3480(context, 4);
        copy_close_timeout(context);
        return;
    }
    // The original receive call overwrites its context argument's stack slot.
    auto discarded_length = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(context));
    if (state == 2) while (socket->dispatch->receive(socket, &discarded_length)) {}
}

void __cdecl context_state4_005ce400(std::uint8_t* context) {
    if (context_load<std::int32_t>(context, 0x11) != 0) {
        auto* socket = context_socket(context);
        if (socket->dispatch->progress(socket) && context_add(context, 0x15, UINT32_MAX) < 1) {
            if (context_reports(context)) report_context_005c30f0(context, 0x3F4, nullptr);
            socket = context_socket(context);
            socket->dispatch->force_close(socket);
        }
    }
    auto* socket = context_socket(context);
    switch (socket->dispatch->state(socket)) {
    case 0:
        if (context[0x24] != 0) {
            set_context_state_005c3480(context, 0);
            if (context_reports(context)) report_context_005c30f0(context, 0x404, nullptr);
        }
        return;
    case 1:
    case 2:
    case 4:
        socket->dispatch->close(socket);
    }
}

}
