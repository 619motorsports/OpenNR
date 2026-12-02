#include "recording_events.h"
#include "communication.h"
#include "recording_playback.h"
#include "recording_handler_startup.h"
#include "recording_lifecycle.h"
#include "recording_playback_results.h"
#include "recording_grid_internal.h"
#include "socket_service.h"
#include "core/game_background.h"
#include "core/random.h"
#include "core/game_server_session_transition.h"
#include "core/task_scheduler.h"
#include "physics/pit_lane_query.h"
#include "physics/track_edges.h"
#include <intrin.h>

// === src/network/recording_event_begin.cpp ===
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
}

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

namespace {
constexpr auto* lap_observer = core::main_zero_state_00761000 + (0x00b6fad0u - 0x00761000u);
using core::random_five_006ed050;
using nr::physics::track_constant_006ea4b0;
using nr::physics::track_edge_constant_006ea668;

bool replay_is_playing() {
    return static_cast<std::uint8_t>(nr::physics::check_default_model_00502460()) != 0;
}

// Zero direction selects an explicit column. Otherwise look on the chosen side
// of the replay clock, skipping a nearby crossing when another one exists.
void seek_replay_checkpoint(std::int32_t direction, const volatile std::int32_t* requested_column) {
    const auto* transition = reinterpret_cast<const std::uint8_t*>(recording_transition_00503470());
    const auto model = recording_word(transition + 0xc);
    if (model == 0) return;
    const auto row = static_cast<std::int32_t>(recording_word(reinterpret_cast<const void*>(model + 0x5b2u)));
    if (row < 0) return;

    auto* grid = recorded_lap_table_005aa380();
    const double cutoff_value = recorded_result_cutoff_005aa840();
    std::uint32_t cutoff[2];
    std::memcpy(cutoff, &cutoff_value, sizeof(cutoff));
    const double zero = grid_detail::read_double(track_constant_006ea4b0);
    if (grid == nullptr || !(cutoff_value >= zero)) return;

    std::int32_t column;
    std::int32_t adjacent = -1;
    if (direction > 0) {
        const auto last = grid->last_column_00543d70(row);
        const auto earlier = grid_detail::last_column(grid, cutoff[0], cutoff[1], row);
        if (earlier >= last) return;
        column = earlier + 1;
        if (column < last) adjacent = column + 1;
    } else if (direction < 0) {
        column = grid_detail::last_column(grid, cutoff[0], cutoff[1], row);
        if (column < 0) return;
        adjacent = column - 1;
    } else {
        const auto last = grid->last_column_00543d70(row);
        column = *requested_column;
        if (column > last) column = last;
        if (column < 0) column = 0;
    }

    double elapsed = grid->cell_time_00543880(row, column);
    if (elapsed <= zero) return;
    if (direction != 0) {
        const double delta = direction > 0 ? (elapsed - cutoff_value) : (cutoff_value - elapsed);
        if (!(delta > grid_detail::read_double(track_edge_constant_006ea668)) && adjacent != -1) {
            elapsed = grid->cell_time_00543880(row, adjacent);
        }
    } else {
        direction = (elapsed > cutoff_value) ? 1 : -1;
    }
    const float elapsed_float = static_cast<float>(elapsed);
    std::uint32_t elapsed_bits;
    std::memcpy(&elapsed_bits, &elapsed_float, sizeof(elapsed_bits));
    const auto session = recorded_session_index_005aa800();
    start_replay_lap_search_00505390(lap_observer, nullptr, direction, session, elapsed_bits);
}
}

// Main 00502D00..00502D45. Read the session again after the count query.
void __cdecl seek_next_replay_lap_00502d00(std::uint32_t) {
    notify_recording_observer_00504f30();
    if (!replay_is_playing()) {
        change_recording_playback_005024a0(0.0f, 0, 1);
        return;
    }
    const auto next = static_cast<std::uint32_t>(recorded_session_index_005aa800()) + 1u;
    if (static_cast<std::int32_t>(next) >= recorded_session_count_005672a0()) return;
    const auto target = static_cast<std::uint32_t>(recorded_session_index_005aa800()) + 1u;
    start_replay_lap_search_00505390(lap_observer, nullptr, 1, static_cast<std::int32_t>(target), 0);
}

// Main 00502D50..00502DB2. Only a strictly early cutoff can select the previous session.
void __cdecl seek_previous_replay_lap_00502d50(std::uint32_t) {
    notify_recording_observer_00504f30();
    if (!replay_is_playing()) {
        change_recording_playback_005024a0(0.0f, 0, 1);
        return;
    }
    const bool previous = recorded_result_cutoff_005aa840() < grid_detail::read_double(random_five_006ed050) && recorded_session_index_005aa800() > 0;
    const auto target = static_cast<std::uint32_t>(recorded_session_index_005aa800()) - previous;
    start_replay_lap_search_00505390(lap_observer, nullptr, -1, static_cast<std::int32_t>(target), 0);
}

