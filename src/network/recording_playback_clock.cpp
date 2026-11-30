#include "recording_playback.h"
#include "core/game_background.h"

namespace nr2003::network {
// Main 005AA900: read the two dwords published by 005036A0, low first.
std::uint64_t __cdecl recorded_deadline_005aa900() {
    const auto low = recording_word(recording_deadline_00e6fa74);
    const auto high = recording_word(recording_deadline_00e6fa74 + 4u);
    return (static_cast<std::uint64_t>(high) << 32) | low;
}

void __cdecl update_recording_deadline_005036a0() {
    const auto wake = core::game_wake_0055a640();
    recording_word(recording_deadline_00e6fa74) = static_cast<std::uint32_t>(wake);
    const auto reciprocal = recording_byte(reinterpret_cast<std::uintptr_t>(recording_reciprocal_00b8e5ae));
    recording_word(recording_deadline_00e6fa74 + 4u) = static_cast<std::uint32_t>(wake >> 32);
    if (reciprocal == 0) return;
    const auto cycles = cycles_per_game_tick_005f7bd0();
    const auto speed = recording_word(recording_speed_00b8e5aa);
    const auto sign = static_cast<std::int32_t>(speed) < 0 ? 0xffffffffu : 0u;
    const auto factor = static_cast<std::int32_t>(((speed ^ sign) - sign) - 1u);
    const auto product = cycles * static_cast<std::uint64_t>(static_cast<std::int64_t>(factor));
    const auto low = recording_word(recording_deadline_00e6fa74);
    const auto sum = static_cast<std::uint64_t>(low) + static_cast<std::uint32_t>(product);
    const auto high = recording_word(recording_deadline_00e6fa74 + 4u);
    recording_word(recording_deadline_00e6fa74) = static_cast<std::uint32_t>(sum);
    recording_word(recording_deadline_00e6fa74 + 4u) = high + static_cast<std::uint32_t>(product >> 32) + static_cast<std::uint32_t>(sum >> 32);
}
}
