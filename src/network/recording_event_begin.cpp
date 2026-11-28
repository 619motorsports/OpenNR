#include "recording_events.h"
#include "communication.h"
#include "recording_playback.h"
#include "recording_handler_startup.h"
#include "recording_lifecycle.h"
#include "core/game_background.h"
#include "core/game_server_session_transition.h"
#include "core/task_scheduler.h"
#include "physics/pit_lane_query.h"

namespace nr2003::network {
// Main 00501480..00501499, 26 bytes. Retained callers consume the low return byte.
__declspec(noinline) std::uint8_t __cdecl recording_active_00501480() {
    if (*static_cast<volatile std::uint8_t*>(&nr::physics::default_model_ready_00b8f15c) == 0) return 0;
    return recording_word(recording_stage_00b8e58a) != 0;
}

// Main 00504F30..00504F3F, 16 bytes. Dispatch through the captured observer.
__declspec(noinline) void __cdecl notify_recording_observer_00504f30() {
    const auto observer = recording_word(recording_observer_00b8e91d);
    if (observer == 0) return;
    const auto table = recording_word(reinterpret_cast<void*>(observer));
    const auto callback = recording_word(reinterpret_cast<void*>(table + 8u));
    reinterpret_cast<void (__thiscall*)(void*)>(callback)(reinterpret_cast<void*>(observer));
}

// Main 00502B50..00502C10. The mode argument is not read.
__declspec(noinline) void __cdecl set_recording_mode_00502b50(std::uint32_t) {
    notify_recording_observer_00504f30();
    auto& playback_active = recording_word(&nr::physics::default_model_enabled_00b8e59a);
    if (playback_active == 1) {
        playback_active = 0;
        reset_recorded_state_005020e0(2);

        auto* replay = reinterpret_cast<const std::uint8_t*>(recording_transition_00503470());
        recording_word(recording_model_pending_00b8e915) = recording_word(replay + 4);
        replay = reinterpret_cast<const std::uint8_t*>(recording_transition_00503470());
        const auto model = recording_word(replay + 0xc);
        recording_word(recording_selected_model_00b8e919) =
            model ? recording_word(reinterpret_cast<const void*>(model + 0x5b2u)) : 0xffffffffu;
        recording_transition_00503470()->set_linked_00568d10(0, 0, 0.0f);

        recording_word(recording_marker_cursor_00b8e5b5) = 0;
        *static_cast<volatile std::uint8_t*>(recording_marker_skipped_00b8e5b4) = 0;
        const auto phase = core::game_background_phase_0055a5a0();
        if ((phase == 4 || phase == 5) &&
            recording_word(reinterpret_cast<const std::uint8_t*>(default_session_transition_0055a610()) + 4) == 0) {
            const auto index = recording_word(recording_selected_model_00b8e919);
            auto* link = static_cast<std::int32_t>(index) < 0 ? nullptr : core::server_model_interface_00562f70(index);
            const auto state = recording_word(recording_model_pending_00b8e915);
            default_session_transition_0055a610()->set_00568e20(state, 0, 0.0f, link);
        }
    }
    recording_word(recording_playback_cursor_00b8e59e) = 0;
}

// Main 005014A0..00501570, 209 bytes. Read each range again after the preceding provider.
// Exact native bytes: .local/network/recording-lifecycle-source-v1/native.json.
__declspec(noinline) std::uint32_t __cdecl reset_recording_005014a0() {
    notify_recording_observer_00504f30();
    *static_cast<volatile std::uint8_t*>(recording_worker_enabled_00b71de8) = 0;
    while (*static_cast<volatile std::uint8_t*>(recording_worker_busy_00b71de9) != 0)
        core::background_sleep_005f7f90();
    prepare_recording_reset_00505700();
    const auto range_end = recording_word(&recording_end_address_00b70db8);
    const auto range_begin = recording_word(&nr::physics::default_model_word_00b70db0);
    remove_recording_range_00507ae0(range_begin, range_end);
    const auto event_end = recording_word(&recording_end_address_00b70db8);
    const auto event_begin = recording_word(&nr::physics::default_model_word_00b70db0);
    remove_recording_events_005084f0(event_begin, event_end);
    finish_recording_reset_00508750();
    *static_cast<volatile std::uint8_t*>(recording_reset_pending_00b71de6) = 1;
    if (static_cast<std::uint8_t>(nr::physics::check_default_model_00502460()) != 0)
        set_recording_mode_00502b50(1);
    if (recording_active_00501480() != 0) stop_recording_00501b30();
    const auto begin = recording_word(&nr::physics::default_model_word_00b70db0);
    recording_word(recording_oldest_00b70dbc) = 0;
    recording_word(recording_record_count_00b8e586) = 0;
    recording_word(recording_header_00b8e58e) = 0;
    recording_word(recording_event_header_00b8e592) = 0;
    recording_word(recording_playback_cursor_00b8e59e) = 0;
    recording_word(recording_playback_remaining_00b8e5a2) = 0;
    *static_cast<volatile std::uint8_t*>(recording_marker_skipped_00b8e5b4) = 0;
    recording_word(recording_marker_cursor_00b8e5b5) = 0;
    recording_word(recording_wrapped_00b8e5b9) = 0;
    recording_word(recording_observer_00b8e91d) = 0;
    recording_word(&recording_end_address_00b70db8) = begin;
    recording_word(recording_cursor_00b8e596) = begin;
    *static_cast<volatile std::uint8_t*>(recording_worker_enabled_00b71de8) = 1;
    return begin;
}

// Main 00501B00..00501B2D, 46 bytes. Sample count after the optional commit.
__declspec(noinline) void __cdecl finish_controller_record_00501b00() {
    const auto stage = recording_word(recording_stage_00b8e58a);
    if (stage == 0) return;
    if (stage == 3) commit_controller_event_00501a40();
    const auto count = recording_word(recording_record_count_00b8e586);
    recording_word(recording_stage_00b8e58a) = 1;
    recording_word(recording_record_count_00b8e586) = count + 1u;
    begin_recorded_records_005ab3c0();
}

// Main 00501B30..00501B77, 72 bytes. Reload stage only after the stage-three commit.
__declspec(noinline) void __cdecl stop_recording_00501b30() {
    if (*static_cast<volatile std::uint8_t*>(&nr::physics::default_model_ready_00b8f15c) == 0) return;
    auto stage = recording_word(recording_stage_00b8e58a);
    if (stage == 0) return;
    if (stage == 3) {
        commit_controller_event_00501a40();
        stage = recording_word(recording_stage_00b8e58a);
    }
    if (stage == 2) finish_controller_record_00501b00();
    const auto header = recording_word(recording_header_00b8e58e);
    if (header != 0) recording_byte(header + 6u) |= 1;
    recording_word(recording_stage_00b8e58a) = 0;
    end_recorded_records_005ab3f0();
}

// Main 00501770..00501788.
void __cdecl enable_recording_00501770() {
    if (!recording_word(recording_cursor_00b8e596)) return;
    recording_word(recording_stage_00b8e58a) = 1;
    dispatch_recorded_column_zero_005ab360();
}

// Main 00501790..00501846.
void __cdecl begin_controller_record_00501790() {
    if (!recording_word(recording_stage_00b8e58a)) return;
    auto& header = recording_word(recording_header_00b8e58e);
    const auto previous = header;
    header = reinterpret_cast<std::uintptr_t>(allocate_controller_event_00501b80(8));
    const auto stamp = static_cast<std::uint32_t>(background_count_005f7cb0()) & 0x3ffu;
    auto& packed_stamp = recording_half(header + 4);
    packed_stamp = static_cast<std::uint16_t>((packed_stamp & 0xfc00u) | stamp);
    recording_half(header + 6) = 0;
    recording_byte(header + 5) &= 3;
    recording_half(header) = 8;
    auto& previous_size = recording_half(header + 2);
    previous_size = previous ? recording_half(previous) : 0;
    auto& oldest = recording_word(recording_oldest_00b70dbc);
    const auto had_oldest = oldest;
    recording_word(recording_event_header_00b8e592) = 0;
    recording_word(recording_stage_00b8e58a) = 2;
    if (!had_oldest) oldest = header;
    dispatch_recorded_column_one_005ab390();
}

// Main 005019E0..00501A18.
void __cdecl append_controller_event_005019e0(std::int32_t size, const void* data) {
    if (!recording_word(recording_stage_00b8e58a) || size <= 0) return;
    if (auto* destination = allocate_controller_event_00501b80(static_cast<std::uint32_t>(size)))
        copy_recording_bytes(destination, data, static_cast<std::uint32_t>(size));
}

void __cdecl begin_controller_event_00501870(std::uint16_t type) {
    if (recording_word(recording_stage_00b8e58a) != 0 && !controller_event_playback_005056a0()) {
        auto* allocated = allocate_controller_event_00501b80(4);
        recording_word(recording_event_header_00b8e592) = reinterpret_cast<std::uintptr_t>(allocated);
        if (allocated == nullptr) return;
        const auto current_type = *static_cast<volatile std::uint16_t*>(&type);
        recording_half(reinterpret_cast<std::uintptr_t>(allocated)) = current_type;
        recording_half(recording_word(recording_event_header_00b8e592) + 2u) = 4;
        recording_word(recording_stage_00b8e58a) = 3;
        return;
    }
    if (!controller_event_playback_005056a0()) return;
    const auto saved_header = recording_word(recording_header_00b8e58e);
    const auto saved_cursor = recording_word(recording_cursor_00b8e596);
    recording_word(recording_saved_header_00b715c8) = saved_header;
    recording_word(recording_saved_cursor_00b715cc) = saved_cursor;
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_scratch_00b715d0) + 0x800u) = 0;
    const auto padding = controller_event_alignment_005ad630(reinterpret_cast<std::uintptr_t>(recording_scratch_00b715d0));
    const auto playback = recording_word(recording_playback_cursor_00b8e59e);
    const auto temporary = reinterpret_cast<std::uintptr_t>(recording_scratch_00b715d0) + padding;
    recording_word(recording_header_00b8e58e) = temporary;
    const auto old_bits = recording_half(temporary + 4u);
    const auto source_bits = recording_half(playback + 4u);
    recording_half(temporary + 4u) = static_cast<std::uint16_t>(old_bits ^ ((source_bits ^ old_bits) & 0x3ffu));
    recording_half(recording_word(recording_header_00b8e58e) + 6u) = 0xc;
    recording_byte(recording_word(recording_header_00b8e58e) + 5u) &= 3;
    recording_half(recording_word(recording_header_00b8e58e)) = 8;
    recording_half(recording_word(recording_header_00b8e58e) + 2u) = 0;
    const auto cursor = recording_word(recording_header_00b8e58e) + 8u;
    recording_word(recording_stage_00b8e58a) = 2;
    recording_word(recording_cursor_00b8e596) = cursor;
    auto* allocated = allocate_controller_event_00501b80(4);
    recording_word(recording_event_header_00b8e592) = reinterpret_cast<std::uintptr_t>(allocated);
    if (allocated != nullptr) {
        const auto current_type = *static_cast<volatile std::uint16_t*>(&type);
        recording_half(reinterpret_cast<std::uintptr_t>(allocated)) = current_type;
        recording_half(recording_word(recording_event_header_00b8e592) + 2u) = 4;
        recording_word(recording_stage_00b8e58a) = 3;
        return;
    }
    const auto previous_header = recording_word(recording_saved_header_00b715c8);
    const auto previous_cursor = recording_word(recording_saved_cursor_00b715cc);
    recording_word(recording_header_00b8e58e) = previous_header;
    recording_word(recording_cursor_00b8e596) = previous_cursor;
    recording_word(recording_saved_header_00b715c8) = 0;
    recording_word(recording_saved_cursor_00b715cc) = 0;
    recording_word(recording_stage_00b8e58a) = 0;
}

