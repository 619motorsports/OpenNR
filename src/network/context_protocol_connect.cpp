#include "context_protocol_internal.h"
#include "runtime/rts.h"

namespace nr2003::network {

void __cdecl context_first_state1_005cd6b0(std::uint8_t* context) {
    auto* socket = context_socket(context);
    const auto state = socket->dispatch->state(socket);
    const bool alternative = alternative_context_005c2e00(context);
    if (state == 4) {
        set_context_state_005c3480(context, 4);
        copy_close_timeout(context);
        return;
    }
    if (context_load<std::int32_t>(context, 0xD) != 0) {
        socket = context_socket(context);
        if (socket->dispatch->progress(socket) && context_add(context, 0x15, UINT32_MAX) < 1) {
            if (!alternative || connection_log_flag_00f45ed9) report_context_005c30f0(context, 0x3F3, nullptr);
            set_context_state_005c3480(context, 4);
            set_context_error_005c3160(context, 0x3F3);
            copy_close_timeout(context);
            return;
        }
    }
    if (context[0x24] != 0) {
        context_store(context, 0x26, 0u);
        copy_close_timeout(context);
        set_context_state_005c3480(context, 3);
        return;
    }
    socket = context_socket(context);
    auto* packet = socket->dispatch->send_buffer(socket);
    const auto phase = context_load<std::int32_t>(context, 5);
    if (phase == 0) {
        socket->dispatch->begin(socket);
        set_context_phase_005c34a0(context, 1);
    } else if ((phase == 1 && state == 2) || phase == 2) {
        if (phase == 1) {
            set_context_phase_005c34a0(context, 2);
            socket = context_socket(context);
            context_store(context, 0x2E, socket->dispatch->send_interval(socket));
            if (!alternative) report_context_005c30f0(context, 0x405, nullptr);
        }
        bool sent = false;
        if (alternative) {
            packet[0] = 0xE1;
            packet[1] = 0;
            context_store(packet, 2, static_cast<std::uint16_t>(count16_005cebe0(server_count_005f7cc0())));
            socket->dispatch->write_address(socket, packet + 4);
            const char* version = ::productVersionString();
            auto* destination = packet + 0x14;
            char character;
            do {
                character = *version++;
                *destination++ = static_cast<std::uint8_t>(character);
            } while (character != 0);
            if (context_load<std::int32_t>(context, 0x2E) <= 0 && socket->dispatch->ready(socket)) {
                auto* dispatch = socket->dispatch;
                auto length = static_cast<std::uint32_t>(std::strlen(::productVersionString())) + 1 + 0x14;
                sent = dispatch->send(socket, length);
            }
        } else {
            socket = context_socket(context);
            socket->dispatch->write_address(socket, packet + 4);
            std::memset(packet + 0x14, 0, 16);
            set_packet_count_005c3670(packet + 0x14, 1);
            if (context[0x21] != 0) {
                const auto baseline = context_load<std::uint32_t>(context, 0x1D);
                packet[0] = 4;
                const auto count = count16_005cebe0(interrupt_count_005f7cd0());
                const auto difference = difference16_005cebc0(count, baseline);
                const auto adjusted = static_cast<std::uint32_t>(difference) + context_load<std::uint32_t>(context, 0x19);
                context_store(packet, 2, static_cast<std::uint16_t>(count16_005cebe0(adjusted)));
                packet[1] = 0;
                if (context_load<std::int32_t>(context, 0x2E) <= 0 && socket->dispatch->ready(socket))
                    sent = socket->dispatch->send(socket, 0x24);
            }
        }
        if (sent) context_store(context, 0x2E, socket->dispatch->send_interval(socket));
    }
    context_add(context, 0x2E, UINT32_MAX);
}

void __cdecl context_second_state1_005cd910(std::uint8_t* context) {
    auto* socket = context_socket(context);
    const auto state = socket->dispatch->state(socket);
    const bool alternative = alternative_context_005c2e00(context);
    if (state == 4) {
        set_context_state_005c3480(context, 4);
        copy_close_timeout(context);
        return;
    }
    if (context[0x24] != 0) {
        context_store(context, 0x26, 0u);
        copy_close_timeout(context);
        set_context_state_005c3480(context, 3);
        return;
    }
    if (context_load<std::int32_t>(context, 5) == 1) {
        if (state != 2) return;
        set_context_phase_005c34a0(context, 2);
        if (!alternative) report_context_005c30f0(context, 0x405, nullptr);
    } else if (context_load<std::int32_t>(context, 5) != 2) {
        return;
    }
    std::uint32_t length;
    while (context_state_005c2d40(context) == 1 && context_load<std::int32_t>(context, 5) == 2) {
        socket = context_socket(context);
        if (!socket->dispatch->receive(socket, &length)) return;
        decode_context_packet_005ce720(context);
        socket = context_socket(context);
        auto* packet = socket->dispatch->receive_buffer(socket);
        // The primary branch reads a full DWORD before it tests the low bits.
        const volatile auto flags = alternative ? packet[0] : context_load<std::uint32_t>(packet, 0);
        if (alternative ? (flags & 4) != 0 : (flags & 3) == 3) {
            set_context_state_005c3480(context, 2);
            if (!alternative || connection_log_flag_00f45ed9) report_context_005c30f0(context, 0x402, nullptr);
            reset_context_rates_005ce4d0(context);
            auto rate = static_cast<std::uint32_t>(task_rate_005f7c50());
            socket = context_socket(context);
            auto* receive_dispatch = socket->dispatch;
            auto period = static_cast<std::int32_t>(rate * context[0x22] * 3);
            context_store(context, 0x46, static_cast<float>(period));
            const auto interval = receive_dispatch->receive_interval(socket);
            auto scale = static_cast<std::int32_t>(static_cast<std::uint32_t>(task_rate_005f7c50()) * 10) / 2;
            auto* send_dispatch = socket->dispatch;
            period = static_cast<std::int32_t>(static_cast<std::uint32_t>(interval) * static_cast<std::uint32_t>(scale));
            context_store(context, 0x4A, static_cast<float>(period));
            context_store(context, 0x2E, send_dispatch->send_interval(socket));
            context_store(context, 0x2A, socket->dispatch->send_interval(socket));
            process_context_packet_005cea70(context);
        }
    }
}

}
