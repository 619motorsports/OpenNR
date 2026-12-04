#include "session_results_table.h"
#include "session_transfer_external.h"
#include "session_transfer_match.h"
#include "communication.h"
#include "core/game_server_phases.h"
#include "physics/model_damage_totals.h"
#include "physics/model_wear.h"
#include <cstring>

namespace nr2003::network {
// Main 0053B040.
void __thiscall SessionResultTransport::update_0053b040() {
    auto* const self = reinterpret_cast<std::uint8_t*>(this);
    const auto model_time = reinterpret_cast<double (__cdecl*)()>(&nr::physics::model_time_00509a20);
    *reinterpret_cast<double*>(self + 0x1cu) =
        model_time() + *reinterpret_cast<const double*>(self + 0x14u);

    auto* const records_base = reinterpret_cast<std::uint8_t*>(nr::physics::model_records_00acca30);
    auto* const records_end = records_base + 0x6774fu;
    auto* recipient_flag_top = self + 0x293f6u;
    for (auto* entry = records_base + 0x138fu; entry < records_end; entry += 0x2214u, ++recipient_flag_top) {
        auto* const context = *reinterpret_cast<std::uint8_t* const*>(entry);
        if (context == nullptr || *(entry - 0xdf5u) == 0 ||
            core::game_server_record_state_00544d20(context) != 3) {
            continue;
        }
        auto* sent_flag = recipient_flag_top;
        auto* row_source = self + 0x106cu;
        for (std::int32_t session = 8; session >= 0; --session, row_source -= 0x208u, sent_flag -= 0x30u) {
            if (self[0x1274u + static_cast<std::uint32_t>(session)] == 0 || *sent_flag != 0) {
                continue;
            }
            if (static_cast<std::uint8_t>(matching_context_transfer_005c37f0(context, 0xc0u, nullptr)) != 0) {
                continue;
            }
            const auto slot = static_cast<std::uint32_t>(context_index_005c2e10(context));
            auto* const destination = self + 0x1287u + slot * 0x208u;
            std::memcpy(destination, row_source, 0x208u);
            if (submit_external_transfer_005c3760(context, 0xc0u, 0x208u, destination, 0u) != 0) {
                *sent_flag = 1;
            }
        }
    }

    using PhaseQuery = std::uint32_t (__thiscall*)(void*);
    const auto vtable = *reinterpret_cast<void** const*>(self);
    const auto phase = reinterpret_cast<PhaseQuery>(vtable[0x3cu / 4u])(this);
    if (phase != 7u || self[0x127du] == 0) {
        return;
    }

    std::uint32_t recipient = 0;
    for (auto* entry = records_base + 0x138fu; entry < records_end; entry += 0x2214u, ++recipient) {
        auto* const context = *reinterpret_cast<std::uint8_t* const*>(entry);
        if (context == nullptr || *(entry - 0xdf5u) == 0 ||
            core::game_server_record_state_00544d20(context) != 3) {
            continue;
        }
        if (self[0x29426u + recipient] != 0) {
            continue;
        }
        if (static_cast<std::uint8_t>(matching_context_transfer_005c37f0(context, 0xc1u, nullptr)) != 0) {
            continue;
        }
        const auto slot = static_cast<std::uint32_t>(context_index_005c2e10(context));
        auto* const packet = session_completion_packet_00535840();
        auto* const destination = self + 0x6be7u + slot * 0x370u;
        const auto copy_length = *reinterpret_cast<const std::uint16_t*>(packet + 3u);
        std::memcpy(destination, packet, copy_length);
        const auto send_length = *reinterpret_cast<const volatile std::uint16_t*>(packet + 3u);
        if (submit_external_transfer_005c3760(context, 0xc1u, send_length, destination, 0u) != 0) {
            self[0x29426u + recipient] = 1;
        }
    }
}

// Main 00535840.
std::uint8_t* __cdecl session_completion_packet_00535840() {
    return session_completion_packet_00bdb270;
}

}
