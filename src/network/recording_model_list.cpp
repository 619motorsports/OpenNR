#include "recording_playback_reset.h"
#include "core/background_configuration_file.h"
#include "menus/audio_root_registry.h"
#include "menus/audio_tick.h"

namespace nr2003::network {
bool __cdecl next_recorded_model_005aa620(void** output) {
    const auto old = recording_word(output);
    if (old == 0) {
        recording_word(output) = reinterpret_cast<std::uintptr_t>(recording_models_00e0c238);
        return true;
    }
    const auto next = old + 0x15b8u;
    recording_word(output) = next;
    if (next < reinterpret_cast<std::uintptr_t>(recording_models_00e0c238) + 48u * 0x15b8u) return true;
    recording_word(output) = 0;
    return false;
}

bool __cdecl next_active_recorded_model_005aa650(void** output) {
    for (;;) {
        next_recorded_model_005aa620(output);
        const auto current = recording_word(output);
        if (current == 0) break;
        if (recording_byte(current + 0x59au) != 0) break;
    }
    return recording_word(output) != 0;
}

static void clear_reference_packet(void** public_record) {
    auto* base = reinterpret_cast<std::uint8_t*>(recording_word(public_record));
    for (std::uint32_t group = 0; group != 4; ++group) {
        const std::uint32_t count = group == 3 ? 1u : 4u;
        const std::uint32_t first = group == 0 ? 0x1186u : group == 1 ? 0x11a6u : group == 2 ? 0x11bbu : 0x13afu;
        for (std::uint32_t index = 0; index != count; ++index) {
            auto* slot = base + first + index * 4u;
            if (recording_word(slot) == 0) continue;
            auto* holder = reinterpret_cast<void**>(clear_session_object_holder_004ed0c0(public_record));
            const auto old = recording_word(slot);
            if (old != recording_word(holder)) {
                if (group == 0) {
                    if (old != 0) menus::release_audio_reference_004c0e30(reinterpret_cast<void*>(old));
                } else if (old != 0) {
                    const auto remaining = recording_word(reinterpret_cast<void*>(old + 4u)) - 1u;
                    recording_word(reinterpret_cast<void*>(old + 4u)) = remaining;
                    if (remaining == 0) {
                        using Destroy = void (__thiscall*)(void*, std::uint32_t);
                        const auto table = recording_word(reinterpret_cast<void*>(old));
                        const auto target = recording_word(reinterpret_cast<void*>(table));
                        reinterpret_cast<Destroy>(target)(reinterpret_cast<void*>(old), 1);
                    }
                }
                const auto next = recording_word(holder);
                recording_word(slot) = next;
                if (group == 1) {
                    menus::retain_audio_voice_reference_00483be0(reinterpret_cast<void**>(slot));
                } else if (next != 0) {
                    ++recording_word(reinterpret_cast<void*>(next + 4u));
                }
            }
            release_session_object_holder_004ed160(public_record);
        }
    }
}

void __cdecl clear_recorded_references_005632f0(void* volatile record) {
    clear_reference_packet(const_cast<void**>(&record));
}

void __cdecl unlink_recorded_model_005aa570(void* volatile record) {
    const auto base = reinterpret_cast<std::uintptr_t>(record);
    const auto initial_link = recording_word(reinterpret_cast<void*>(base + 4u));
    const auto previous = initial_link == 0 ? 0 : initial_link - 4u;
    if (previous == base) {
        recording_word(recording_model_head_00e4d4b8) = 0;
    } else {
        if (base == recording_word(recording_model_head_00e4d4b8))
            recording_word(recording_model_head_00e4d4b8) = initial_link == 0 ? 0 : initial_link - 4u;
        const auto next_link = recording_word(reinterpret_cast<void*>(base + 8u));
        const auto normalized_next = next_link == 0 || next_link == 4 ? 0 : next_link;
        const auto fresh_previous = recording_word(reinterpret_cast<void*>(base + 4u));
        const auto previous_base = fresh_previous == 0 ? 0 : fresh_previous - 4u;
        recording_word(reinterpret_cast<void*>(previous_base + 8u)) = normalized_next;
        const auto previous_link = recording_word(reinterpret_cast<void*>(base + 4u));
        const auto normalized_previous = previous_link == 0 || previous_link == 4 ? 0 : previous_link;
        const auto fresh_next = recording_word(reinterpret_cast<void*>(base + 8u));
        const auto next_base = fresh_next == 0 ? 0 : fresh_next - 4u;
        recording_word(reinterpret_cast<void*>(next_base + 4u)) = normalized_previous;
    }
    const auto count = recording_word(recording_model_count_00e4d4bc);
    record = reinterpret_cast<void*>(base);
    recording_word(recording_model_count_00e4d4bc) = count - 1u;
    recording_word(reinterpret_cast<void*>(base + 4u)) = 0;
    // The native tail call shares this public argument word with cleanup.
    clear_reference_packet(const_cast<void**>(&record));
}

// Main 00563730..005637D8, 169 bytes. Cleanup shares the original record home.
#pragma runtime_checks("", off)
#pragma optimize("", off)
void __cdecl unlink_client_model_00563730(void* volatile record) {
    const auto base = reinterpret_cast<std::uintptr_t>(record);
    const auto initial_link = recording_word(reinterpret_cast<void*>(base + 4u));
    const auto previous = initial_link == 0 ? 0 : initial_link - 4u;
    if (previous == base) {
        recording_word(core::background_configuration_view_00c08768) = 0;
    } else {
        if (base == recording_word(core::background_configuration_view_00c08768))
            recording_word(core::background_configuration_view_00c08768) = initial_link == 0 ? 0 : initial_link - 4u;
        const auto next_link = recording_word(reinterpret_cast<void*>(base + 8u));
        const auto normalized_next = next_link == 0 || next_link == 4 ? 0 : next_link;
        const auto fresh_previous = recording_word(reinterpret_cast<void*>(base + 4u));
        const auto previous_base = fresh_previous == 0 ? 0 : fresh_previous - 4u;
        recording_word(reinterpret_cast<void*>(previous_base + 8u)) = normalized_next;
        const auto previous_link = recording_word(reinterpret_cast<void*>(base + 4u));
        const auto normalized_previous = previous_link == 0 || previous_link == 4 ? 0 : previous_link;
        const auto fresh_next = recording_word(reinterpret_cast<void*>(base + 8u));
        const auto next_base = fresh_next == 0 ? 0 : fresh_next - 4u;
        recording_word(reinterpret_cast<void*>(next_base + 4u)) = normalized_previous;
    }
    const auto count = recording_word(core::background_configuration_view_00c0876c);
    record = reinterpret_cast<void*>(base);
    recording_word(core::background_configuration_view_00c0876c) = count - 1u;
    recording_word(reinterpret_cast<void*>(base + 4u)) = 0;
    // The native tail call shares this public argument word with cleanup.
    clear_reference_packet(const_cast<void**>(&record));
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
