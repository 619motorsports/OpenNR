#include "recording_events.h"

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

// Server 00502F90..005031A4: signed step count on stack, bool in AL.
bool __cdecl advance_controller_playback_00502f90(std::int32_t steps);
std::int32_t __cdecl task_get_rate_005f7760();

void* __cdecl allocate_controller_event_00501690(std::int32_t size);
void __cdecl begin_recorded_records_005aaed0();
void __cdecl end_recorded_records_005aaf00();

namespace {
constexpr auto* cell(std::uint32_t address) { return server_zero_state_00760000 + (address - 0x00760000); }

constexpr auto* recording_begin_00b6fe20 = cell(0x00b6fe20);
constexpr auto* recording_capacity_00b6fe24 = cell(0x00b6fe24);
constexpr auto* recording_end_00b6fe28 = cell(0x00b6fe28);
constexpr auto* recording_oldest_00b6fe2c = cell(0x00b6fe2c);

constexpr auto* recording_mode_00b70634 = cell(0x00b70634);
constexpr auto* recording_saved_header_00b70638 = cell(0x00b70638);
constexpr auto* recording_saved_cursor_00b7063c = cell(0x00b7063c);
constexpr auto* recording_scratch_done_00b70e40 = cell(0x00b70e40);
constexpr auto* recording_record_count_00b8d5f6 = cell(0x00b8d5f6);
constexpr auto* recording_stage_00b8d5fa = cell(0x00b8d5fa);
constexpr auto* recording_header_00b8d5fe = cell(0x00b8d5fe);
constexpr auto* recording_event_header_00b8d602 = cell(0x00b8d602);
constexpr auto* recording_cursor_00b8d606 = cell(0x00b8d606);
constexpr auto* recording_playback_active_00b8d60a = cell(0x00b8d60a);
constexpr auto* recording_playback_cursor_00b8d60e = cell(0x00b8d60e);
constexpr auto* recording_playback_remaining_00b8d612 = cell(0x00b8d612);
constexpr auto* recording_countdown_00b8d616 = cell(0x00b8d616);
constexpr auto* recording_marker_skipped_00b8d624 = cell(0x00b8d624);
constexpr auto* recording_marker_cursor_00b8d625 = cell(0x00b8d625);
constexpr auto* recording_wrapped_00b8d629 = cell(0x00b8d629);
constexpr auto* recording_observer_00b8d98d = cell(0x00b8d98d);
constexpr auto* default_model_ready_00b8e1cc = cell(0x00b8e1cc);
constexpr auto* recording_handlers_00e6eb30 = cell(0x00e6eb30);

using network::recording_byte;
using network::recording_half;
using network::recording_word;
}

__declspec(noinline) bool __cdecl controller_event_playback_005051b0() {
    return recording_word(recording_mode_00b70634) == 2;
}

__declspec(noinline) std::int32_t __cdecl controller_event_alignment_005ad140(std::uint32_t address) {
    return static_cast<std::int32_t>((0u - address) & 3u);
}

// Server 00501800..0050182D.
__declspec(noinline) std::int32_t __cdecl controller_event_space_00501800() {
    const auto cursor = recording_word(recording_cursor_00b8d606);
    const auto scratch = reinterpret_cast<std::uintptr_t>(cell(0x00b70640));
    const auto limit = reinterpret_cast<std::uintptr_t>(recording_scratch_done_00b70e40);
    if (cursor >= scratch && cursor < limit) return static_cast<std::int32_t>(limit - cursor);
    const auto capacity = recording_word(recording_capacity_00b6fe24);
    return static_cast<std::int32_t>(capacity - cursor + recording_word(recording_begin_00b6fe20));
}

// Server 005019F0..00501A21.
__declspec(noinline) std::uint32_t __cdecl previous_controller_record_005019f0(std::uint32_t current) {
    if (current == 0) return 0;
    const auto length = recording_half(current + 2u);
    if (length == 0) return 0;
    const auto previous = current - length;
    const auto begin = recording_word(recording_begin_00b6fe20);
    if (previous >= begin) return previous;
    return previous + (recording_word(recording_end_00b6fe28) - begin);
}

// Server 00501A30..00501A6D.
__declspec(noinline) std::uint32_t __cdecl last_controller_record_00501a30() {
    if (recording_word(recording_mode_00b70634) != 0)
        return recording_word(recording_header_00b8d5fe);
    const auto cursor = recording_word(recording_cursor_00b8d606);
    if (cursor == recording_word(recording_begin_00b6fe20)) return 0;
    const auto header = recording_word(recording_header_00b8d5fe);
    if (header != 0 && static_cast<std::int32_t>(recording_word(recording_stage_00b8d5fa)) >= 2)
        return previous_controller_record_005019f0(header);
    return header;
}

