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
