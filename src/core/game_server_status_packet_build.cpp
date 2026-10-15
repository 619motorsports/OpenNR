#include "game_server_status_packets.h"
#include "../physics/model_wear.h"

namespace nr2003::core {
using nr::physics::model_time_00509a20;

// NR2003.exe 00544EB0, 468 bytes. Only the original packet fields receive writes.
void __cdecl send_server_status_00544eb0(std::uint8_t* context) {
    const auto phase = game_server_phase_count_00544e90();
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    if (network::context_send_available_005c2e40(context) <= 0) return;
    std::uint8_t packet[16];
    network::set_packet_count_005c3670(packet, 5);
    void* model = nullptr;
    if (phase != 0) model = server_record_field<void*>(index, 0);
    if (model != nullptr) {
        const auto model_index = *reinterpret_cast<volatile std::int32_t*>(static_cast<std::uint8_t*>(model) + 0x122E);
        const auto session = game_server_session_index_00509990();
        auto word = server_packet_field<std::uint32_t>(packet, 2);
        server_packet_field<std::uint16_t>(packet, 2) = static_cast<std::uint16_t>((word & 0xFFFFF00Fu) ^ ((session & 0xFFu) << 4));
        const auto mode = static_cast<std::uint32_t>(game_server_model_mode_00509b60(model_index));
        word = server_packet_field<std::uint32_t>(packet, 2);
        server_packet_field<std::uint16_t>(packet, 2) = static_cast<std::uint16_t>((word & 0xFFFu) ^ (mode << 12));
        const auto race_mode = static_cast<std::uint32_t>(nr::physics::race_mode_005099b0());
        const auto low = server_packet_field<std::uint8_t>(packet, 0);
        server_packet_field<std::uint16_t>(packet, 0) = static_cast<std::uint16_t>(((race_mode & 0xFFu) << 8) ^ low);
        const auto server_mode = game_server_mode_00544bb0();
        const auto nibble = (server_mode ^ server_packet_field<std::uint8_t>(packet, 2)) & 0xFu;
        server_packet_field<std::uint16_t>(packet, 2) ^= static_cast<std::uint16_t>(nibble);
        const auto bits = phase == 2 ? 1u : (phase == 3 ? 2u : 0u);
        const auto low_flags = server_packet_field<std::uint8_t>(packet, 0);
        server_packet_field<std::uint16_t>(packet, 0) ^= static_cast<std::uint16_t>(((bits << 6) ^ low_flags) & 0xC0u);
        auto* time_output = packet + 4;
        double saved;
        __asm {
            call model_time_00509a20
            mov eax, time_output
            fstp dword ptr [eax]
            call model_time_00509a20
            fstp qword ptr saved
        }
        const auto output_index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
        auto* previous = &server_record_field<double>(output_index, -0x18F);
        __asm {
            fld qword ptr saved
            mov eax, previous
            fstp qword ptr [eax]
        }
    } else {
        const auto flags = *reinterpret_cast<volatile std::uint32_t*>(game_server_session_00bebd38 + 0x4C);
        server_packet_field<std::uint16_t>(packet, 2) &= 0xF00F;
        if ((flags & 0x800u) != 0) {
            const auto selected = *reinterpret_cast<volatile std::uint16_t*>(game_server_session_00bebd38 + 0x116);
            const auto word = server_packet_field<std::uint32_t>(packet, 2);
            server_packet_field<std::uint16_t>(packet, 2) ^= static_cast<std::uint16_t>(((selected << 4) ^ word) & 0xFF0u);
        }
        auto header = server_packet_field<std::uint16_t>(packet, 0);
        server_packet_field<std::uint8_t>(packet, 3) &= 0xF;
        header &= 0xFF;
        const auto server_mode = game_server_mode_00544bb0();
        const auto low = server_packet_field<std::uint8_t>(packet, 2);
        header &= 0xFF3F;
        server_packet_field<std::uint16_t>(packet, 0) = header;
        server_packet_field<std::uint16_t>(packet, 2) ^= static_cast<std::uint16_t>((server_mode ^ low) & 0xFu);
        server_packet_field<std::uint32_t>(packet, 4) = 0;
        const auto output_index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
        server_record_field<std::uint32_t>(output_index, -0x18F) = 0;
        server_record_field<std::uint32_t>(output_index, -0x18B) = 0;
    }
    server_packet_field<std::uint32_t>(packet, 8) = game_server_sequence_00544be0();
    network::enqueue_context_packets_005c2ec0(context, 1, packet);
}

// NR2003.exe 00545090, 350 bytes. The two time calls keep their separate FLOAT and DOUBLE stores.
void __cdecl prepare_server_phase_three_packet_00545090(std::uint8_t* context) {
    if (network::context_send_available_005c2e40(context) <= 0) return;
    std::uint8_t packet[16];
    network::set_packet_count_005c3670(packet, 5);
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    auto* model = server_record_field<std::uint8_t*>(index, 0);
    if (model == nullptr) {
        server_packet_field<std::uint16_t>(packet, 2) &= 0xF;
        server_packet_field<std::uint8_t>(packet, 1) &= 0;
        const auto session_mode = game_server_session_mode_005099a0();
        const auto low = server_packet_field<std::uint8_t>(packet, 2);
        server_packet_field<std::uint8_t>(packet, 0) &= 0x3F;
        server_packet_field<std::uint32_t>(packet, 4) = 0;
        server_packet_field<std::uint16_t>(packet, 2) ^= static_cast<std::uint16_t>((session_mode ^ low) & 0xFu);
        const auto output_index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
        server_record_field<std::uint32_t>(output_index, -0x18F) = 0;
        server_record_field<std::uint32_t>(output_index, -0x18B) = 0;
    } else {
        const auto model_index = *reinterpret_cast<volatile std::int32_t*>(model + 0x122E);
        const auto session = game_server_session_index_00509990();
        auto word = server_packet_field<std::uint32_t>(packet, 2);
        server_packet_field<std::uint16_t>(packet, 2) = static_cast<std::uint16_t>((word & 0xFFFFF00Fu) ^ ((session & 0xFFu) << 4));
        const auto mode = static_cast<std::uint32_t>(game_server_model_mode_00509b60(model_index));
        word = server_packet_field<std::uint32_t>(packet, 2);
        server_packet_field<std::uint16_t>(packet, 2) = static_cast<std::uint16_t>((word & 0xFFFu) ^ (mode << 12));
        const auto race_mode = static_cast<std::uint32_t>(nr::physics::race_mode_005099b0());
        const auto low = server_packet_field<std::uint8_t>(packet, 0);
        server_packet_field<std::uint16_t>(packet, 0) = static_cast<std::uint16_t>(((race_mode & 0xFFu) << 8) ^ low);
        const auto session_mode = game_server_session_mode_005099a0();
        const auto nibble = server_packet_field<std::uint8_t>(packet, 2);
        server_packet_field<std::uint8_t>(packet, 0) &= 0x3F;
        server_packet_field<std::uint16_t>(packet, 2) ^= static_cast<std::uint16_t>((session_mode ^ nibble) & 0xFu);
        auto* time_output = packet + 4;
        double saved;
        __asm {
            call model_time_00509a20
            mov eax, time_output
            fstp dword ptr [eax]
            call model_time_00509a20
            fstp qword ptr saved
        }
        const auto output_index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
        auto* previous = &server_record_field<double>(output_index, -0x18F);
        __asm {
            fld qword ptr saved
            mov eax, previous
            fstp qword ptr [eax]
        }
    }
    server_packet_field<std::uint32_t>(packet, 8) = game_server_sequence_00544be0();
    network::enqueue_context_packets_005c2ec0(context, 1, packet);
}
}