// Server 005019B0..005019E8.
__declspec(noinline) std::uint32_t __cdecl next_controller_record_005019b0(std::uint32_t current) {
    if (current == 0 || current == last_controller_record_00501a30()) return 0;
    const auto end = recording_word(recording_end_00b6fe28);
    auto next = current + recording_half(current);
    if (next >= end) next += recording_word(recording_begin_00b6fe20) - end;
    return next == recording_word(recording_cursor_00b8d606) ? 0 : next;
}

// Server 00501830..005018DA. Re-read the length after allocation can notify observers.
__declspec(noinline) void __cdecl wrap_controller_events_00501830() {
    const auto stage = recording_word(recording_stage_00b8d5fa);
    if (stage == 0) return;
    const auto previous_cursor = recording_word(recording_cursor_00b8d606);
    recording_word(recording_stage_00b8d5fa) = 4;
    allocate_controller_event_00501690(controller_event_space_00501800());
    recording_word(recording_cursor_00b8d606) = recording_word(recording_begin_00b6fe20);
    if (stage == 1 || stage == 2) {
        recording_word(recording_end_00b6fe28) = previous_cursor;
    } else if (stage == 3) {
        auto source = recording_word(recording_event_header_00b8d602);
        recording_word(recording_end_00b6fe28) = source;
        const auto length_address = source + 2u;
        const auto destination = reinterpret_cast<std::uintptr_t>(
            allocate_controller_event_00501690(recording_half(length_address)));
        const auto length = recording_half(length_address);
        auto output = destination;
        for (auto words = length >> 2; words != 0; --words) {
            recording_word(reinterpret_cast<void*>(output)) = recording_word(reinterpret_cast<void*>(source));
            output += 4u;
            source += 4u;
        }
        for (auto bytes = length & 3u; bytes != 0; --bytes)
            recording_byte(output++) = recording_byte(source++);
        recording_word(recording_stage_00b8d5fa) = stage;
        recording_word(recording_event_header_00b8d602) = destination;
        recording_word(recording_wrapped_00b8d629) = 1;
        return;
    }
    recording_word(recording_stage_00b8d5fa) = stage;
    recording_word(recording_wrapped_00b8d629) = 1;
}

// Server 00501690..005017F1.
__declspec(noinline) void* __cdecl allocate_controller_event_00501690(std::int32_t size) {
    if (recording_word(recording_stage_00b8d5fa) == 0 || size <= 0) return nullptr;
    if (controller_event_space_00501800() < size) {
        if (controller_event_playback_005051b0()) return nullptr;
        wrap_controller_events_00501830();
    }
    const auto start = recording_word(recording_cursor_00b8d606);
    const auto increment = static_cast<std::uint16_t>(size);
    const auto end = start + increment;
    const auto stage = recording_word(recording_stage_00b8d5fa);
    if (stage == 3) recording_half(recording_word(recording_event_header_00b8d602) + 2u) += increment;
    if (stage == 2 || stage == 3) recording_half(recording_word(recording_header_00b8d5fe)) += increment;

    auto oldest = recording_word(recording_oldest_00b6fe2c);
    while (start <= oldest && oldest < end) {
        if (static_cast<std::int32_t>(recording_word(recording_playback_active_00b8d60a)) > 0 &&
            recording_word(recording_playback_cursor_00b8d60e) == oldest) {
            advance_controller_playback_00502f90(1);
            const auto rate = static_cast<std::uint32_t>(task_get_rate_005f7760());
            recording_word(recording_countdown_00b8d616) = rate * 2u;
            oldest = recording_word(recording_oldest_00b6fe2c);
        }
        const auto marker = recording_word(recording_marker_cursor_00b8d625);
        if (marker == oldest) {
            recording_byte(reinterpret_cast<std::uintptr_t>(recording_marker_skipped_00b8d624)) = 1;
            recording_word(recording_marker_cursor_00b8d625) = next_controller_record_005019b0(marker);
            oldest = recording_word(recording_oldest_00b6fe2c);
        }
        const auto observer = recording_word(recording_observer_00b8d98d);
        if (observer != 0 && recording_word(reinterpret_cast<void*>(observer + 8u)) == oldest) {
            const auto table = recording_word(reinterpret_cast<void*>(observer));
            const auto target = recording_word(reinterpret_cast<void*>(table + 8u));
            reinterpret_cast<void (__thiscall*)(void*)>(target)(reinterpret_cast<void*>(observer));
            oldest = recording_word(recording_oldest_00b6fe2c);
        }
        const auto next = next_controller_record_005019b0(oldest);
        const auto count = recording_word(recording_record_count_00b8d5f6);
        recording_word(recording_oldest_00b6fe2c) = next;
        const auto remaining = recording_word(recording_playback_remaining_00b8d612);
        recording_word(recording_record_count_00b8d5f6) = count - 1u;
        if (static_cast<std::int32_t>(remaining) > 0)
            recording_word(recording_playback_remaining_00b8d612) = remaining - 1u;
        const auto current_observer = recording_word(recording_observer_00b8d98d);
        if (current_observer != 0) --recording_word(reinterpret_cast<void*>(current_observer + 0xcu));
        recording_half(recording_word(recording_oldest_00b6fe2c) + 2u) = 0;
        oldest = recording_word(recording_oldest_00b6fe2c);
    }
    const auto previous_end = recording_word(recording_end_00b6fe28);
    recording_word(recording_cursor_00b8d606) = end;
    if (end > previous_end && !controller_event_playback_005051b0())
        recording_word(recording_end_00b6fe28) = recording_word(recording_cursor_00b8d606);
    return reinterpret_cast<void*>(start);
}

