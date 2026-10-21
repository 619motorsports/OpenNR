#include "recording_playback_reset.h"

namespace nr2003::network {
void __cdecl reset_recorded_handlers_005ab420() {
    using Callback = void (__cdecl*)(std::uint32_t);
    for (std::uint32_t index = 0; index != 256; ++index) {
        const auto target = recording_word(recording_handlers_00e6fac0 + index * 36u + 8u);
        if (target != 0) reinterpret_cast<Callback>(target)(index);
    }
}

void __cdecl release_recorded_handlers_005ab4b0() {
    using Callback = void (__cdecl*)(std::uint32_t);
    for (std::uint32_t index = 0; index != 256; ++index) {
        const auto target = recording_word(recording_handlers_00e6fac0 + index * 36u + 24u);
        if (target != 0) reinterpret_cast<Callback>(target)(index);
    }
}

void __thiscall RecordedGridView::clear_00543410() {
    auto* base = reinterpret_cast<std::uint8_t*>(this);
    const auto rows = recording_word(base + 4u);
    const auto output = recording_word(base + 12u);
    const auto columns = recording_word(base);
    const auto words = (rows * columns) & 0x3fffffffu;
    for (std::uint32_t index = 0; index != words; ++index)
        recording_word(reinterpret_cast<void*>(output + index * 4u)) = 0;
    reset_00544240();
    recompute_005442c0();
}

void __cdecl reset_recorded_results_00593fc0(void* results) {
    auto* base = static_cast<std::uint8_t*>(results);
    recording_word(base + 0x1eau) = 0xffffffffu;
    recording_word(base + 0x1eeu) = 0;
    for (std::uint32_t index = 0; index != 48; ++index) {
        auto* row = base + index * 10u;
        recording_byte(reinterpret_cast<std::uintptr_t>(row + 9u)) = 0xff;
        recording_byte(reinterpret_cast<std::uintptr_t>(row + 8u)) = 0;
        recording_word(row) = 0xbf800000;
        recording_word(row + 4u) = 0;
    }
    recording_word(base + 0x1e0u) = 0xbf800000;
    recording_word(base + 0x1f2u) = 0xbf800000;
    recording_byte(reinterpret_cast<std::uintptr_t>(base + 0x1e9u)) = 0xff;
    recording_byte(reinterpret_cast<std::uintptr_t>(base + 0x1e8u)) = 0;
    recording_word(base + 0x1e4u) = 0;
    recording_word(base + 0x1f6u) = 0xffffffffu;
    recording_word(base + 0x1fau) = 0;
    recording_word(base + 0x1feu) = 0;
    recording_word(base + 0x202u) = 0;
}

void __cdecl reset_recorded_lists_005aa6b0() {
    recording_word(recording_reset_words_00e56d08 + 8u) = 0xffffffffu;
    recording_word(recording_reset_words_00e56d08 + 0x1cu) = 0xffffffffu;
    recording_word(recording_reset_words_00e56d08 + 12u) = 0;
    recording_word(recording_reset_words_00e56d08 + 16u) = 0;
    recording_word(recording_reset_words_00e56d08 + 20u) = 0;
    recording_word(recording_reset_words_00e56d08) = 0;
    recording_word(recording_reset_words_00e56d08 + 4u) = 0;
    reinterpret_cast<RecordedGridView*>(recording_grid_00e56d28)->clear_00543410();
    reset_recorded_results_00593fc0(recording_results_00e6f86c);
}
}
