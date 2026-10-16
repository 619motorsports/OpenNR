#include "layout_controls.h"
#include "../core/application.h"
#include "../core/series_profiles.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FA970..005FA9C2.
__declspec(noinline) void* __cdecl parse_layout_color_005fa970(void*, const char*) {
    struct Capture { const char* source; void* destination; std::uint32_t raw, alpha; std::uint32_t* incoming; }; volatile Capture saved;
    __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov saved.source, eax
    }
    saved.raw = 0;
    saved.alpha = 0xF;
    if (saved.source && *reinterpret_cast<const volatile char*>(saved.source)) {
        __asm {
            lea eax, [ebp+0Ch]
            mov saved.incoming, eax
        }
        // Failed conversion retains the actual incoming pointer bits as the color word.
        core::scan_006c4ac9(saved.source, layout_color_format_00755e44, saved.incoming);
        __asm {
            mov eax, dword ptr [ebp+0Ch]
            mov saved.raw, eax
        }
        saved.alpha = saved.raw << 4;
    }
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.destination, eax
    }
    field<std::uint8_t>(saved.destination, 3) = static_cast<std::uint8_t>(saved.alpha);
    field<std::uint8_t>(saved.destination, 0) = static_cast<std::uint8_t>(saved.raw >> 8);
    field<std::uint8_t>(saved.destination, 1) = static_cast<std::uint8_t>(saved.raw >> 16);
    field<std::uint8_t>(saved.destination, 2) = static_cast<std::uint8_t>(saved.raw >> 24);
    return saved.destination;
}

// NR2003.exe 00486B00..00486B1F.
__declspec(noinline) void* __fastcall initialize_layout_rectangle_00486b00(void* rectangle, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    struct Capture { void* rectangle; std::uint32_t top, left, right, bottom; }; volatile Capture saved;
    saved.rectangle = rectangle;
    __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov saved.top, eax
        mov eax, dword ptr [ebp+8]
        mov saved.left, eax
    }
    field<std::uint32_t>(saved.rectangle, 0) = saved.left;
    __asm {
        mov eax, dword ptr [ebp+10h]
        mov saved.right, eax
    }
    field<std::uint32_t>(saved.rectangle, 4) = saved.top;
    __asm {
        mov eax, dword ptr [ebp+14h]
        mov saved.bottom, eax
    }
    field<std::uint32_t>(saved.rectangle, 8) = saved.right;
    field<std::uint32_t>(saved.rectangle, 12) = saved.bottom;
    return saved.rectangle;
}

// NR2003.exe 00612040..006120D5.
__declspec(noinline) void* __fastcall load_layout_font_00612040(ResourceManager* manager, void*, const char* name) {
    struct Capture { ResourceManager* manager; const char* name; void* resource; std::uint32_t length; }; volatile Capture saved;
    saved.manager = manager;
    saved.name = name;
    if (!saved.name || !*reinterpret_cast<const volatile char*>(saved.name)) return nullptr;
    char buffer[256];
    buffer[0] = 0;
    auto address = reinterpret_cast<std::uint32_t>(saved.name);
    std::uint32_t remaining = 0xFFFFFFFFu;
    while (remaining) {
        auto value = *reinterpret_cast<const volatile char*>(address);
        --remaining;
        ++address;
        if (!value) break;
    }
    saved.length = ~remaining;
    address -= saved.length;
    auto destination = reinterpret_cast<std::uint32_t>(buffer);
    remaining = 0xFFFFFFFFu;
    while (remaining) {
        auto value = *reinterpret_cast<volatile char*>(destination);
        --remaining;
        ++destination;
        if (!value) break;
    }
    --destination;
    for (std::uint32_t count = saved.length >> 2; count; --count) {
        auto word = *reinterpret_cast<const volatile std::uint32_t*>(address);
        *reinterpret_cast<volatile std::uint32_t*>(destination) = word;
        address += 4u;
        destination += 4u;
    }
    for (std::uint32_t count = saved.length & 3u; count; --count) {
        auto value = *reinterpret_cast<const volatile std::uint8_t*>(address);
        *reinterpret_cast<volatile std::uint8_t*>(destination) = value;
        ++address;
        ++destination;
    }
    destination = reinterpret_cast<std::uint32_t>(buffer);
    remaining = 0xFFFFFFFFu;
    while (remaining) {
        auto value = *reinterpret_cast<volatile char*>(destination);
        --remaining;
        ++destination;
        if (!value) break;
    }
    auto suffix = *reinterpret_cast<const volatile std::uint32_t*>(layout_font_suffix_007565c4);
    auto tail = *reinterpret_cast<const volatile std::uint8_t*>(layout_font_suffix_tail_007565c8);
    --destination;
    *reinterpret_cast<volatile std::uint32_t*>(destination) = suffix;
    *reinterpret_cast<volatile std::uint8_t*>(destination + 4u) = tail;
    saved.resource = saved.manager->load_00612160(layout_font_directory_007565bc, buffer);
    if (!saved.resource || field<std::uint32_t>(saved.resource, 8) == 2) return saved.resource;
    saved.manager->release_00612950(saved.resource);
    return nullptr;
}

