#include "../platform/ptr32.h"
#include "crt_sort.h"
#include "crt_wide_copy.h"
#include "network/recording_events.h"

#include <intrin.h>

#if defined(NR2003_SERVER_FOREGROUND)
#define REPLAY_EDIT(main, server) server
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
bool __cdecl recording_ready_00500310();
bool __cdecl recording_playing_00501f70();
std::int32_t __cdecl controller_event_alignment_005ad140(std::uint32_t);
std::uint8_t __cdecl next_replay_effect_00507b60(std::uint32_t*);
std::uint8_t __cdecl find_replay_effect_resource_00508110(std::uint32_t*, std::uint32_t);
long double __cdecl replay_effect_duration_00507280(std::uint32_t, const void*);
#else
#include "network/recording_lifecycle.h"
#include "physics/pit_lane_query.h"
#define REPLAY_EDIT(main, server) main
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
using network::recorded_effect_duration_00507770;
#endif

#define REPLAY_DURATION REPLAY_EDIT(recorded_effect_duration_00507770, replay_effect_duration_00507280)

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using network::recording_byte;
using network::recording_half;
using network::recording_word;

constexpr auto ready = REPLAY_EDIT(nr::physics::default_model_ready_00500800, recording_ready_00500310);
constexpr auto playing = REPLAY_EDIT(nr::physics::check_default_model_00502460, recording_playing_00501f70);
constexpr auto alignment = REPLAY_EDIT(network::controller_event_alignment_005ad630, controller_event_alignment_005ad140);
constexpr auto next_effect = REPLAY_EDIT(network::next_recorded_effect_00508050, next_replay_effect_00507b60);
constexpr auto find_resource = REPLAY_EDIT(network::find_recorded_resource_00508600, find_replay_effect_resource_00508110);
constexpr auto sort_edits = REPLAY_EDIT(crt_qsort_006c5fad, crt_qsort_006c5abd);
constexpr auto copy_wide = REPLAY_EDIT(crt_wide_copy_006c5ac2, crt_wide_copy_006c55d2);

constexpr Byte* cell(Word native) {
    return REPLAY_EDIT(main_zero_state_00761000, server_zero_state_00760000) +
        (native - REPLAY_EDIT(0x00761000u, 0x00760000u));
}

constexpr auto* worker_enabled = cell(REPLAY_EDIT(0x00b71de8, 0x00b70e58));
constexpr auto* worker_busy = cell(REPLAY_EDIT(0x00b71de9, 0x00b70e59));
constexpr auto* edit_scratch = cell(REPLAY_EDIT(0x00b6fd70, 0x00b6ede0));
constexpr auto* marker_times = cell(REPLAY_EDIT(0x00b6fb70, 0x00b6ebe0));
constexpr auto* snapshot = cell(REPLAY_EDIT(0x00b70d70, 0x00b6fde0));
constexpr auto* configuration = cell(REPLAY_EDIT(0x00b8e921, 0x00b8d991));
constexpr auto* input_name = cell(REPLAY_EDIT(0x00b70dc0, 0x00b6fe30));
constexpr auto* snapshot_name = cell(REPLAY_EDIT(0x00b8e940, 0x00b8d9b0));
constexpr auto* marker_count = cell(REPLAY_EDIT(0x00b85302, 0x00b84372));
constexpr auto* recorded_count = cell(REPLAY_EDIT(0x00b8e586, 0x00b8d5f6));
constexpr auto* playback_cursor = cell(REPLAY_EDIT(0x00b8e59e, 0x00b8d60e));
constexpr auto* edit_count = snapshot + 0xc;
constexpr auto* edits_begin = snapshot + 0x10;
constexpr auto* times_count = snapshot + 0x14;
constexpr auto* times_begin = snapshot + 0x18;
constexpr std::int32_t edit_width = 0x1a;

Byte* pointer(Word value) { return reinterpret_cast<Byte*>(value); }
Word address(const void* value) { return nr::platform::ptr_to_u32(value); }
Byte* effect_event(const Byte* effect) { return pointer(recording_word(effect + 4)); }
Byte* first_edit() { return pointer(recording_word(edits_begin)); }

// Main 00508EA0 / Server 005089B0. On equal or unordered time, order by
// descending unsigned header address. Even identical headers return +1.
int __cdecl REPLAY_EDIT(compare_replay_edits_00508ea0, compare_replay_edits_005089b0)(
    const void* lhs, const void* rhs) {
    const float left_time = *static_cast<const float*>(lhs);
    const float right_time = *static_cast<const float*>(rhs);
    if (left_time > right_time) return -1;
    if (left_time < right_time) return 1;
    const auto left_header = *reinterpret_cast<const Word*>(
        static_cast<const Byte*>(lhs) + 0x16);
    const auto right_header = *reinterpret_cast<const Word*>(
        static_cast<const Byte*>(rhs) + 0x16);
    return right_header < left_header ? -1 : 1;
}

