#include "game_server_status_packets.h"
#include "../physics/model_wear.h"
#include "../network/socket_service.h"

namespace nr2003::core {
namespace {
std::uint32_t text_size(const char* text) {
    auto cursor = reinterpret_cast<std::uintptr_t>(text);
    std::uint32_t remaining = 0xFFFFFFFFu;
    while (remaining != 0) {
        --remaining;
        if (*reinterpret_cast<volatile const char*>(cursor++) == 0) break;
    }
    return ~remaining;
}
void send_view_error(std::uint8_t* context, char* text) {
    const auto code = server_error_code_0061cdf0(0x10);
    network::format_network_message_00619640(text, 80, code, nullptr);
    text[79] = 0;
    network::submit_context_transfer_005c38b0(context, 0x81, text_size(text), text);
    set_game_server_record_state_00544c20(context, 1);
}
}

// NR2003.exe 0061CDF0, ten bytes.
std::int32_t __cdecl server_error_code_0061cdf0(std::int32_t code) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(code) + 0x4B0u);
}

// NR2003.exe 00545470, 348 bytes. The transfer method writes only the native result byte.
void __cdecl update_server_view_transfer_00545470(std::uint8_t* context) {
    const auto index = network::context_index_005c2e10(context);
    const auto slot = static_cast<std::uint32_t>(index);
    if (!game_server_view_active_0061f420()) return;
    if (server_record_field<std::uint8_t>(slot, 0xD4) != 0) return;
    char text[80];
    if (server_view_transfer_pending_00625e40(index)) {
        void* data;
        std::int32_t bytes;
        std::uint8_t error;
        if (read_server_view_transfer_00625f70(&data, &bytes, &error, index) != 0) {
            if (error != 0) {
                send_view_error(context, text);
            } else if (bytes == 0 || (network::submit_context_transfer_005c38b0(context, 0x45,
                static_cast<std::uint32_t>(bytes), data) != 0 && finish_server_view_transfer_00625ff0(index))) {
                server_record_field<std::uint8_t>(slot, 0xD4) = 1;
            }
        }
    }
    if (server_view_transfer_pending_00625e40(index)) {
        const auto now = network::interrupt_count_005f7cd0();
        if (now > server_record_field<std::int32_t>(slot, 0xD0)) send_view_error(context, text);
    }
}

// NR2003.exe 005455D0, 317 bytes. Packet tails remain uninitialized.
void __cdecl update_server_phase_one_context_005455d0(std::uint8_t* context) {
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    const auto state = game_server_record_state_00544d20(context);
    if (state == 0) {
        network::clear_context_received_005c2fb0(context);
        update_server_view_transfer_00545470(context);
    } else if (state == 1) {
        network::clear_context_received_005c2fb0(context);
        if (static_cast<std::uint8_t>(network::context_has_transfers_005c3850(context)) == 0)
            disconnect_game_server_model_00544d80(context);
    } else if (state == 2) {
        std::uint8_t received[16];
        while (network::context_receive_used_005c2ea0(context) > 0) {
            network::read_context_received_005c2f70(context, 1, received);
            if (network::packet_type_005c3650(received) == 4) {
                const auto sequence = game_server_sequence_00544be0();
                if (server_packet_field<std::uint32_t>(received, 4) != sequence)
                    server_record_field<std::uint8_t>(index, 5) = 1;
            }
        }
        if (server_record_field<std::uint8_t>(index, 5) != 0 &&
            static_cast<std::uint8_t>(network::matching_context_transfer_005c37f0(context, 0x42, nullptr)) == 0 &&
            network::submit_context_transfer_005c38b0(context, 0x42, 0xAD, game_server_session_00bebd38) != 0)
            server_record_field<std::uint8_t>(index, 5) = 0;
        update_server_model_context_004fa490(context);
        if (network::context_send_available_005c2e40(context) > 0) {
            std::uint8_t packet[16];
            network::set_packet_count_005c3670(packet, 4);
            server_packet_field<std::uint32_t>(packet, 4) = game_server_sequence_00544be0();
            network::enqueue_context_packets_005c2ec0(context, 1, packet);
        }
    }
}

// NR2003.exe 00545D20, 320 bytes. The rate and counter retain DWORD wrapping before signed comparison.
void __cdecl update_server_phase_two_tail_00545d20(std::uint8_t* context) {
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    const auto state = game_server_record_state_00544d20(context);
    if (state == 0) {
        update_server_view_transfer_00545470(context);
    } else if (state == 2) {
        if (server_record_field<std::uint8_t>(index, 5) != 0 &&
            static_cast<std::uint8_t>(network::matching_context_transfer_005c37f0(context, 0x42, nullptr)) == 0 &&
            network::submit_context_transfer_005c38b0(context, 0x42, 0xAD, game_server_session_00bebd38) != 0)
            server_record_field<std::uint8_t>(index, 5) = 0;
        send_server_pending_packet_00545290(context);
        update_server_model_context_004fa490(context);
        send_server_status_00544eb0(context);
    } else if (state == 3) {
        update_server_model_context_004fa490(context);
        send_server_model_status_005451f0(context);
        if (server_record_field<std::uint8_t>(index, 6) != 0) {
            server_record_field<std::uint32_t>(index, 0x1C) += 1u;
            const auto rate = static_cast<std::uint32_t>(network::task_rate_005f7c50());
            const auto count = server_record_field<std::int32_t>(index, 0x1C);
            if (count > static_cast<std::int32_t>(rate + rate)) server_record_field<std::uint8_t>(index, 6) = 0;
        }
        const auto other_mode = nr::physics::race_mode_005099b0() != 5;
        if (!server_model_ready_004fa3c0(context)) {
            if (server_record_field<std::uint8_t>(index, -5) == 0 && report_server_model_004f9e70(context, 2, 0x866, nullptr) != 0)
                server_record_field<std::uint8_t>(index, -5) = 1;
        } else if (game_server_phase_count_00544e90() == 1 && other_mode) {
            update_server_model_race_005b1120(context);
        }
    }
}
}
