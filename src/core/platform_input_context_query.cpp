#include "platform_input.h"
#include "network/socket_startup.h"
#include <mmsystem.h>

namespace nr2003::core {
namespace {
volatile std::uint32_t& word(std::uintptr_t base, unsigned offset) { return *reinterpret_cast<volatile std::uint32_t*>(base + offset); }
}

// NR2003.exe 005D2450, 73 bytes. The receiver count is read again after the device initializer.
std::uint32_t __thiscall PlatformInputContext::add_device_005d2450(void* interface) {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    const auto count = word(base, 0x1314);
    if (count >= 8) return 0;
    auto* const device = reinterpret_cast<PlatformInputDevice*>(base + count * 0x262 + 4);
    if (device->initialize_005d2710(interface) != 1) return 0;
    word(base, 0x1314) = word(base, 0x1314) + 1;
    return 1;
}

// NR2003.exe 005D2670, 132 bytes. Failed legacy joystick queries do not change the tick-cache update.
void __thiscall PlatformInputContext::refresh_005d2670(std::uint32_t mask) {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    const auto tick = static_cast<std::uint32_t>(nr2003::network::interrupt_count_005f7cd0());
    if (tick == word(base, 0x1318)) return;
    auto count = word(base, 0x1314);
    std::uint32_t index = 0;
    auto device = base + 4;
    while (index < count) {
        reinterpret_cast<PlatformInputDevice*>(device)->poll_005d2a20(mask);
        count = word(base, 0x1314);
        ++index;
        device += 0x262;
    }
    if (count == 0 && windows_version_005cfeb2() >= 3) {
        joyGetPos(0, reinterpret_cast<JOYINFO*>(base + 0x131c));
        joyGetPos(1, reinterpret_cast<JOYINFO*>(base + 0x132c));
    }
    word(base, 0x1318) = tick;
}

// NR2003.exe 005D2560, 149 bytes. The legacy no-device fallback writes four outputs regardless of the requested mask.
void __thiscall PlatformInputContext::query_axes_005d2560(std::uint32_t* output, std::uint32_t mask) {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    refresh_005d2670(mask);
    for (unsigned index = 0; index < 32; ++index)
        if (mask & (1u << index)) *reinterpret_cast<volatile std::uint32_t*>(output + index) = 0xffffffffu;
    auto count = word(base, 0x1314);
    std::uint32_t index = 0;
    auto device = base + 4;
    while (index < count) {
        reinterpret_cast<PlatformInputDevice*>(device)->read_axes_005d2a80(output, mask);
        count = word(base, 0x1314);
        ++index;
        device += 0x262;
    }
    if (count == 0 && windows_version_005cfeb2() >= 3) {
        const auto first = word(base, 0x131c);
        const auto second = word(base, 0x1320);
        const auto third = word(base, 0x132c);
        *reinterpret_cast<volatile std::uint32_t*>(output) = first;
        const auto fourth = word(base, 0x1330);
        *reinterpret_cast<volatile std::uint32_t*>(output + 1) = second;
        *reinterpret_cast<volatile std::uint32_t*>(output + 2) = third;
        *reinterpret_cast<volatile std::uint32_t*>(output + 3) = fourth;
    }
}

}