// Server 00501550..005015E2.
__declspec(noinline) void __cdecl commit_controller_event_00501550() {
    if (recording_word(recording_stage_00b8d5fa) == 0) return;
    const auto padding = controller_event_alignment_005ad140(recording_word(recording_cursor_00b8d606));
    recording_word(recording_stage_00b8d5fa) = 2;
    if (padding > 0) {
        const auto address = reinterpret_cast<std::uintptr_t>(allocate_controller_event_00501690(padding));
        if (address != 0) {
            for (std::int32_t i = 0; i < padding; ++i) recording_byte(address + i) = 0;
        }
    }
    recording_word(recording_event_header_00b8d602) = 0;
    if (!controller_event_playback_005051b0()) return;
    const auto header = recording_word(recording_saved_header_00b70638);
    const auto cursor = recording_word(recording_saved_cursor_00b7063c);
    *static_cast<volatile std::uint8_t*>(recording_scratch_done_00b70e40) = 1;
    recording_word(recording_header_00b8d5fe) = header;
    recording_word(recording_cursor_00b8d606) = cursor;
    recording_word(recording_saved_header_00b70638) = 0;
    recording_word(recording_saved_cursor_00b7063c) = 0;
    recording_word(recording_stage_00b8d5fa) = 0;
}

// Server 00501610..0050163D.
__declspec(noinline) void __cdecl finish_controller_record_00501610() {
    const auto stage = recording_word(recording_stage_00b8d5fa);
    if (stage == 0) return;
    if (stage == 3) commit_controller_event_00501550();
    const auto count = recording_word(recording_record_count_00b8d5f6);
    recording_word(recording_stage_00b8d5fa) = 1;
    recording_word(recording_record_count_00b8d5f6) = count + 1u;
    begin_recorded_records_005aaed0();
}

// Server 00501640..00501687. Reload stage after commit and header after begin callbacks.
__declspec(noinline) void __cdecl stop_recording_00501640() {
    if (*static_cast<volatile std::uint8_t*>(default_model_ready_00b8e1cc) == 0) return;
    auto stage = recording_word(recording_stage_00b8d5fa);
    if (stage == 0) return;
    if (stage == 3) {
        commit_controller_event_00501550();
        stage = recording_word(recording_stage_00b8d5fa);
    }
    if (stage == 2) finish_controller_record_00501610();
    const auto header = recording_word(recording_header_00b8d5fe);
    if (header != 0) recording_byte(header + 6u) |= 1;
    recording_word(recording_stage_00b8d5fa) = 0;
    end_recorded_records_005aaf00();
}

namespace {
using RecordingCallback = void (__cdecl*)(std::uint32_t);

template<unsigned Column>
void dispatch_recorded_callbacks() {
    for (std::uint32_t index = 0; index != 256; ++index) {
        const auto callback = recording_word(recording_handlers_00e6eb30 + index * 36u + Column);
        if (callback != 0) reinterpret_cast<RecordingCallback>(callback)(index);
    }
}
}

// Server 005AAED0..005AAEF3.
__declspec(noinline) void __cdecl begin_recorded_records_005aaed0() {
    dispatch_recorded_callbacks<0>();
}

// Server 005AAF00..005AAF23. End callbacks occupy the second word of each slot.
__declspec(noinline) void __cdecl end_recorded_records_005aaf00() {
    dispatch_recorded_callbacks<4>();
}
}
