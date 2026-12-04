#include "recording_playback_reset.h"
#include "core/background_configuration_file.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
namespace {
void* pointer(std::uint32_t value) { return reinterpret_cast<void*>(value); }
volatile std::uint32_t& word(std::uint32_t base, std::uint32_t offset = 0) {
    return recording_word(pointer(base + offset));
}
bool precedes(std::uint32_t current, std::uint32_t incoming) {
    const auto current_value = *reinterpret_cast<const volatile float*>(word(current, 0x5ae) + 0x3cu);
    const auto incoming_value = *reinterpret_cast<const volatile float*>(word(incoming, 0x5ae) + 0x3cu);
    return !(current_value >= incoming_value);
}
}
void __cdecl set_recorded_model_phase_005632e0(void* record, std::uint32_t phase) {
    word(reinterpret_cast<std::uintptr_t>(record), 0x1182) = phase;
}
void __cdecl reset_recorded_model_motion_005635c0(void* record) {
    const auto base = reinterpret_cast<std::uintptr_t>(record);
    const auto motion_flags = word(base, 0x14fc);
    word(base, 0x1508) = 0x43960000u;
    word(base, 0x1518) = 0x43960000u;
    word(base, 0x150c) = 0;
    word(base, 0x1510) = 0;
    word(base, 0x1514) = 0;
    word(base, 0x14fc) = motion_flags & 0xffffffe7u;
    word(base, 0x1590) = 0;
    word(base, 0x1483) = 0;
    word(base, 0x1196) = 0;
    word(base, 0x119a) = 0;
    word(base, 0x119e) = 0;
    word(base, 0x11a2) = 0;
}
void __cdecl activate_recorded_model_005aa460(void* record) {
    const auto base = reinterpret_cast<std::uintptr_t>(record);
    set_recorded_model_phase_005632e0(pointer(base), 2);
    reset_recorded_model_motion_005635c0(pointer(base));
    const auto head = recording_word(recording_model_head_00e4d4b8);
    if (head == 0) {
        word(base, 8) = base + 4u;
        word(base, 4) = base == 0 ? 0u : base + 4u;
        const auto count = recording_word(recording_model_count_00e4d4bc) + 1u;
        recording_word(recording_model_head_00e4d4b8) = base;
        recording_word(recording_model_count_00e4d4bc) = count;
        return;
    }
    auto position = head;
    for (;;) {
        const auto previous_link = word(position, 4);
        const auto previous = previous_link == 0 ? 0u : previous_link - 4u;
        if (previous == head || !precedes(position, base)) break;
        position = previous;
    }
    const auto initial_next = word(position, 8);
    word(base, 8) = initial_next == 0 || initial_next == 4 ? 0u : initial_next;
    const auto fresh_next = word(position, 8);
    const auto next_base = fresh_next == 0 ? 0u : fresh_next - 4u;
    word(next_base, 4) = base + 4u;
    word(base, 4) = position + 4u;
    word(position, 8) = base + 4u;
    if (position == recording_word(recording_model_head_00e4d4b8) && !precedes(position, base))
        recording_word(recording_model_head_00e4d4b8) = base;
    recording_word(recording_model_count_00e4d4bc) = recording_word(recording_model_count_00e4d4bc) + 1u;
}
// Main 00563620..0056372A: activate and link a live client model into 00C08768/00C0876C.
void __cdecl link_client_model_00563620(void* record) {
    const auto base = reinterpret_cast<std::uintptr_t>(record);
    set_recorded_model_phase_005632e0(pointer(base), 1);
    reset_recorded_model_motion_005635c0(pointer(base));
    const auto head = recording_word(core::background_configuration_view_00c08768);
    if (head == 0) {
        word(base, 8) = base + 4u;
        word(base, 4) = base == 0 ? 0u : base + 4u;
        const auto count = recording_word(core::background_configuration_view_00c0876c) + 1u;
        recording_word(core::background_configuration_view_00c08768) = base;
        recording_word(core::background_configuration_view_00c0876c) = count;
        return;
    }
    auto position = head;
    for (;;) {
        const auto previous_link = word(position, 4);
        const auto previous = previous_link == 0 ? 0u : previous_link - 4u;
        if (previous == head || !precedes(position, base)) break;
        position = previous;
    }
    const auto initial_next = word(position, 8);
    word(base, 8) = initial_next == 0 || initial_next == 4 ? 0u : initial_next;
    const auto fresh_next = word(position, 8);
    const auto next_base = fresh_next == 0 ? 0u : fresh_next - 4u;
    word(next_base, 4) = base + 4u;
    word(base, 4) = position + 4u;
    word(position, 8) = base + 4u;
    if (position == recording_word(core::background_configuration_view_00c08768) && !precedes(position, base))
        recording_word(core::background_configuration_view_00c08768) = base;
    recording_word(core::background_configuration_view_00c0876c) =
        recording_word(core::background_configuration_view_00c0876c) + 1u;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