// Main 00502DC0..00502EB2. The next checkpoint action is inactive when idle.
void __cdecl seek_next_replay_checkpoint_00502dc0(std::uint32_t) {
    notify_recording_observer_00504f30();
    if (replay_is_playing()) seek_replay_checkpoint(1, nullptr);
}

// Main 00502EC0..00502FA2. Reverse seeks continue after the attempt to start.
void __cdecl seek_previous_replay_checkpoint_00502ec0(std::uint32_t) {
    notify_recording_observer_00504f30();
    if (!replay_is_playing()) change_recording_playback_005024a0(0.0f, 0, 1);
    seek_replay_checkpoint(-1, nullptr);
}

// Main 00502FB0..00503082. The explicit seek does not notify the old observer.
__declspec(noinline) void __cdecl seek_replay_checkpoint_at_00502fb0(std::int32_t, std::uint32_t) {
    if (!replay_is_playing()) change_recording_playback_005024a0(0.0f, 0, 1);
    if (replay_is_playing()) {
        const auto* column = static_cast<const volatile std::int32_t*>(_AddressOfReturnAddress()) + 1;
        seek_replay_checkpoint(0, column);
    }
}

// Main 005014A0..00501570, 209 bytes. Read each range again after the preceding provider.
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

// Main 00501AE0..00501AF7. Mark the header before finishing the controller record.
void __cdecl finish_transition_record_00501ae0() {
    if (recording_word(recording_stage_00b8e58a) == 0) return;
    const auto header = recording_word(recording_header_00b8e58e);
    recording_byte(header + 6u) |= 2u;
    finish_controller_record_00501b00();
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

namespace nr2003::core {
namespace {
// Main 00501F60..00501F66. Read the count before finding the last record.
__declspec(noinline) std::uint32_t __cdecl last_controller_record_index_00501f60() {
    return network::recording_word(network::recording_record_count_00b8e586) - 1u;
}

// Main 00503EF0..00503F30. Type 13 stores the row in its low four payload bits.
bool __cdecl match_recorded_row_00503ef0(std::uint32_t, std::uint32_t event,
                                        std::int32_t direction, void* context) {
    if (network::recording_half(event) != 13) return false;
    if (!context) return true;
    if (direction != 1 && direction != -1) return false;
    const auto row = static_cast<std::int32_t>(
        network::recording_word(reinterpret_cast<const void*>(event + 4u)) & 15u);
    const auto target = *static_cast<const volatile std::int32_t*>(context);
    return direction == 1 ? row >= target : row <= target;
}
}

// Main 00501580..0050176F. The stage calls this at 00567122 with the new row.
__declspec(noinline) void __cdecl stage_provider_00501580(std::int32_t row) {
    using namespace network;
    if (recording_active_00501480()) stop_recording_00501b30();
    if (static_cast<std::uint8_t>(nr::physics::check_default_model_00502460()))
        set_recording_mode_00502b50(1);
    notify_recording_observer_00504f30();
    auto& worker_enabled = *static_cast<volatile std::uint8_t*>(recording_worker_enabled_00b71de8);
    worker_enabled = 0;
    while (*static_cast<volatile std::uint8_t*>(recording_worker_busy_00b71de9))
        background_sleep_005f7f90();

    if (row == 0) {
        reset_recording_005014a0();
        worker_enabled = 1;
        return;
    }

    auto target = static_cast<std::int32_t>(static_cast<std::uint32_t>(row) - 1u);
    const auto last_index = last_controller_record_index_00501f60();
    const auto last = last_controller_record_00501f20();
    volatile std::uint32_t found, index;
    std::uint32_t event;
    std::uint32_t previous = 0;
    if (scan_replay_records_00504d60(found, index, event, last, last_index, -1,
                                     match_recorded_row_00503ef0, &target, -1)) {
        const auto minimum = static_cast<std::uint32_t>(task_rate_005f7c50()) * 5u;
        if (static_cast<std::int32_t>(index) > static_cast<std::int32_t>(minimum))
            previous = previous_record_00501ee0(found);
    }

    if (!previous) {
        reset_recording_005014a0();
        worker_enabled = 1;
        return;
    }

    auto& cursor = recording_word(recording_cursor_00b8e596);
    auto& end = recording_word(&recording_end_address_00b70db8);
    auto& header = recording_word(recording_header_00b8e58e);
    auto& count = recording_word(recording_record_count_00b8e586);
    const auto record = found;
    if (record > recording_word(recording_oldest_00b70dbc)) {
        const bool wraps = record > cursor;
        remove_recording_range_00507ae0(record, end);
        if (wraps) {
            const auto range_end = cursor;
            remove_recording_range_00507ae0(recording_word(&nr::physics::default_model_word_00b70db0), range_end);
        }
        const auto event_end = end;
        remove_recording_events_005084f0(found, event_end);
        if (wraps) {
            const auto event_wrap_end = cursor;
            remove_recording_events_005084f0(recording_word(&nr::physics::default_model_word_00b70db0), event_wrap_end);
        }
        const auto new_end = found;
        end = new_end;
        cursor = new_end;
        const auto new_count = index;
        header = previous;
        count = new_count;
    } else {
        remove_recording_range_00507ae0(record, cursor);
        const auto event_end = cursor;
        remove_recording_events_005084f0(found, event_end);
        const auto new_cursor = found;
        const auto new_count = index;
        header = previous;
        cursor = new_cursor;
        count = new_count;
    }
    worker_enabled = 1;
}
}

// === src/network/recording_event_allocate.cpp ===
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

// === src/network/recording_event_wrap.cpp ===
namespace nr2003::network {
void __cdecl wrap_controller_events_00501d20() {
    const auto stage = recording_word(recording_stage_00b8e58a);
    if (stage == 0) return;
    const auto previous_cursor = recording_word(recording_cursor_00b8e596);
    recording_word(recording_stage_00b8e58a) = 4;
    allocate_controller_event_00501b80(static_cast<std::uint32_t>(controller_event_space_00501cf0()));
    const auto begin = *static_cast<volatile std::uint32_t*>(&nr::physics::default_model_word_00b70db0);
    recording_word(recording_cursor_00b8e596) = begin;
    if (static_cast<std::int32_t>(stage) > 0 && stage <= 2) {
        *static_cast<volatile std::uint32_t*>(&recording_end_address_00b70db8) = previous_cursor;
    } else if (stage == 3) {
        auto source = recording_word(recording_event_header_00b8e592);
        *static_cast<volatile std::uint32_t*>(&recording_end_address_00b70db8) = source;
        const auto size_address = source + 2u;
        const auto requested = recording_half(size_address);
        const auto destination = reinterpret_cast<std::uintptr_t>(allocate_controller_event_00501b80(requested));
        const auto length = recording_half(size_address);
        auto output = destination;
        for (auto remaining = static_cast<std::uint32_t>(length) >> 2; remaining != 0; --remaining) {
            recording_word(reinterpret_cast<void*>(output)) = recording_word(reinterpret_cast<void*>(source));
            output += 4u;
            source += 4u;
        }
        for (auto remaining = static_cast<std::uint32_t>(length) & 3u; remaining != 0; --remaining) {
            recording_byte(output++) = recording_byte(source++);
        }
        recording_word(recording_stage_00b8e58a) = stage;
        recording_word(recording_event_header_00b8e592) = destination;
        recording_word(recording_wrapped_00b8e5b9) = 1;
        return;
    }
    recording_word(recording_stage_00b8e58a) = stage;
    recording_word(recording_wrapped_00b8e5b9) = 1;
}

std::uint32_t __cdecl last_controller_record_00501f20() {
    if (recording_word(recording_playback_mode_00b715c4) == 0) {
        const auto cursor = recording_word(recording_cursor_00b8e596);
        const auto begin = *static_cast<volatile std::uint32_t*>(&nr::physics::default_model_word_00b70db0);
        if (cursor == begin) return 0;
        const auto header = recording_word(recording_header_00b8e58e);
        if (header == 0) return 0;
        if (static_cast<std::int32_t>(recording_word(recording_stage_00b8e58a)) >= 2)
            return previous_record_00501ee0(header);
        return header;
    }
    return recording_word(recording_header_00b8e58e);
}

std::uint32_t __cdecl next_controller_record_00501ea0(std::uint32_t current) {
    if (current == 0 || current == last_controller_record_00501f20()) return 0;
    const auto end = *static_cast<volatile std::uint32_t*>(&recording_end_address_00b70db8);
    auto next = current + recording_half(current);
    if (next >= end) {
        const auto begin = *static_cast<volatile std::uint32_t*>(&nr::physics::default_model_word_00b70db0);
        next += begin - end;
    }
    if (next == recording_word(recording_cursor_00b8e596)) return 0;
    return next;
}
}
