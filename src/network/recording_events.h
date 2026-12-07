#pragma once
#include "../platform/msvc_alias.h"
#include "record_controller_finish.h"
#include "previous_record.h"

namespace nr2003::network {
extern std::uint8_t recording_capacity_00b70db4[];
extern std::uint8_t recording_oldest_00b70dbc[];
extern std::uint8_t recording_playback_mode_00b715c4[];
extern std::uint8_t recording_saved_header_00b715c8[];
extern std::uint8_t recording_saved_cursor_00b715cc[];
extern std::uint8_t recording_scratch_00b715d0[];
extern std::uint8_t recording_record_count_00b8e586[];
extern std::uint8_t recording_header_00b8e58e[];
extern std::uint8_t recording_event_header_00b8e592[];
extern std::uint8_t recording_cursor_00b8e596[];
extern std::uint8_t recording_playback_cursor_00b8e59e[];
extern std::uint8_t recording_playback_remaining_00b8e5a2[];
extern std::uint8_t recording_countdown_00b8e5a6[];
extern std::uint8_t recording_marker_skipped_00b8e5b4[];
extern std::uint8_t recording_marker_cursor_00b8e5b5[];
extern std::uint8_t recording_wrapped_00b8e5b9[];
extern std::uint8_t recording_observer_00b8e91d[];
extern std::uint8_t recording_reset_pending_00b71de6[];
extern std::uint8_t recording_worker_enabled_00b71de8[];
extern std::uint8_t recording_worker_busy_00b71de9[];

std::uint8_t __cdecl recording_active_00501480();
std::uint32_t __cdecl reset_recording_005014a0();
void __cdecl enable_recording_00501770();
void __cdecl begin_controller_record_00501790();
void __cdecl append_controller_event_005019e0(std::int32_t, const void*);
void __cdecl finish_controller_record_00501b00();
void __cdecl finish_transition_record_00501ae0();
void __cdecl stop_recording_00501b30();
void __cdecl notify_recording_observer_00504f30();
void __cdecl prepare_recording_reset_00505700();
void __cdecl remove_recording_range_00507ae0(std::uint32_t, std::uint32_t);
void __cdecl remove_recording_events_005084f0(std::uint32_t, std::uint32_t);
void __cdecl finish_recording_reset_00508750();
void __cdecl set_recording_mode_00502b50(std::uint32_t);
void __cdecl seek_next_replay_lap_00502d00(std::uint32_t);
void __cdecl seek_previous_replay_lap_00502d50(std::uint32_t);
void __cdecl seek_next_replay_checkpoint_00502dc0(std::uint32_t);
void __cdecl seek_previous_replay_checkpoint_00502ec0(std::uint32_t);
void __cdecl seek_replay_checkpoint_at_00502fb0(std::int32_t, std::uint32_t);

#pragma pack(push, 1)
struct RecordingWord { volatile std::uint32_t value; };
struct RecordingHalf { volatile std::uint16_t value; };
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(RecordingWord) == 4 && alignof(RecordingWord) == 1), "");
NR_ASSERT_LAYOUT_32((sizeof(RecordingHalf) == 2 && alignof(RecordingHalf) == 1), "");
__forceinline volatile std::uint32_t& recording_word(const void* address) {
    return reinterpret_cast<RecordingWord*>(const_cast<void*>(address))->value;
}
__forceinline volatile std::uint16_t& recording_half(std::uintptr_t address) {
    return reinterpret_cast<RecordingHalf*>(address)->value;
}
__forceinline volatile std::uint8_t& recording_byte(std::uintptr_t address) {
    return *reinterpret_cast<volatile std::uint8_t*>(address);
}

inline void copy_recording_bytes(void* destination, const void* data, std::uint32_t size) {
    auto output = reinterpret_cast<std::uintptr_t>(destination);
    auto input = reinterpret_cast<std::uintptr_t>(data);
    for (auto words = size >> 2; words; --words, output += 4, input += 4)
        recording_word(reinterpret_cast<void*>(output)) = recording_word(reinterpret_cast<const void*>(input));
    for (auto bytes = size & 3u; bytes; --bytes) recording_byte(output++) = recording_byte(input++);
}

bool __cdecl controller_event_playback_005056a0();
std::uint32_t __cdecl controller_event_alignment_005ad630(std::uint32_t);
std::int32_t __cdecl controller_event_space_00501cf0();
void* __cdecl allocate_controller_event_00501b80(std::uint32_t);
void __cdecl wrap_controller_events_00501d20();
std::uint32_t __cdecl next_controller_record_00501ea0(std::uint32_t);
std::uint32_t __cdecl last_controller_record_00501f20();
bool __cdecl advance_controller_playback_00503480(std::int32_t);
}
