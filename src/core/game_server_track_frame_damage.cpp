#include "game_server_track_frame.h"
#include <intrin.h>

namespace nr2003::core {

// Main 0054B550, 22 bytes. Read the argument home only after the active gate.
__declspec(noinline) void __thiscall TrackFrameDamage::copy_accumulator_0054b550(void*) {
    const auto self = reinterpret_cast<std::uint32_t>(this);
    if ((*reinterpret_cast<const volatile std::uint32_t*>(self + 12u) & 0x02000000u) == 0) return;
    const auto* home = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto source = *home;
    const auto value = *reinterpret_cast<const volatile std::uint32_t*>(source + 100u);
    *reinterpret_cast<volatile std::uint32_t*>(self + 100u) = value;
}

}
