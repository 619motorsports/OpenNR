#include "core/window_input_startup.h"
#include "core/input_key_transitions.h"
#include "core/crt_strings.h"
#include "menus/window_services.h"
#include "network/rts_ring.h"

namespace nr2003::core {

extern std::uint8_t game_foreground_ring_00c0751c[];
extern std::uint8_t game_foreground_ring_storage_00c06ef8[];

namespace {

// NR2003.exe 005D01D0: a consumed word whose key bits are zero also ends this drain.
std::uint32_t take_profile_key_005d01d0(std::uint32_t& modifiers) {
    auto* ring = menus::profile_input_ring_00f5d194;
    if (ringbufUsed(ring) <= 0) return 0;
    std::uint32_t word;
    ringbufRead(&word, 1, ring);
    modifiers = word & 0x01FF0000u;
    return word & 0xFE00FFFFu;
}
} // namespace

// 005D19A0: only the second stack argument is used.
__declspec(noinline) std::uint32_t __cdecl key_from_windows_name_005d19a0(WPARAM, LPARAM key_data) {
    return input::key_from_windows_name<compare_strings_006c6530>(key_data);
}

// 005D1840: the x86 caller tests AL only.
__declspec(noinline) bool __cdecl suppress_key_translation_005d1840(const MSG* message) {
    return input::suppress_key_translation<key_from_windows_name_005d19a0>(message,
        reinterpret_cast<const volatile std::uint32_t*>(input_previous_event_00f5c988));
}

// 0060FDA0: drain the calling thread's unfiltered queue; dispatch every removed message.
__declspec(noinline) void __cdecl pump_foreground_messages_0060fda0() {
    input::pump_foreground_messages<suppress_key_translation_005d1840>();
}

// NR2003.exe 0055D1B7, in the 0055D0E0 background initialization sequence.
void __cdecl initialize_game_foreground_ring_0055d1b7() {
    ringbufInit(game_foreground_ring_00c0751c, 128, 4, game_foreground_ring_storage_00c06ef8);
}

// NR2003.exe 0061A7B0: transfer pointer, key, and gameplay records in that order.
__declspec(noinline) void __cdecl transfer_foreground_events_0061a7b0(void* gameplay_ring) {
    auto* output = menus::view_input_ring_00f77c20;
    auto* pointer_ring = menus::foreground_input_ring_00f75154;
    // All three phases reuse this packet. Native key records write words 0–2 only;
    // gameplay records write words 0–1 only. The ring copies all five raw words.
    std::uint32_t event[5];
    while (ringbufUsed(pointer_ring) > 0) {
        ringbufRead(event, 1, pointer_ring);
        if (ringbufAvail(output) > 0) ringbufWrite(output, 1, event);
    }
    std::uint32_t modifiers;
    for (auto key = take_profile_key_005d01d0(modifiers); key; key = take_profile_key_005d01d0(modifiers)) {
        event[0] = 0xB0B;
        event[1] = key;
        event[2] = modifiers;
        if (ringbufAvail(output) > 0) ringbufWrite(output, 1, event);
    }
    while (ringbufUsed(gameplay_ring) > 0) {
        ringbufRead(&event[1], 1, gameplay_ring);
        event[0] = 0xB0D;
        if (ringbufAvail(output) > 0) ringbufWrite(output, 1, event);
    }
}

} // namespace nr2003::core
