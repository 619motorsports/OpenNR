#include "platform_input.h"

namespace nr2003::core {
namespace {
volatile std::uint32_t& word(std::uintptr_t base, unsigned offset) { return *reinterpret_cast<volatile std::uint32_t*>(base + offset); }
void** table(void* interface) { return *reinterpret_cast<void** volatile*>(interface); }
}

// NR2003.exe 005D2710, 154 bytes. GetCaps fills a partially initialized forty-four-byte stack record.
std::uint32_t __thiscall PlatformInputDevice::initialize_005d2710(void* interface) {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    auto* const first_table = table(interface);
    *reinterpret_cast<volatile std::uint8_t*>(base + 0xa8) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(base + 0xa9) = 0;
    word(base, 4) = reinterpret_cast<std::uintptr_t>(interface);
    using Poll = HRESULT (__stdcall*)(void*);
    reinterpret_cast<Poll>(first_table[25])(interface);
    using State = HRESULT (__stdcall*)(void*, DWORD, void*);
    if (reinterpret_cast<State>(table(interface)[9])(interface, 0x50, reinterpret_cast<void*>(base + 0x58)) == 0) {
        auto* const current = reinterpret_cast<void*>(word(base, 4));
        std::uint32_t caps[11];
        caps[0] = 0x2c;
        using Caps = HRESULT (__stdcall*)(void*, void*);
        if (reinterpret_cast<Caps>(table(current)[3])(current, caps) == 0) {
            const auto buttons = *reinterpret_cast<volatile std::uint32_t*>(caps + 4);
            const auto pov = *reinterpret_cast<volatile std::uint32_t*>(caps + 5);
            word(base, 0xfa) = buttons;
            const auto axes = *reinterpret_cast<volatile std::uint32_t*>(caps + 3);
            word(base, 0xaa) = axes;
            word(base, 0x106) = pov;
            if (axes > 16) word(base, 0xaa) = 16;
            return 1;
        }
    }
    word(base, 0xae) = 0;
    return 0;
}

// NR2003.exe 005D2A20, 94 bytes. Failed reads copy the saved twenty-DWORD state after the original optional acquire.
void __thiscall PlatformInputDevice::poll_005d2a20(std::uint32_t) {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    auto* const interface = reinterpret_cast<void*>(word(base, 4));
    using Poll = HRESULT (__stdcall*)(void*);
    reinterpret_cast<Poll>(table(interface)[25])(interface);
    using State = HRESULT (__stdcall*)(void*, DWORD, void*);
    const auto result = reinterpret_cast<State>(table(interface)[9])(interface, 0x50, reinterpret_cast<void*>(base + 8));
    if (result == 0) return;
    if (static_cast<std::uint32_t>(result) == 0x8007001e || static_cast<std::uint32_t>(result) == 0x8007000c) {
        auto* const current = reinterpret_cast<void*>(word(base, 4));
        using Acquire = HRESULT (__stdcall*)(void*);
        reinterpret_cast<Acquire>(table(current)[7])(current);
    }
    for (unsigned index = 0; index < 20; ++index) word(base, 8 + index * 4) = word(base, 0x58 + index * 4);
}

// NR2003.exe 005D2A80, 81 bytes. A selected minus-one sample is stored before its zero replacement.
void __thiscall PlatformInputDevice::read_axes_005d2a80(std::uint32_t* output, std::uint32_t mask) {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    auto remaining = word(base, 0xae);
    auto index = word(base, 0xf2);
    auto mapping = base + 0xb2;
    while (remaining != 0) {
        if (mask & (1u << (index & 31))) {
            const auto offset = word(mapping, 0);
            const auto value = word(base, offset + 8);
            auto* const destination = reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(output) + index * 4);
            *destination = value;
            if (value == 0xffffffffu) *destination = 0;
        }
        ++index;
        mapping += 4;
        --remaining;
    }
}

}
