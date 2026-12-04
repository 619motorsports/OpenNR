#include "platform_input.h"

namespace nr2003::core {
namespace {
volatile std::uint32_t& word(std::uintptr_t base, unsigned offset) { return *reinterpret_cast<volatile std::uint32_t*>(base + offset); }
}

// NR2003.exe 005D2600, 112 bytes. The legacy fallback ignores the requested mask and reads the second joystick first.
std::uint32_t __thiscall PlatformInputContext::query_buttons_005d2600(std::uint32_t mask) {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    refresh_005d2670(mask);
    std::uint32_t result = 0, index = 0;
    auto count = word(base, 0x1314);
    auto device = base + 4;
    while (index < count) {
        result |= reinterpret_cast<PlatformInputDevice*>(device)->read_buttons_005d2ae0(mask);
        count = word(base, 0x1314);
        ++index;
        device += 0x262;
    }
    if (count == 0 && windows_version_005cfeb2() >= 3) {
        const auto second = word(base, 0x1338);
        const auto first = word(base, 0x1328);
        result |= ((second & 15) << 4) | (first & 15);
    }
    return result;
}

}
