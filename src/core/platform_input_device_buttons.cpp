#include "platform_input.h"

namespace nr2003::core {
namespace {
volatile std::uint32_t& word(std::uintptr_t base, unsigned offset) { return *reinterpret_cast<volatile std::uint32_t*>(base + offset); }
}

// NR2003.exe 005D2AE0, 176 bytes. The mask filters buttons but not POV directions.
std::uint32_t __thiscall PlatformInputDevice::read_buttons_005d2ae0(std::uint32_t mask) {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    const auto buttons = word(base, 0xfe);
    auto bit = word(base, 0x102);
    std::uint32_t result = 0;
    for (std::uint32_t index = 0; index < buttons; ++index, ++bit) {
        const auto selected = 1u << (bit & 31);
        if ((mask & selected) && (*reinterpret_cast<volatile std::uint8_t*>(base + 0x38 + index) & 0x80)) result |= selected;
    }
    auto remaining = word(base, 0x10a);
    auto first = word(base, 0x10e);
    auto third = first + 2;
    auto position = base + 0x28;
    while (remaining != 0) {
        const auto angle = word(position, 0);
        std::uint32_t direction;
        if (angle <= 4500 || (angle > 31500 && angle <= 35999)) direction = first;
        else if (angle <= 13500) direction = third - 1;
        else if (angle <= 22500) direction = third;
        else if (angle <= 31500) direction = third + 1;
        else { first += 4; third += 4; position += 4; --remaining; continue; }
        result |= 1u << (direction & 31);
        first += 4;
        third += 4;
        position += 4;
        --remaining;
    }
    return result;
}

}
