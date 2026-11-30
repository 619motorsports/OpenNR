#include "game_server_model_updates.h"
#include <intrin.h>

namespace nr2003::core {
const std::uint32_t server_damage_event_limit_006f5838 = 0xbe4ccccdu;

static bool damage_event_above_limit(std::uint8_t* event) {
    std::uint16_t status;
    __asm {
        mov eax, event
        fld dword ptr [eax + 024h]
        fcomp dword ptr [server_damage_event_limit_006f5838]
        fnstsw status
    }
    return (status & 0x4100) == 0;
}

// NR2003.exe 005490F0, 409 bytes.
void __cdecl update_session_model_packets_005490f0() {
    auto* event = *reinterpret_cast<std::uint8_t* volatile*>(server_damage_events_00bf39f0);
    while (event != nullptr) {
        auto* source = server_packet_field<std::uint8_t*>(event, 0);
        auto* owner = server_packet_field<std::uint8_t*>(source, 4);
        if (owner != nullptr) {
            const auto index = server_packet_field<std::uint32_t>(owner, 0x1A4);
            auto* model = nr::physics::get_model_record_004f5970(index);
            if (server_packet_field<std::uint8_t>(model, 0x59B) != 0) {
                auto* snapshot = nr::physics::snapshot_model_damage_00567630(index);
                const auto other = server_packet_field<std::uint32_t>(event, 0x54);
                std::uint32_t output = 0;
                std::uint8_t flag = 0;
                if (other == 0 && server_packet_field<std::uint32_t>(event, 8) == 0x11 && damage_event_above_limit(event)) {
                    auto& bits = server_packet_field<std::uint32_t>(model, 0x1D9B);
                    bits = bits | 1u;
                }
                if (update_session_damage_00549290(index, snapshot, event, &output, &flag)) {
                    auto* damage = nr::physics::get_model_damage_00567610(index);
                    nr::physics::apply_damage_conditions_0052e270(model, nullptr, reinterpret_cast<std::uintptr_t>(damage), snapshot);
                    nr::physics::restore_model_damage_00567660(index);
                }
            }
        }
        owner = server_packet_field<std::uint8_t*>(event, 0x54);
        if (owner != nullptr) {
            const auto index = server_packet_field<std::uint32_t>(owner, 0x1A4);
            auto* model = nr::physics::get_model_record_004f5970(index);
            if (server_packet_field<std::uint8_t>(model, 0x59B) != 0) {
                auto* snapshot = nr::physics::snapshot_model_damage_00567630(index);
                std::uint32_t output = 0;
                std::uint8_t flag = 0;
                if (update_session_damage_00549290(index, snapshot, event, &output, &flag)) {
                    auto* damage = nr::physics::get_model_damage_00567610(index);
                    nr::physics::apply_damage_conditions_0052e270(model, nullptr, reinterpret_cast<std::uintptr_t>(damage), snapshot);
                    nr::physics::restore_model_damage_00567660(index);
                }
            }
        }
        event = server_packet_field<std::uint8_t*>(event, 0x5C);
    }
    if (game_server_phase_00544e60() != 2 || game_server_phase_count_00544e90() != 2) return;
    auto* current = *reinterpret_cast<std::uint8_t* volatile*>(server_damage_events_00bf39f0);
    if (current != nullptr) {
        auto* free = *reinterpret_cast<std::uint8_t* volatile*>(server_damage_free_00bf09c0);
        do {
            const auto next = server_packet_field<std::uint8_t*>(current, 0x5C);
            *reinterpret_cast<std::uint8_t* volatile*>(server_damage_events_00bf39f0) = next;
            server_packet_field<std::uint8_t*>(current, 0) = free;
            free = current;
            current = *reinterpret_cast<std::uint8_t* volatile*>(server_damage_events_00bf39f0);
            *reinterpret_cast<std::uint8_t* volatile*>(server_damage_free_00bf09c0) = free;
        } while (current != nullptr);
    }
    *reinterpret_cast<volatile std::uint32_t*>(server_damage_event_count_00bf39e8) = 0;
    __stosd(reinterpret_cast<unsigned long*>(server_damage_event_slots_00bf0940), 0, 32);
    *reinterpret_cast<volatile std::uint32_t*>(server_damage_event_cursor_00bf39ec) = 0;
}
}
