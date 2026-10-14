#include "platform_input.h"

namespace nr2003::core {

// NR2003.exe 005D24A0, 124 bytes. Each native device call can change the unsigned loop bound.
void __thiscall PlatformInputContext::prepare_005d24a0() {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    auto* const count = reinterpret_cast<const volatile std::uint32_t*>(base + 0x1314);
    std::uint32_t first = 0, second = 0;
    std::uint32_t index = 0;
    auto device = base + 4;
    auto limit = *count;
    while (index < limit) {
        reinterpret_cast<PlatformInputDevice*>(device)->calibrate_005d27b0(&first, &second);
        limit = *count;
        ++index;
        device += 0x262;
    }
    limit = *count;
    index = 0;
    device = base + 4;
    while (index < limit) {
        reinterpret_cast<PlatformInputDevice*>(device)->begin_poll_005d2920(&second);
        limit = *count;
        ++index;
        device += 0x262;
    }
}

// NR2003.exe 005D2520, 58 bytes.
void __thiscall PlatformInputContext::release_005d2520() {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    auto* const count = reinterpret_cast<volatile std::uint32_t*>(base + 0x1314);
    std::uint32_t index = 0;
    auto device = base + 4;
    auto limit = *count;
    while (index < limit) {
        reinterpret_cast<PlatformInputDevice*>(device)->release_005d29e0();
        limit = *count;
        ++index;
        device += 0x262;
    }
    *count = 0;
}

}
