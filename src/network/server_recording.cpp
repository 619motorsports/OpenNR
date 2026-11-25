#include "recording_events.h"

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

// The allocator owns replay pressure, eviction, and observer notification.
void* __cdecl allocate_controller_event_00501690(std::int32_t size);
void __cdecl begin_recorded_records_005aaed0();
void __cdecl end_recorded_records_005aaf00();

namespace {
constexpr auto* cell(std::uint32_t address) { return server_zero_state_00760000 + (address - 0x00760000); }

constexpr auto* recording_mode_00b70634 = cell(0x00b70634);
constexpr auto* recording_saved_header_00b70638 = cell(0x00b70638);
constexpr auto* recording_saved_cursor_00b7063c = cell(0x00b7063c);
constexpr auto* recording_scratch_done_00b70e40 = cell(0x00b70e40);
constexpr auto* recording_record_count_00b8d5f6 = cell(0x00b8d5f6);
constexpr auto* recording_stage_00b8d5fa = cell(0x00b8d5fa);
constexpr auto* recording_header_00b8d5fe = cell(0x00b8d5fe);
constexpr auto* recording_event_header_00b8d602 = cell(0x00b8d602);
constexpr auto* recording_cursor_00b8d606 = cell(0x00b8d606);
constexpr auto* default_model_ready_00b8e1cc = cell(0x00b8e1cc);
constexpr auto* recording_handlers_00e6eb30 = cell(0x00e6eb30);

using network::recording_byte;
using network::recording_word;
}

__declspec(noinline) bool __cdecl controller_event_playback_005051b0() {
    return recording_word(recording_mode_00b70634) == 2;
}

__declspec(noinline) std::int32_t __cdecl controller_event_alignment_005ad140(std::uint32_t address) {
    return static_cast<std::int32_t>((0u - address) & 3u);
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
