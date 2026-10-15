#include "game_server_phases.h"
#include "../network/communication.h"
#include "../network/context_protocol.h"
#include "../network/session_queues.h"

namespace nr2003::core {

// NR2003.exe 00545710, 67 bytes; 00545CD0, 67 bytes.
void __cdecl visit_server_phase_one_00545710(std::uint8_t* context) {
    const auto state = network::context_state_005c2d40(context);
    if (state == 2) {
        update_server_transfer_005a7210(context);
        if (game_server_phase_00544e60() == 1) update_server_phase_one_context_005455d0(context);
    } else if (state > 2 && state <= 4) disconnect_game_server_model_00544d80(context);
}

void __cdecl visit_server_phase_two_00545cd0(std::uint8_t* context) {
    const auto state = network::context_state_005c2d40(context);
    if (state == 2) {
        update_server_transfer_005a7210(context);
        if (game_server_phase_00544e60() == 2) update_server_phase_two_context_005458a0(context);
    } else if (state > 2 && state <= 4) disconnect_game_server_model_00544d80(context);
}

// NR2003.exe 00545E60, 30 bytes; 00546650, 54 bytes.
void __cdecl visit_server_phase_two_tail_00545e60(std::uint8_t* context) {
    if (network::context_state_005c2d40(context) == 2) update_server_phase_two_tail_00545d20(context);
}

void __cdecl visit_server_phase_three_00546650(std::uint8_t* context) {
    const auto state = network::context_state_005c2d40(context);
    if (state == 2) {
        update_server_transfer_005a7210(context);
        network::clear_context_received_005c2fb0(context);
    } else if (state > 2 && state <= 4) disconnect_game_server_model_00544d80(context);
}

// NR2003.exe 00546690, 143 bytes. The native packet retains all sixteen bytes, including its uninitialized tail.
void __cdecl visit_server_phase_three_tail_00546690(std::uint8_t* context) {
    if (network::context_state_005c2d40(context) != 2) return;
    if (network::context_send_available_005c2e40(context) > 0) {
        prepare_server_phase_three_packet_00545090(context);
        if (network::context_send_available_005c2e40(context) > 0) {
            std::uint8_t packet[16];
            network::set_packet_count_005c3670(packet, 6);
            *static_cast<volatile std::uint8_t*>(packet) |= 0x40;
            const auto count = static_cast<std::uint32_t>(network::server_count_005f7cc0());
            const auto previous = *reinterpret_cast<volatile std::uint32_t*>(game_server_packet_count_00bebca8);
            *reinterpret_cast<volatile std::uint32_t*>(packet + 4) = count - previous;
            network::enqueue_context_packets_005c2ec0(context, 1, packet);
        }
    }
    network::context_index_005c2e10(context);
    const auto state = game_server_record_state_00544d20(context);
    if (state >= 2 && state <= 3) update_server_model_context_004fa490(context);
}

}
