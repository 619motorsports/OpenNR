#include "context_protocol_internal.h"
#include "runtime/rts.h"
#include "context_protocol.h"

// === src/network/context_protocol_close.cpp ===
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

// === src/network/context_protocol_connect.cpp ===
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

// === src/network/context_protocol_primitives.cpp ===
namespace nr2003::network {

std::int32_t __cdecl server_count_005f7cc0() {
    return core::task_signals_007559b8.counter_c0;
}

std::int32_t __cdecl context_mode_005c2d20(const std::uint8_t* context) {
    auto* socket = context_socket(context);
    if (socket == nullptr) return 0;
    std::int32_t mode;
    std::memcpy(&mode, socket, 4);
    return mode;
}

void __cdecl set_context_phase_005c34a0(std::uint8_t* context, std::int32_t phase) {
    context_store(context, 5, phase);
}

void __cdecl set_context_error_005c3160(std::uint8_t* context, std::int32_t error) {
    context_store(context, 0x1289, error);
}

void __cdecl set_packet_count_005c3670(std::uint8_t* packet, std::uint32_t count) {
    if (count == 0) {
        packet[0] &= 0xFE;
        return;
    }
    auto word = context_load<std::uint16_t>(packet, 0) | 1u;
    word ^= ((count * 2 - 1) ^ word) & 0x3E;
    context_store(packet, 0, static_cast<std::uint16_t>(word));
}

// Both original leaves contain only XOR AL,AL and RET.
bool __cdecl context_send_fault_005c4090(std::uint8_t*) { return false; }
bool __cdecl context_receive_fault_005c40a0(std::uint8_t*) { return false; }

}

// === src/network/context_protocol_rates.cpp ===
namespace nr2003::network {

void __cdecl reset_context_rates_005ce4d0(std::uint8_t* context) {
    auto* socket = context_socket(context);
    const auto send_interval = socket->dispatch->send_interval(socket);
    auto* receive_dispatch = socket->dispatch;
    context_store(context, 0x32, send_interval);
    context_store(context, 0x36, receive_dispatch->receive_interval(socket));
    context_store(context, 0x3A, 0u);
    context_store(context, 0x3E, 0u);
    context_store(context, 0x42, static_cast<std::uint32_t>(task_rate_005f7c50()) * 25);
}

bool __cdecl check_context_rates_005ce510(std::uint8_t* context) {
    auto* socket = context_socket(context);
    const auto send_interval = context_load<std::int32_t>(context, 0x32);
    if (socket->dispatch->send_interval(socket) == send_interval) {
        const auto receive_interval = context_load<std::int32_t>(context, 0x36);
        if (socket->dispatch->receive_interval(socket) == receive_interval) {
            if (send_interval == 0 || receive_interval == 0) {
                append_socket_report_005c3130(context, "Device 'send/recv every' invalid");
                return false;
            }
            if (context_add(context, 0x42, UINT32_MAX) > 0) return true;
            auto rate = static_cast<std::int32_t>(static_cast<std::uint32_t>(task_rate_005f7c50()) * 25);
            if (context_load<std::int32_t>(context, 0x3A) < (rate / send_interval) / 3) {
                set_context_error_005c3160(context, 0x3F6);
                if (context_reports(context)) report_context_005c30f0(context, 0x3F6, nullptr);
                return false;
            }
            rate = static_cast<std::int32_t>(static_cast<std::uint32_t>(task_rate_005f7c50()) * 25);
            if (context_load<std::int32_t>(context, 0x3E) < (rate / receive_interval) / 3) {
                set_context_error_005c3160(context, 0x3F5);
                if (context_reports(context)) report_context_005c30f0(context, 0x3F5, nullptr);
                return false;
            }
        }
    }
    reset_context_rates_005ce4d0(context);
    return true;
}

}

// === src/network/context_protocol_report.cpp ===
namespace nr2003::network {

void __cdecl report_context_005c30f0(std::uint8_t* context, int code, const char* detail) {
    char message[128];
    format_network_message_00619640(message, 128, code, detail);
    append_socket_report_005c3130(context, message);
}

}

// === src/network/context_protocol_send.cpp ===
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