void* __cdecl reserve_controller_event_00501a20(std::uint32_t size) {
    if (recording_word(recording_stage_00b8e58a) == 0) return nullptr;
    return allocate_controller_event_00501b80(size);
}

__declspec(noinline) void __cdecl commit_controller_event_00501a40() {
    if (recording_word(recording_stage_00b8e58a) == 0) return;
    const auto padding = controller_event_alignment_005ad630(recording_word(recording_cursor_00b8e596));
    recording_word(recording_stage_00b8e58a) = 2;
    if (static_cast<std::int32_t>(padding) > 0) {
        auto cursor = reinterpret_cast<std::uintptr_t>(allocate_controller_event_00501b80(padding));
        if (cursor != 0) {
            for (auto remaining = padding >> 2; remaining != 0; --remaining, cursor += 4u)
                recording_word(reinterpret_cast<void*>(cursor)) = 0;
            for (auto remaining = padding & 3u; remaining != 0; --remaining, ++cursor)
                recording_byte(cursor) = 0;
        }
    }
    recording_word(recording_event_header_00b8e592) = 0;
    if (!controller_event_playback_005056a0()) return;
    const auto saved_header = recording_word(recording_saved_header_00b715c8);
    const auto saved_cursor = recording_word(recording_saved_cursor_00b715cc);
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_scratch_00b715d0) + 0x800u) = 1;
    recording_word(recording_header_00b8e58e) = saved_header;
    recording_word(recording_cursor_00b8e596) = saved_cursor;
    recording_word(recording_saved_header_00b715c8) = 0;
    recording_word(recording_saved_cursor_00b715cc) = 0;
    recording_word(recording_stage_00b8e58a) = 0;
}
}
