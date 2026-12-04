#include "platform_input.h"
#include "application.h"

// === src/core/platform_input_devices.cpp ===
namespace nr2003::core {
namespace {
template<class T> volatile T& field(std::uintptr_t base, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(base + offset);
}
}

// NR2003.exe 005D27B0, 192 bytes. Test the masked shift before the original index bound.
void __thiscall PlatformInputDevice::calibrate_005d27b0(std::uint32_t* axes, std::uint32_t* buttons) {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    field<std::uint32_t>(base, 0xf6) = reinterpret_cast<std::uintptr_t>(axes);
    const auto occupied_axes = *reinterpret_cast<volatile std::uint32_t*>(axes);
    field<std::uint32_t>(base, 0xae) = 0;
    field<std::uint32_t>(base, 0xf2) = 0;
    for (;;) {
        const auto index = field<std::uint32_t>(base, 0xf2);
        if (!(occupied_axes & (1u << (index & 31))) || index >= 32) break;
        field<std::uint32_t>(base, 0xf2) = index + 1;
    }
    auto* const interface = reinterpret_cast<void*>(field<std::uint32_t>(base, 4));
    auto* const table = *static_cast<void***>(interface);
    using Enumerate = HRESULT (__stdcall*)(void*, BOOL (__stdcall*)(const void*, void*), void*, DWORD);
    reinterpret_cast<Enumerate>(table[4])(interface, input_axis_enumeration_005d2870, this, 2);
    field<std::uint32_t>(base, 0xfe) = 0;
    field<std::uint32_t>(base, 0x102) = 0;
    const auto occupied_buttons = *reinterpret_cast<volatile std::uint32_t*>(buttons);
    for (;;) {
        const auto index = field<std::uint32_t>(base, 0x102);
        if (!(occupied_buttons & (1u << (index & 31))) || index >= 32) break;
        field<std::uint32_t>(base, 0x102) = index + 1;
    }
    auto remaining = field<std::uint32_t>(base, 0xfa);
    auto index = field<std::uint32_t>(base, 0x102);
    while (remaining != 0) {
        if (index < 32) {
            const auto old = *reinterpret_cast<volatile std::uint32_t*>(buttons);
            *reinterpret_cast<volatile std::uint32_t*>(buttons) = old | (1u << (index & 31));
            const auto count = field<std::uint32_t>(base, 0xfe);
            ++index;
            field<std::uint32_t>(base, 0xfe) = count + 1;
        }
        --remaining;
    }
    field<std::uint8_t>(base, 0xa8) = 1;
}

// NR2003.exe 005D2870, 176 bytes. Retain the original unsigned-integer x87 conversion.
BOOL __stdcall input_axis_enumeration_005d2870(const void* object, void* context) {
    const auto base = reinterpret_cast<std::uintptr_t>(context);
    const auto source = reinterpret_cast<std::uintptr_t>(object);
    const auto capacity = field<std::uint32_t>(base, 0xaa);
    const auto mask_address = field<std::uint32_t>(base, 0xf6);
    const auto index = field<std::uint32_t>(base, 0xae);
    if (index >= capacity) return 0;
    field<std::uint32_t>(base, 0xb2 + index * 4) = field<std::uint32_t>(source, 0x14);
    const auto bit_index = field<std::uint32_t>(base, 0xf2) + index;
    field<std::uint32_t>(mask_address, 0) |= 1u << (bit_index & 31);
    const auto flags = field<std::uint8_t>(source, 0x1c);
    field<std::uint32_t>(base, 0x162 + index * 4) = 0;
    field<std::uint32_t>(base, 0x1a2 + index * 4) = 0;
    field<std::uint32_t>(base, 0x1e2 + index * 4) = 0;
    field<std::uint32_t>(base, 0x222 + index * 4) = 0;
    if (flags & 1) {
        const std::uint64_t sample = field<std::uint32_t>(source, 0x124);
        field<std::uint8_t>(base, 0x112 + index) = 1;
        field<float>(base, 0x122 + index * 4) = static_cast<float>(static_cast<std::int64_t>(sample));
    }
    field<std::uint32_t>(base, 0xae) = field<std::uint32_t>(base, 0xae) + 1;
    return 1;
}

// NR2003.exe 005D2920, 179 bytes. Reserve four button bits for each accepted POV control.
void __thiscall PlatformInputDevice::begin_poll_005d2920(std::uint32_t* buttons) {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    const auto occupied = *reinterpret_cast<volatile std::uint32_t*>(buttons);
    field<std::uint32_t>(base, 0x10a) = 0;
    field<std::uint32_t>(base, 0x10e) = 0;
    for (;;) {
        const auto index = field<std::uint32_t>(base, 0x10e);
        if (!(occupied & (1u << (index & 31))) || index >= 32) break;
        field<std::uint32_t>(base, 0x10e) = index + 1;
    }
    auto remaining = field<std::uint32_t>(base, 0x106);
    auto index = field<std::uint32_t>(base, 0x10e);
    auto middle = index + 2;
    while (remaining != 0) {
        if (index < 29) {
            const auto bits = (1u << ((middle - 1) & 31)) | (1u << ((middle + 1) & 31)) |
                (1u << (middle & 31)) | (1u << (index & 31));
            index += 4;
            const auto old = *reinterpret_cast<volatile std::uint32_t*>(buttons);
            const auto count = field<std::uint32_t>(base, 0x10a);
            *reinterpret_cast<volatile std::uint32_t*>(buttons) = old | bits;
            field<std::uint32_t>(base, 0x10a) = count + 1;
            middle += 4;
        }
        --remaining;
    }
    field<std::uint8_t>(base, 0xa9) = 1;
}

// NR2003.exe 005D29E0, 51 bytes. Reload the COM table between unacquire and release.
void __thiscall PlatformInputDevice::release_005d29e0() {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    auto* const interface = reinterpret_cast<void*>(field<std::uint32_t>(base, 4));
    if (interface) {
        auto* table = *reinterpret_cast<void** volatile*>(interface);
        using Unacquire = HRESULT (__stdcall*)(void*);
        reinterpret_cast<Unacquire>(table[8])(interface);
        table = *reinterpret_cast<void** volatile*>(interface);
        using Release = ULONG (__stdcall*)(void*);
        reinterpret_cast<Release>(table[2])(interface);
        field<std::uint32_t>(base, 4) = 0;
    }
    field<std::uint32_t>(base, 0xae) = 0;
    field<std::uint8_t>(base, 0xa8) = 0;
    field<std::uint8_t>(base, 0xa9) = 0;
}

}

