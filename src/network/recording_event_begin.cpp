#include "recording_events.h"

namespace nr2003::network {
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

void __cdecl commit_controller_event_00501a40() {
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