void materialize_edits() {
    const auto padding = alignment(address(edit_scratch));
    auto* payload_destination = edit_scratch + padding;
    auto remaining = 0x1000 - static_cast<std::int32_t>(padding);
    recording_word(edit_count) = 0;
    recording_word(edits_begin) = address(edit_scratch + 0x1000);

    Word effect_cursor = 0;
    if (next_effect(&effect_cursor) == 0) {
        recording_word(edits_begin) = 0;
        return;
    }
    do {
        const auto* const effect = pointer(recording_word(&effect_cursor));
        const auto event_padding = alignment(recording_half(address(effect_event(effect) + 2)));
        const Word payload_width = static_cast<Word>(event_padding) +
            recording_half(address(effect_event(effect) + 2));
        if (static_cast<std::int32_t>(payload_width + edit_width) >= remaining) continue;

        recording_word(edit_count) = recording_word(edit_count) + 1u;
        remaining -= edit_width;
        auto* const row = first_edit() - edit_width;
        recording_word(edits_begin) = address(row);
        recording_word(row) = recording_word(effect + 8);

        const auto* event = effect_event(effect);
        const auto type = recording_half(address(event));
        if (type == 0x13 || type == 0x14) {
            Word resource = 0;
            const auto found = find_resource(&resource, address(event));
            auto* const resource_row = first_edit();
            recording_word(resource_row + 8) = found ? recording_word(pointer(resource) + 0xc) : 0u;
        } else {
            recording_word(first_edit() + 8) = 2;
        }

        event = effect_event(effect);
        const Word duration_type = recording_half(address(event));
        const auto* const duration_payload = event + 4;
        const auto* const current_row_home = edits_begin;
        remaining -= static_cast<std::int32_t>(payload_width);
        const float duration =
            static_cast<float>(REPLAY_DURATION(duration_type, duration_payload));
        auto* const duration_row = pointer(recording_word(current_row_home));
        *reinterpret_cast<volatile float*>(duration_row + 4) = duration;

        event = effect_event(effect);
        auto* const kind_row = first_edit();
        recording_half(address(kind_row + 0xc)) = recording_half(address(event));
        recording_word(first_edit() + 0xe) = address(payload_destination);
        event = effect_event(effect);
        const auto unpadded = recording_half(address(event + 2));
        payload_destination += payload_width;
        recording_word(first_edit() + 0x12) = unpadded;
        auto* const header_row = first_edit();
        recording_word(header_row + 0x16) = address(effect_event(effect));

        const auto* const copy_row = first_edit();
        const auto* const source = effect_event(effect) + 4;
        auto* const destination = pointer(recording_word(copy_row + 0xe));
        __movsd(reinterpret_cast<unsigned long*>(destination),
                 reinterpret_cast<const unsigned long*>(source), payload_width >> 2);
        const auto bulk_width = payload_width & ~3u;
        __movsb(destination + bulk_width, source + bulk_width, payload_width & 3u);
        recording_byte(address(worker_busy)) = 1;
    } while (next_effect(&effect_cursor) != 0);

    const auto count = static_cast<std::int32_t>(recording_word(edit_count));
    if (count == 0) recording_word(edits_begin) = 0;
    else if (count > 1)
        sort_edits(first_edit(), static_cast<std::size_t>(count), edit_width,
            REPLAY_EDIT(compare_replay_edits_00508ea0, compare_replay_edits_005089b0));
}

void materialize_marker_times() {
    const auto count = static_cast<std::int32_t>(recording_word(marker_count));
    recording_word(times_count) = 0;
    recording_word(times_begin) = 0;
    if (count <= 0 || count >= 0x80 || static_cast<std::int32_t>(recording_word(recorded_count)) <= 0) return;
    recording_word(times_count) = count;
    recording_word(times_begin) = address(marker_times);
    const auto* marker = marker_count + 4;
    const auto* const target_home = times_begin;
    const auto* const divisor = recorded_count;
    for (std::int32_t index = 0;; marker += 0x125) {
        const auto numerator = static_cast<double>(
            *reinterpret_cast<const volatile std::int32_t*>(marker));
        const auto denominator = static_cast<double>(
            *reinterpret_cast<const volatile std::int32_t*>(divisor));
        auto* const target =
            reinterpret_cast<volatile float*>(pointer(recording_word(target_home)));
        target[index] = static_cast<float>(numerator / denominator);
        if (++index >= static_cast<std::int32_t>(recording_word(times_count))) break;
    }
}
} // namespace

// Slot 0x1C: Main 00751620 / Server 00750688 (lockedstReplayActiveEditItems).
void __cdecl REPLAY_EDIT(read_replay_edits_00508be0, read_replay_edits_005086f0)(void** output, Word) {
    if (static_cast<Byte>(ready()) == 0 || static_cast<Byte>(playing()) == 0 ||
        recording_byte(address(worker_enabled)) == 0) {
        *output = nullptr;
        return;
    }
    const auto first = recording_word(configuration + 1);
    const auto second = recording_word(configuration + 5);
    recording_word(snapshot) = first;
    recording_word(snapshot + 4) = second;
    materialize_edits();
    materialize_marker_times();

    const auto selection = recording_half(address(configuration + 0x16));
    const auto display = recording_byte(address(configuration + 0x18));
    const auto* const record = pointer(recording_word(playback_cursor));
    recording_half(address(snapshot + 8)) = selection;
    recording_byte(address(snapshot + 0xa)) = display;
    recording_byte(address(snapshot + 0xb)) = (recording_byte(address(record + 6)) >> 2) & 1u;
    copy_wide(reinterpret_cast<wchar_t*>(snapshot_name), reinterpret_cast<const wchar_t*>(input_name));
    recording_word(snapshot + 0x1c) = address(snapshot_name);
    *output = snapshot;
}

void __cdecl REPLAY_EDIT(release_replay_edits_00508ee0, release_replay_edits_005089f0)(void*, Word) {
    recording_byte(address(worker_busy)) = 0;
}

#undef REPLAY_DURATION
#undef REPLAY_EDIT
} // namespace nr2003::core / nr2003::server