// === src/core/platform_input_device_query.cpp ===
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
    const auto state_hr = reinterpret_cast<State>(table(interface)[9])(interface, 0x50, reinterpret_cast<void*>(base + 0x58));
    bool state_ready = (state_hr == 0);
    if (!state_ready &&
        (static_cast<std::uint32_t>(state_hr) == 0x8007000cu ||
         static_cast<std::uint32_t>(state_hr) == 0x8007001eu ||
         static_cast<std::uint32_t>(state_hr) == 0x80070005u)) {
        // Deferred foreground acquire: seed neutral DIJOYSTATE ([1000..25000] midpoint 13000,
        // centered POVs 0xffffffff, released buttons 0) until poll_005d2a20 acquires on focus.
        for (unsigned i = 0; i < 8; ++i) word(base, 0x58 + i * 4) = 13000u;
        for (unsigned i = 8; i < 12; ++i) word(base, 0x58 + i * 4) = 0xffffffffu;
        for (unsigned i = 12; i < 20; ++i) word(base, 0x58 + i * 4) = 0u;
        state_ready = true;
    }
    if (state_ready) {
        for (unsigned i = 0; i < 20; ++i) word(base, 8 + i * 4) = word(base, 0x58 + i * 4);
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
    if (!interface) return;
    using Poll = HRESULT (__stdcall*)(void*);
    reinterpret_cast<Poll>(table(interface)[25])(interface);
    using State = HRESULT (__stdcall*)(void*, DWORD, void*);
    auto result = reinterpret_cast<State>(table(interface)[9])(interface, 0x50, reinterpret_cast<void*>(base + 8));
    if (result == 0) {
        // Keep the fallback DIJOYSTATE (+0x58) synced to live hardware so a transient
        // poll failure never snaps a 0..65535 raw wheel back to the 13000 startup seed.
        for (unsigned index = 0; index < 20; ++index) word(base, 0x58 + index * 4) = word(base, 8 + index * 4);
        return;
    }
    if (static_cast<std::uint32_t>(result) == 0x8007001eu ||
        static_cast<std::uint32_t>(result) == 0x8007000cu ||
        static_cast<std::uint32_t>(result) == 0x80070005u) {
        auto* const current = reinterpret_cast<void*>(word(base, 4));
        using Acquire = HRESULT (__stdcall*)(void*);
        // Stock 005D2A20: never downgrade SetCooperativeLevel to DISCL_NONEXCLUSIVE here!
        // DirectInput Force Feedback (CreateEffect) requires DISCL_EXCLUSIVE; E_ACCESSDENIED
        // (0x80070005) while unfocused is transient and clears automatically once focused.
        const auto acq = reinterpret_cast<Acquire>(table(current)[7])(current);
        if (acq == 0 || acq == 1) {
            reinterpret_cast<Poll>(table(current)[25])(current);
            result = reinterpret_cast<State>(table(current)[9])(current, 0x50, reinterpret_cast<void*>(base + 8));
            if (result == 0) {
                for (unsigned index = 0; index < 20; ++index) word(base, 0x58 + index * 4) = word(base, 8 + index * 4);
                return;
            }
        }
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
