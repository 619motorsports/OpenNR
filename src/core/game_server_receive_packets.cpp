#include "game_server_receive.h"
#include "../physics/model_initialize.h"
#include "../physics/model_damage_totals.h"

namespace nr2003::core {
static bool packet_session_matches(std::uint8_t* packet) {
    const auto session = game_server_session_index_00509990();
    const auto encoded = server_packet_field<std::uint32_t>(packet, 2);
    return static_cast<std::int32_t>(session) == (static_cast<std::int16_t>(encoded << 4) >> 8);
}

// NR2003.exe 00545840, 83 bytes. The decoder takes the original FLOAT bits on the stack.
void __cdecl receive_server_model_packet_00545840(std::uint8_t*, std::uint8_t* packet) {
    if ((server_packet_field<std::uint8_t>(packet, 1) & 0xFC) != 0) return;
    if (game_server_phase_count_00544e90() != 1) return;
    const auto rate = *reinterpret_cast<volatile std::uint32_t*>(&nr::physics::model_task_rate_00b32e1c);
    const auto index = server_packet_field<std::uint32_t>(packet, 0x3C) & 0x7F;
    auto* decoder = reinterpret_cast<ServerModelDecoder*>(reinterpret_cast<std::uintptr_t>(nr::physics::model_aux_records_00b32e20)
        + index * 0x32Cu);
    decoder->decode_extended_005a0390(packet, rate);
    const auto model = server_packet_field<std::uint32_t>(packet, 0x3C) & 0x7F;
    auto* receiver = reinterpret_cast<ServerModelReceiver*>(nr::physics::get_model_record_004f5970(model));
    receiver->receive_extended_005a1740(packet);
}

// NR2003.exe 005458A0, 1050 bytes. Packet reads and repeated queries retain their native order.
void __cdecl update_server_phase_two_context_005458a0(std::uint8_t* context) {
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    const auto state = game_server_record_state_00544d20(context);
    if (state == 0) {
        network::clear_context_received_005c2fb0(context);
        return;
    }
    if (state == 1) {
        network::clear_context_received_005c2fb0(context);
        if (static_cast<std::uint8_t>(network::context_has_transfers_005c3850(context)) == 0)
            disconnect_game_server_model_00544d80(context);
        return;
    }
    // The short packet decoder can read into the following native scratch area.
    struct { std::uint8_t packet[16]; std::uint8_t extended[256]; } local;
    static_assert(sizeof(local) == 272);
    auto* packet = local.packet;
    if (state == 2) {
        if (network::context_receive_used_005c2ea0(context) <= 0) return;
        while (game_server_record_state_00544d20(context) == 2) {
            network::read_context_received_005c2f70(context, 1, packet);
            if (context == game_server_context_00bef36c && game_server_phase_count_00544e90() == 0
                && network::packet_type_005c3650(packet) == 5
                && game_server_sequence_00544be0() == server_packet_field<std::uint32_t>(packet, 8)) {
                prepare_server_model_session_004f99b0();
                network::clear_context_received_005c2fb0(context);
            } else if (network::packet_type_005c3650(packet) == 5
                && game_server_sequence_00544be0() == server_packet_field<std::uint32_t>(packet, 8)
                && game_server_phase_count_00544e90() >= 1
                && packet_session_matches(packet)) {
                set_game_server_record_state_00544c20(context, 3);
                network::clear_context_received_005c2fb0(context);
                if (server_record_field<std::uint8_t>(index, -0x187) != 0
                    && game_server_phase_count_00544e90() != 2
                    && (server_packet_field<std::uint8_t>(packet, 0) & 0xC0) == 0)
                    server_record_field<std::uint8_t>(index, -0x187) = 0;
            } else if ((network::packet_type_005c3650(packet) == 5
                    && game_server_sequence_00544be0() != server_packet_field<std::uint32_t>(packet, 8))
                || (network::packet_type_005c3650(packet) == 4
                    && game_server_sequence_00544be0() != server_packet_field<std::uint32_t>(packet, 4))) {
                server_record_field<std::uint8_t>(index, 5) = 1;
            }
            if (network::context_receive_used_005c2ea0(context) < 1) return;
        }
        return;
    }
    if (state != 3 || network::context_receive_used_005c2ea0(context) <= 0) return;
    while (game_server_record_state_00544d20(context) == 3) {
        network::read_context_received_005c2f70(context, 1, packet);
        if (network::packet_type_005c3650(packet) == 4
            || (network::packet_type_005c3650(packet) == 5
                && (game_server_sequence_00544be0() != server_packet_field<std::uint32_t>(packet, 8)
                    || !packet_session_matches(packet)))) {
            set_game_server_record_state_00544c20(context, 2);
            network::clear_context_received_005c2fb0(context);
            return;
        }
        if (network::packet_type_005c3650(packet) == 5) {
            if (server_record_field<std::uint8_t>(index, -0x187) != 0
                && game_server_phase_count_00544e90() != 2
                && (server_packet_field<std::uint8_t>(packet, 0) & 0xC0) == 0)
                server_record_field<std::uint8_t>(index, -0x187) = 0;
        } else if (network::packet_type_005c3650(packet) == 0) {
            if (game_server_phase_count_00544e90() == 1) {
                const auto rate = *reinterpret_cast<volatile std::uint32_t*>(&nr::physics::model_task_rate_00b32e1c);
                const auto model = server_packet_field<std::uint8_t>(packet, 7) & 0x7F;
                auto* decoder = reinterpret_cast<ServerModelDecoder*>(reinterpret_cast<std::uintptr_t>(nr::physics::model_aux_records_00b32e20)
                    + model * 0x32Cu);
                decoder->decode_short_005a0590(packet, rate);
                const auto received_model = (server_packet_field<std::uint32_t>(packet, 4) >> 24) & 0x7F;
                auto* receiver = reinterpret_cast<ServerModelReceiver*>(nr::physics::get_model_record_004f5970(received_model));
                receiver->receive_short_005a1810(packet);
            }
        } else if (network::packet_type_005c3650(packet) != 0x10) {
            if (network::packet_type_005c3650(packet) == 0x12) {
                const auto first = server_packet_field<std::uint32_t>(packet, 0);
                const auto second = server_packet_field<std::uint32_t>(packet, 4);
                server_record_field<std::uint8_t>(index, 6) = 1;
                server_record_field<std::uint32_t>(index, 0x1C) = 0;
                server_record_field<std::uint32_t>(index, 0x20) = first;
                const auto third = server_packet_field<std::uint32_t>(packet, 8);
                server_record_field<std::uint32_t>(index, 0x24) = second;
                const auto fourth = server_packet_field<std::uint32_t>(packet, 12);
                server_record_field<std::uint32_t>(index, 0x28) = third;
                server_record_field<std::uint32_t>(index, 0x2C) = fourth;
            } else if (network::packet_type_005c3650(packet) == 6) {
                if (game_server_phase_count_00544e90() != 1) return;
                set_server_pending_packet_00546500(context);
                network::clear_context_received_005c2fb0(context);
                return;
            } else if (network::packet_type_005c3650(packet) == 0x20) {
                const auto first = server_packet_field<std::uint32_t>(packet, 0);
                if ((first & 0x3C0) == 0) {
                    receive_server_model_packet_00545840(context, packet);
                } else {
                    auto* extended = local.extended;
                    const auto third = server_packet_field<std::uint32_t>(packet, 8);
                    const auto second = server_packet_field<std::uint32_t>(packet, 4);
                    server_packet_field<std::uint32_t>(extended, 0) = first;
                    server_packet_field<std::uint32_t>(extended, 8) = third;
                    server_packet_field<std::uint32_t>(extended, 4) = second;
                    const auto fourth = server_packet_field<std::uint32_t>(packet, 12);
                    server_packet_field<std::uint32_t>(extended, 12) = fourth;
                    network::read_context_received_005c2f70(context, (first >> 6) & 0xF, extended + 16);
                    receive_server_model_packet_00545840(context, extended);
                }
            }
        }
        if (network::context_receive_used_005c2ea0(context) < 1) return;
    }
}
}
