#include "application_profile.h"
#include "../network/session_queues.h"

namespace nr2003::menus {
// NR2003.exe 005CFFF0..005D0020.
__declspec(noinline) void __cdecl clear_profile_input_state_005cfff0() {
    auto buttons = *reinterpret_cast<volatile std::uint32_t*>(profile_input_buttons_00f5d1ac);
    *reinterpret_cast<volatile std::uint8_t*>(profile_input_flag_00f5d1a8) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(profile_input_buttons_00f5d1ac) = buttons & 0xFFC0FFFFu;
    auto* key = reinterpret_cast<volatile std::uint32_t*>(profile_input_keys_00f5cd90);
    for (std::uint32_t i = 0; i < 256; ++i) {
        auto value = key[i];
        key[i] = value & 0xFE00FFFDu;
    }
}

// NR2003.exe 005D0030..005D0048.
__declspec(noinline) void __cdecl drain_profile_input_005d0030() {
    auto used = network::ring_used_005cfcde(profile_input_ring_00f5d194);
    network::ring_advance_tail_005cff6c(profile_input_ring_00f5d194, used);
}

// NR2003.exe 005D0050..005D0059.
__declspec(noinline) void __cdecl clear_profile_input_005d0050() {
    clear_profile_input_state_005cfff0();
    drain_profile_input_005d0030();
}
}
