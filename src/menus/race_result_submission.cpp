#include "race_result_submission.h"
#include "../core/game_server.h"
#include "../core/game_server_receive.h"
#include "../runtime/rts.h"
#include <cstring>

namespace nr2003::menus {

// Main 0061CE50, 18 bytes.
std::uint32_t __cdecl write_race_result_report_0061ce50(const char* text) {
    auto* queue = reinterpret_cast<messageQueue*>(race_result_queue_00f78594);
    return queue->write(1u, text) ? 1u : 0u;
}

// Main 00625C80, 100 bytes.
void __cdecl submit_race_result_packet_00625c80(const void* source) {
    if (!core::game_server_view_active_0061f420()) return;
    const auto state = *reinterpret_cast<volatile std::uint32_t*>(core::server_messages_blocked_00f95238);
    if (state == 0) {
        std::memcpy(race_result_packet_00f95254, source, 0xd5u * sizeof(std::uint32_t));
        *reinterpret_cast<volatile std::uint32_t*>(core::server_messages_blocked_00f95238) = 1;
        *reinterpret_cast<volatile std::uint32_t*>(race_result_progress_00f95240) = 0;
        *reinterpret_cast<volatile std::uint32_t*>(race_result_result_00f95248) = 0;
        *reinterpret_cast<volatile std::uint8_t*>(core::server_messages_pending_00f96ea8) = 0;
        return;
    }
    if (*reinterpret_cast<volatile std::uint32_t*>(core::server_messages_blocked_00f95238) == 7) return;
    *reinterpret_cast<volatile std::uint32_t*>(core::server_messages_blocked_00f95238) = 7;
    write_race_result_report_0061ce50(race_result_busy_00756c68);
}

}
