#include "game_server_receive.h"
#include "crt_formatted_output.h"
#include "../network/socket_startup.h"

namespace nr2003::core {
char server_message_format_0074c874[7] = "%%.%dS";

// NR2003.exe 00625CF0, 60 bytes. Only AL is defined by the native return.
std::uint8_t __cdecl take_server_phase_messages_00625cf0(std::uint8_t** output) {
    if (*reinterpret_cast<volatile std::uint8_t*>(server_messages_enabled_00f9cd85) != 0
        && *reinterpret_cast<volatile std::uint32_t*>(server_messages_blocked_00f95238) == 0
        && *reinterpret_cast<volatile std::uint8_t*>(server_messages_pending_00f96ea8) != 0) {
        *reinterpret_cast<volatile std::uint8_t*>(server_messages_pending_00f96ea8) = 0;
        *output = server_phase_messages_00f96ea9;
        return 1;
    }
    *output = nullptr;
    return 0;
}

// NR2003.exe 005463B0, 293 bytes. Each message goes to its first matching context only.
void __cdecl prepare_server_phase_messages_005463b0() {
    std::uint8_t* messages = nullptr;
    if (take_server_phase_messages_00625cf0(&messages) == 0) return;
    if (server_packet_field<std::int32_t>(messages, 0) <= 0) return;
    std::uint32_t offset = 0;
    std::int32_t entry = 0;
    do {
        std::uint8_t* context = nullptr;
        while (network::next_state_context_005c2db0(&context)) {
            auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
            if (server_record_field<std::uint8_t*>(index, 0) == nullptr) continue;
            index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
            auto* model = server_record_field<std::uint8_t*>(index, 0);
            const auto model_id = server_packet_field<std::uint32_t>(model, 0x11EE);
            if (model_id != server_packet_field<std::uint32_t>(messages, offset + 4)) continue;
            char format[32];
            struct { std::uint32_t type; char text[80]; } packet;
            format_006c4f81(format, server_message_format_0074c874, 0x4F);
            format_006c4f81(packet.text, format, messages + offset + 8);
            packet.type = 1;
            const char* text = packet.text;
            std::uint32_t remaining;
            __asm {
                mov edi, text
                or ecx, -1
                xor eax, eax
                repne scasb
                mov remaining, ecx
            }
            network::submit_context_transfer_005c38b0(context, 0x41, ~remaining + 4u, &packet);
            break;
        }
        ++entry;
        offset += 0xA4;
    } while (entry < server_packet_field<std::int32_t>(messages, 0));
}
}
