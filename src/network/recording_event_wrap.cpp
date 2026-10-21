#include "recording_events.h"
#include "physics/pit_lane_query.h"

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
