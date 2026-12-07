#include "../platform/msvc_alias.h"
#include "game_server_phase_service.h"
#include "task_thread.h"
#include "../network/session_contexts.h"
#include "../network/socket_service.h"
#include "../physics/model_damage_totals.h"

namespace nr2003::core {
namespace {
template<class T> T volatile& field(std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(server_phase_service_00e0bef0) + offset);
}
std::uint32_t packet_size(const char* text) {
    auto cursor = reinterpret_cast<std::uintptr_t>(text);
    std::uint32_t remaining = 0xFFFFFFFFu;
    while (remaining != 0) {
        --remaining;
        if (*reinterpret_cast<volatile const char*>(cursor++) == 0) break;
    }
    return ~remaining + 4u;
}
}

// NR2003.exe 005A85C0, 262 bytes. The poll method supplies the actual local error DWORD.
void __cdecl update_server_phase_service_005a85c0() {
    auto* receiver = field<void*>(0);
    if (receiver == nullptr) return;
    auto* table = *reinterpret_cast<void** volatile*>(receiver);
    using Poll = std::uint8_t (__fastcall*)(void*, void*, std::int32_t*);
    std::int32_t error;
    if (!reinterpret_cast<Poll>(static_cast<void* volatile*>(table)[2])(receiver, nullptr, &error)) {
        close_server_phase_service_005a8520(error);
        return;
    }
    if (network::interrupt_count_005f7cd0() > field<std::int32_t>(4)) {
        for (std::int32_t model = 0; model != 48; ++model) {
            const auto offset = static_cast<std::uint32_t>(model) * 10u;
            if (field<std::uint8_t>(0x1C + offset) != 0 && field<std::uint32_t>(0x1E + offset) == 0)
                record_server_response_005a8480(model, 2);
            if (field<void*>(0) == nullptr) return;
        }
        close_server_phase_service_005a8520(0);
        return;
    }
    for (std::int32_t model = 0; model != 48; ++model) {
        const auto offset = static_cast<std::uint32_t>(model) * 10u;
        if (field<std::uint8_t>(0x1C + offset) == 0) continue;
        if (field<std::uint32_t>(0x1E + offset) == 0 && !eligible_server_response_005a8420(model))
            record_server_response_005a8480(model, 2);
        if (field<std::uint8_t>(0x1C + offset) != 0 && field<std::uint8_t>(0x1D + offset) != 0) {
            auto* packet = server_phase_service_00e0bef0 + 0x1FC;
            const auto size = packet_size(reinterpret_cast<const char*>(packet + 4));
            const auto address = reinterpret_cast<std::uintptr_t>(nr::physics::model_records_00acca30)
                + static_cast<std::uint32_t>(model) * 0x2214u + 0x138Fu;
            auto* context = *reinterpret_cast<std::uint8_t* volatile*>(address);
            if (network::submit_context_transfer_005c38b0(context, 0x41, size, packet) != 0)
                field<std::uint8_t>(0x1D + offset) = 0;
        }
    }
}

// NR2003.exe 005A86D0, 133 bytes. Native text occupies eighty bytes after its DWORD header.
void __cdecl broadcast_server_phase_text_005a86d0(const char* text) {
    struct Packet { std::uint32_t type; char text[80]; } packet;
    NR_ASSERT_LAYOUT_32((sizeof(Packet) == 84), "");
    packet.type = 1;
    copy_n_006c4b00(packet.text, text, 80);
    packet.text[79] = 0;
    std::uint8_t* context = nullptr;
    while (network::next_state_context_005c2db0(&context)) {
        if (network::context_state_005c2d40(context) == 2) {
            auto* target = *static_cast<std::uint8_t* volatile*>(&context);
            const auto size = packet_size(packet.text);
            network::submit_context_transfer_005c38b0(target, 0x41, size, &packet);
        }
    }
}

// NR2003.exe 005A8760, 43 bytes. Preserve the actual formatter and subsequent broadcast.
void __cdecl report_server_phase_code_005a8760(std::int32_t code) {
    if (code == 0) return;
    char text[80];
    network::format_network_message_00619640(text, 80, code, nullptr);
    broadcast_server_phase_text_005a86d0(text);
}

}
