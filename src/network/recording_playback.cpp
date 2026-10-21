#include "recording_playback.h"
#include "socket_service.h"
#include "physics/pit_lane_query.h"
#include "physics/track_coordinates.h"
#include <cstring>

namespace nr2003::network {
bool __cdecl advance_controller_playback_00503480(std::int32_t volatile direction) {
    auto current = recording_word(recording_playback_cursor_00b8e59e);
    std::int32_t selected_direction;
    for (;;) {
        selected_direction = direction;
        if (selected_direction > 0) {
            const auto next = next_controller_record_00501ea0(current);
            if (next == 0) return false;
            const auto old = recording_word(recording_playback_cursor_00b8e59e);
            if ((recording_byte(old + 6u) & 1u) != 0) {
                reset_recorded_state_005020e0(1);
                const auto fresh = recording_word(recording_playback_cursor_00b8e59e);
                const auto linked = (recording_byte(fresh + 6u) & 4u) == 0;
                auto* transition = recording_transition_00503470();
                const auto state = recording_word(reinterpret_cast<std::uint8_t*>(transition) + 4u);
                transition->set_linked_00568d10(state, linked, 0.1f);
            }
            recording_word(recording_playback_remaining_00b8e5a2) = recording_word(recording_playback_remaining_00b8e5a2) + 1u;
            current = next;
            recording_word(recording_playback_cursor_00b8e59e) = current;
        } else if (selected_direction < 0) {
            const auto previous = previous_record_00501ee0(current);
            if (previous == 0) return false;
            if ((recording_byte(previous + 6u) & 1u) != 0) {
                reset_recorded_state_005020e0(1);
                const auto linked = (recording_byte(previous + 6u) & 4u) == 0;
                auto* transition = recording_transition_00503470();
                const auto state = recording_word(reinterpret_cast<std::uint8_t*>(transition) + 4u);
                transition->set_linked_00568d10(state, linked, 0.1f);
            }
            recording_word(recording_playback_remaining_00b8e5a2) = recording_word(recording_playback_remaining_00b8e5a2) - 1u;
            current = previous;
            recording_word(recording_playback_cursor_00b8e59e) = current;
        }
        if (selected_direction == 0) break;
        if (current == 0) return false;
        if ((recording_byte(current + 6u) & 2u) == 0) break;
    }
    if (current == 0) return false;

    float time;
    const auto speed = recording_word(recording_speed_00b8e5aa);
    if (speed == 0) {
        const auto numerator = direction;
        float rounded;
        __asm {
            fild numerator
            fstp rounded
        }
        const auto rate = task_rate_005f7c50();
        __asm {
            fild rate
            fdivr rounded
            fstp time
        }
    } else {
        const auto reciprocal = recording_byte(reinterpret_cast<std::uintptr_t>(recording_reciprocal_00b8e5ae));
        using nr::physics::track_one_006e97d8;
        __asm {
            fild dword ptr [recording_speed_00b8e5aa]
        }
        if (reciprocal != 0) {
            __asm fdivr track_one_006e97d8
        }
        __asm fstp time
    }
    std::uint32_t time_bits;
    std::memcpy(&time_bits, &time, sizeof(time_bits));
    begin_recorded_step_005ab450(time_bits);
    current = recording_word(recording_playback_cursor_00b8e59e);
    const auto tick = recording_half(current + 4u) & 0x3ffu;
    auto remaining = static_cast<std::uint32_t>(recording_half(current)) - 8u;
    auto event = current + 8u;
    set_recorded_tick_005aa680(tick);
    const bool had_events = static_cast<std::int32_t>(remaining) > 0;
    while (static_cast<std::int32_t>(remaining) > 0) {
        if (event == recording_word(&recording_end_address_00b70db8))
            event = recording_word(&nr::physics::default_model_word_00b70db0);
        const auto kind = recording_half(event);
        if (has_recorded_handler_005ab230(kind)) {
            const auto length = static_cast<std::uint32_t>(recording_half(event + 2u)) - 4u;
            const auto current_kind = recording_half(event);
            const auto handler = recorded_handler_005ab350(current_kind);
            handler(current_kind, length, reinterpret_cast<void*>(event + 4u), time_bits);
        }
        const auto size_address = event + 2u;
        const auto padding = controller_event_alignment_005ad630(event + recording_half(size_address));
        const auto removed = static_cast<std::uint32_t>(recording_half(size_address)) + padding;
        const auto advanced = static_cast<std::uint32_t>(recording_half(size_address)) + padding;
        remaining -= removed;
        event += advanced;
    }
    if (had_events) selected_direction = direction;
    end_recorded_step_005ab480(time_bits);
    update_recorded_models_00503700(selected_direction);
    update_recording_deadline_005036a0();
    return true;
}
}
