#include "recording_playback.h"
#include "communication.h"

namespace nr2003::network {
// Main 005AB3C0..005AB3E3, 36 bytes. The first callback column uses the existing table.
__declspec(noinline) void __cdecl begin_recorded_records_005ab3c0() {
    using Callback = void (__cdecl*)(std::uint32_t);
    for (std::uint32_t index = 0; index != 256; ++index) {
        const auto callback = recording_word(recording_handlers_00e6fac0 + index * 36u);
        if (callback != 0) reinterpret_cast<Callback>(callback)(index);
    }
}

// Main 005AB3F0..005AB413, 36 bytes. The stop column aliases the same table at offset four.
__declspec(noinline) void __cdecl end_recorded_records_005ab3f0() {
    using Callback = void (__cdecl*)(std::uint32_t);
    for (std::uint32_t index = 0; index != 256; ++index) {
        const auto callback = recording_word(recording_handlers_00e6fac0 + index * 36u + 4u);
        if (callback != 0) reinterpret_cast<Callback>(callback)(index);
    }
}

SessionTransition* __cdecl recording_transition_00503470() {
    return reinterpret_cast<SessionTransition*>(recording_transition_00b8e5bd);
}

bool __cdecl has_recorded_handler_005ab230(std::uint32_t kind) {
    return recording_word(recording_handlers_00e6fac0 + kind * 36u + 16u) != 0;
}

RecordedEventHandler __cdecl recorded_handler_005ab350(std::uint32_t kind) {
    return reinterpret_cast<RecordedEventHandler>(recording_word(recording_handlers_00e6fac0 + kind * 36u + 16u));
}

void __cdecl begin_recorded_step_005ab450(std::uint32_t time) {
    using Callback = void (__cdecl*)(std::uint32_t, std::uint32_t);
    for (std::uint32_t kind = 0; kind != 256; ++kind) {
        const auto callback = recording_word(recording_handlers_00e6fac0 + kind * 36u + 12u);
        if (callback != 0) reinterpret_cast<Callback>(callback)(kind, time);
    }
}

void __cdecl end_recorded_step_005ab480(std::uint32_t time) {
    using Callback = void (__cdecl*)(std::uint32_t, std::uint32_t);
    for (std::uint32_t kind = 0; kind != 256; ++kind) {
        const auto callback = recording_word(recording_handlers_00e6fac0 + kind * 36u + 20u);
        if (callback != 0) reinterpret_cast<Callback>(callback)(kind, time);
    }
}

void __cdecl set_recorded_tick_005aa680(std::uint32_t tick) {
    recording_word(recording_tick_00e56d20) = count10_005cebb0(tick);
}
}
