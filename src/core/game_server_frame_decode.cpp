#include "game_server_frame_decode.h"
#include <intrin.h>

namespace nr2003::core {
// Main 005A2D70..005A2DA7. Capture the input home before the output home.
#pragma runtime_checks("", off)
__declspec(noinline) std::uint32_t __cdecl decode_extended_frame_005a2d70(void*, const void*) {
    using Word = std::uint32_t;
    const auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word input = homes[1];
    const Word output = homes[0];
    const Word bank = *reinterpret_cast<const volatile Word*>(input + 0x38u);
    *reinterpret_cast<volatile Word*>(output + 0x54u) = bank;
    forward_track_position_005f5a30(reinterpret_cast<void*>(output), reinterpret_cast<const void*>(input + 4u));
    write_track_quaternion_005f5a60(reinterpret_cast<void*>(output), reinterpret_cast<const void*>(input + 0x10u));
    return set_track_velocity_005f5ac0(output, reinterpret_cast<const void*>(input + 0x20u), reinterpret_cast<const void*>(input + 0x2cu));
}

// Original five-byte tail glue; no additional recovered-function credit.
#pragma optimize("gty", on)
__declspec(noinline) void __cdecl forward_track_position_005f5a30(void* output, const void* input) {
    write_track_position_005f58d0(output, input);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
}
