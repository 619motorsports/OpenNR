#include "platform_input.h"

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
        auto* const destination = reinterpret_cast<void*>(base + 0x122 + index * 4);
        __asm {
            mov eax, destination
            fild qword ptr sample
            fstp dword ptr [eax]
        }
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