// NR2003.exe 005F9730..005F9810.
__declspec(noinline) std::uint32_t __fastcall translate_layout_text_005f9730(void*, void*, std::uint32_t, std::uint16_t*, std::uint32_t) {
    struct Capture { std::uint16_t* output; std::uint32_t identifier, capacity; std::int32_t count; }; volatile Capture saved;
    char buffer[0x1100];
    __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov saved.output, eax
    }
    if (!saved.output) return 0;
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.identifier, eax
    }
    if (!saved.identifier) {
        field<std::uint16_t>(saved.output, 0) = 0;
        return 1;
    }
    __asm {
        mov eax, dword ptr [ebp+10h]
        mov saved.capacity, eax
        lea ecx, buffer
        push eax
        push ecx
        mov eax, saved.identifier
        push eax
        call core::application_instance_005f50c0
        push eax
        call LoadStringA
        mov saved.count, eax
    }
    if (!saved.count) {
        if (!*reinterpret_cast<volatile std::uint8_t*>(layout_missing_text_enabled_00f72795)) {
            field<std::uint16_t>(saved.output, 0) = 0;
            return 0;
        }
        std::uint32_t i = 0;
        do {
            auto value = *reinterpret_cast<const volatile std::uint8_t*>(layout_missing_text_00755dec + i);
            reinterpret_cast<volatile std::uint8_t*>(buffer)[i] = value;
            ++i;
            if (!value) break;
        } while (true);
        std::uint32_t remaining = 0xFFFFFFFFu;
        auto cursor = reinterpret_cast<std::uint32_t>(buffer);
        while (remaining) {
            auto value = *reinterpret_cast<volatile std::uint8_t*>(cursor);
            --remaining;
            ++cursor;
            if (!value) break;
        }
        saved.count = static_cast<std::int32_t>(~remaining - 1u);
    }
    if (saved.count > 0) {
        std::uint32_t remaining = 0xFFFFFFFFu;
        auto cursor = reinterpret_cast<std::uint32_t>(buffer);
        while (remaining) {
            auto value = *reinterpret_cast<volatile std::uint8_t*>(cursor);
            --remaining;
            ++cursor;
            if (!value) break;
        }
        saved.capacity -= 1u;
        auto count = MultiByteToWideChar(0, 0, buffer, static_cast<int>(~remaining - 1u), reinterpret_cast<wchar_t*>(saved.output), static_cast<int>(saved.capacity));
        if (count) {
            field<std::uint16_t>(saved.output, static_cast<std::uint32_t>(count) * 2u) = 0;
            return 1;
        }
    }
    field<std::uint16_t>(saved.output, 0) = 0;
    return 0;
}
}
