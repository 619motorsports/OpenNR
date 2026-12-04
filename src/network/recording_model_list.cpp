#include "recording_playback_reset.h"
#include "recording_metadata.h"
#include "core/background_configuration_file.h"
#include "menus/audio_root_registry.h"
#include "menus/audio_tick.h"
#include "core/session_model_lifecycle.h"

namespace nr2003::network {
// Genuine original-byte view; storage is the authenticated Main loader-zero owner, not a new array.
extern std::uint8_t recording_rows_00d95540[];

// NR2003.exe 005AA6A0..005AA6A5: return the genuine tick word, not a replacement clock.
std::uint32_t __cdecl recorded_tick_005aa6a0() {
    return recording_word(recording_reset_words_00e56d08 + 0x18u);
}

// NR2003.exe 005AA6F0..005AA71C: invalidate and reset before publishing the captured selection.
void __cdecl set_recorded_selection_005aa6f0(std::uint32_t value) {
    if (recording_word(recording_reset_words_00e56d08 + 8u) != value) {
        recording_word(recording_reset_words_00e56d08 + 0x1cu) = 0xffffffffu;
        reset_recorded_results_00593fc0(recording_results_00e6f86c);
        recording_word(recording_reset_words_00e56d08 + 8u) = value;
    }
}

// NR2003.exe 005AA720..005AA74C: the second selector has its own comparison and publication.
void __cdecl set_recorded_row_005aa720(std::uint32_t value) {
    if (recording_word(recording_reset_words_00e56d08 + 12u) != value) {
        recording_word(recording_reset_words_00e56d08 + 0x1cu) = 0xffffffffu;
        reset_recorded_results_00593fc0(recording_results_00e6f86c);
        recording_word(recording_reset_words_00e56d08 + 12u) = value;
    }
}

// NR2003.exe 005AA750..005AA763: capture both raw argument words before either public store.
void __cdecl set_recorded_time_005aa750(double value) {
    const auto low = recording_word(&value);
    const auto high = recording_word(reinterpret_cast<std::uint8_t*>(&value) + 4u);
    recording_word(recording_reset_words_00e56d08) = low;
    recording_word(recording_reset_words_00e56d08 + 4u) = high;
}

// NR2003.exe 005AA770..005AA779: no scalar-result contract is inferred from the EAX temporary.
void __cdecl set_recorded_session_005aa770(std::uint32_t value) {
    recording_word(recording_reset_words_00e56d08 + 16u) = value;
}

// NR2003.exe 005AA780..005AA789: a separate raw metadata word.
void __cdecl set_recorded_class_005aa780(std::uint32_t value) {
    recording_word(recording_reset_words_00e56d08 + 20u) = value;
}

// NR2003.exe 00599210..0059924A: partial clears precede the alias-visible source loads.
void __cdecl write_recorded_row_00599210(const void* source, std::uint32_t index) {
    const auto row = reinterpret_cast<std::uintptr_t>(recording_rows_00d95540) + index * 10u;
    recording_half(row + 4u) = 0;
    recording_word(reinterpret_cast<void*>(row + 6u)) = 0;
    recording_byte(row) = 0;
    if (source != nullptr) {
        const auto input = reinterpret_cast<std::uintptr_t>(source);
        recording_word(reinterpret_cast<void*>(row)) = recording_word(source);
        recording_word(reinterpret_cast<void*>(row + 4u)) = recording_word(reinterpret_cast<void*>(input + 4u));
        recording_half(row + 8u) = recording_half(input + 8u);
    }
}

// NR2003.exe 005991E0..0059920A: stop at the first zero row, never clear past a gap.
void __cdecl recording_callback_005991e0(std::uint32_t, std::uint32_t) {
    auto row = reinterpret_cast<std::uintptr_t>(recording_rows_00d95540) + 10u;
    for (std::uint32_t index = 1; index != 26; ++index, row += 10u) {
        if (recording_byte(row) == 0) break;
        write_recorded_row_00599210(nullptr, index);
    }
}

// NR2003.exe 00599250..00599261: the first payload BYTE is a signed index.
void __cdecl recording_callback_00599250(std::uint32_t, std::uint32_t, void* payload, std::uint32_t) {
    const auto index = static_cast<std::int32_t>(*static_cast<const volatile std::int8_t*>(payload));
    write_recorded_row_00599210(payload, static_cast<std::uint32_t>(index));
}

// NR2003.exe 005866D0..00586705: marks are cleared before their individual BYTE tests.
void __cdecl recording_callback_005866d0(std::uint32_t, std::uint32_t) {
    auto* marks = reinterpret_cast<volatile std::uint8_t*>(core::session_model_primary_marks_00d775a8);
    for (std::uint32_t index = 0; index != 8; ++index)
        core::session_model_primary_marks_00d775a8[index] = 0;
    for (std::int32_t index = 0; index != 32; ++index) {
        if (marks[index] == 0) {
            core::session_model_primary_used_00d77588[index] = 0;
            if (core::session_model_primary_free_00d775c8 > index)
                core::session_model_primary_free_00d775c8 = index;
        }
    }
}

// NR2003.exe 00586710..00586786: state writes can change the later payload index.
void __cdecl recording_callback_00586710(std::uint32_t, std::uint32_t, void* payload, std::uint32_t) {
    auto* data = static_cast<std::uint8_t*>(payload);
    auto* marks = reinterpret_cast<volatile std::uint8_t*>(core::session_model_primary_marks_00d775a8);
    const auto first_index = recording_word(data) & 31u;
    core::session_model_primary_used_00d77588[first_index] = 1;
    marks[first_index] = 1;
    auto cursor = static_cast<std::uint32_t>(core::session_model_primary_free_00d775c8);
    if (static_cast<std::int32_t>(cursor) >= static_cast<std::int32_t>(first_index)) {
        do {
            ++cursor;
            core::session_model_primary_free_00d775c8 = static_cast<std::int32_t>(cursor);
        } while (static_cast<std::int32_t>(cursor) < 32
                 && core::session_model_primary_used_00d77588[cursor] != 0);
    }
    const auto index = recording_word(data) & 31u;
    std::uintptr_t destination = 0;
    if (core::session_model_primary_used_00d77588[index] != 0) {
        marks[index] = 1;
        // Existing descriptor view +20 aliases native row base 00D77388; no new array extent.
        destination = reinterpret_cast<std::uintptr_t>(core::session_model_primary_descriptor_00d77368)
                    + 0x20u + index * 16u;
    }
    recording_word(reinterpret_cast<void*>(destination)) = recording_word(data);
    recording_word(reinterpret_cast<void*>(destination + 4u)) = recording_word(data + 4u);
    recording_word(reinterpret_cast<void*>(destination + 8u)) = recording_word(data + 8u);
    recording_word(reinterpret_cast<void*>(destination + 12u)) = recording_word(data + 12u);
}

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
