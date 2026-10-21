#include "recording_events.h"
#include "socket_service.h"
#include "physics/pit_lane_query.h"

namespace nr2003::network {
bool __cdecl controller_event_playback_005056a0() {
    return recording_word(recording_playback_mode_00b715c4) == 2;
}

std::uint32_t __cdecl controller_event_alignment_005ad630(std::uint32_t address) {
    const auto remainder = address & 3u;
    return remainder == 0 ? 0 : 4u - remainder;
}

std::int32_t __cdecl controller_event_space_00501cf0() {
    const auto cursor = recording_word(recording_cursor_00b8e596);
    const auto scratch = reinterpret_cast<std::uintptr_t>(recording_scratch_00b715d0);
    const auto limit = scratch + 0x800u;
    if (cursor >= scratch && cursor < limit) return static_cast<std::int32_t>(limit - cursor);
    return static_cast<std::int32_t>(recording_word(recording_capacity_00b70db4) - cursor +
        *static_cast<volatile std::uint32_t*>(&nr::physics::default_model_word_00b70db0));
}

void* __cdecl allocate_controller_event_00501b80(std::uint32_t size) {
    if (recording_word(recording_stage_00b8e58a) == 0 || static_cast<std::int32_t>(size) <= 0) return nullptr;
    if (controller_event_space_00501cf0() < static_cast<std::int32_t>(size)) {
        if (controller_event_playback_005056a0()) return nullptr;
        wrap_controller_events_00501d20();
    }
    const auto start = recording_word(recording_cursor_00b8e596);
    const auto end = start + (size & 0xffffu);
    const auto stage = recording_word(recording_stage_00b8e58a);
    if (stage == 3) {
        recording_half(recording_word(recording_event_header_00b8e592) + 2u) += static_cast<std::uint16_t>(size);
    }
    if (stage == 2 || stage == 3) {
        recording_half(recording_word(recording_header_00b8e58e)) += static_cast<std::uint16_t>(size);
    }
    auto oldest = recording_word(recording_oldest_00b70dbc);
    while (start <= oldest && oldest < end) {
        if (static_cast<std::int32_t>(*static_cast<volatile std::uint32_t*>(&nr::physics::default_model_enabled_00b8e59a)) > 0 &&
            recording_word(recording_playback_cursor_00b8e59e) == oldest) {
            advance_controller_playback_00503480(1);
            const auto rate = static_cast<std::uint32_t>(task_rate_005f7c50());
            recording_word(recording_countdown_00b8e5a6) = rate * 2u;
            oldest = recording_word(recording_oldest_00b70dbc);
        }
        const auto marker = recording_word(recording_marker_cursor_00b8e5b5);
        if (marker == oldest) {
            recording_byte(reinterpret_cast<std::uintptr_t>(recording_marker_skipped_00b8e5b4)) = 1;
            recording_word(recording_marker_cursor_00b8e5b5) = next_controller_record_00501ea0(marker);
            oldest = recording_word(recording_oldest_00b70dbc);
        }
        const auto observer = recording_word(recording_observer_00b8e91d);
        if (observer != 0 && recording_word(reinterpret_cast<void*>(observer + 8u)) == oldest) {
            auto* table = *reinterpret_cast<void** volatile*>(observer);
            const auto target = reinterpret_cast<void* volatile*>(table)[2];
            reinterpret_cast<void (__thiscall*)(void*)>(target)(reinterpret_cast<void*>(observer));
            oldest = recording_word(recording_oldest_00b70dbc);
        }
        const auto next = next_controller_record_00501ea0(oldest);
        const auto count = recording_word(recording_record_count_00b8e586);
        recording_word(recording_oldest_00b70dbc) = next;
        const auto remaining = recording_word(recording_playback_remaining_00b8e5a2);
        recording_word(recording_record_count_00b8e586) = count - 1u;
        if (static_cast<std::int32_t>(remaining) > 0)
            recording_word(recording_playback_remaining_00b8e5a2) = remaining - 1u;
        const auto current_observer = recording_word(recording_observer_00b8e91d);
        if (current_observer != 0) --recording_word(reinterpret_cast<void*>(current_observer + 0xcu));
        recording_half(recording_word(recording_oldest_00b70dbc) + 2u) = 0;
        oldest = recording_word(recording_oldest_00b70dbc);
    }
    const auto previous_end = *static_cast<volatile std::uint32_t*>(&recording_end_address_00b70db8);
    recording_word(recording_cursor_00b8e596) = end;
    if (end > previous_end && !controller_event_playback_005056a0())
        *static_cast<volatile std::uint32_t*>(&recording_end_address_00b70db8) = recording_word(recording_cursor_00b8e596);
    return reinterpret_cast<void*>(start);
}
}
