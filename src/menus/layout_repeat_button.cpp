#include "layout_repeat_button.h"
#include "application_profile.h"
#include "menu_voice_lifecycle.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
using pump_detail::field;
namespace {
__declspec(naked) void __cdecl release_repeat_resource(void*) {
    __asm {
        push dword ptr [esp+4]
        call resource_manager_00611db0
        mov ecx, eax
        call ResourceManager::release_00612950
        _emit 0xc3
    }
}
}
__declspec(noinline) void* __fastcall initialize_repeat_button_sprite_005fed20(void* sprite, void*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t) {
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* original = sprite;
    const auto height = incoming[4];
    const auto y = incoming[1];
    const auto width = incoming[3];
    const auto x = incoming[0];
    initialize_view_resource_base_00614fd0(original, nullptr, x, y, width, height, 0, 0);
    const auto resource = incoming[2];
    field<void* const*>(original, 0) = layout_repeat_button_sprite_table_006f9238;
    field<std::uint32_t>(original, 0x47) = resource;
    return original;
}
__declspec(noinline) void __fastcall dispose_repeat_button_005ff3b0(void* control, void*) {
    auto* original = control;
    auto* resource = field<void*>(original, 0x1d3);
    field<void* const*>(original, 0) = layout_repeat_button_table_006f92a0;
    if (resource) release_repeat_resource(resource);
    resource = field<void*>(original, 0x1d7);
    if (resource) release_repeat_resource(resource);
    resource = field<void*>(original, 0x1cf);
    if (resource) release_repeat_resource(resource);
    resource = field<void*>(original, 0x1db);
    if (resource) release_repeat_resource(resource);
    auto* child = field<void*>(original, 0x12);
    if (child) {
        auto* table = field<const volatile std::uintptr_t*>(child, 0);
        reinterpret_cast<void*(__thiscall*)(void*, std::uint32_t)>(table[1])(child, 1);
    }
    field<void*>(original, 0x1d3) = nullptr;
    field<void*>(original, 0x1d7) = nullptr;
    field<void*>(original, 0x1cf) = nullptr;
    field<void*>(original, 0x1db) = nullptr;
    field<void*>(original, 0x12) = nullptr;
    field<std::uint8_t>(original, 0x16) = 0;
    dispose_multiline_base_005fdbe0(original, nullptr);
}
__declspec(noinline) std::uint32_t __fastcall apply_repeat_button_bitmap_005ff590(void* control, void*) {
    const auto pressed = field<std::uint8_t>(control, 0x1c6);
    const auto hovered = field<std::uint8_t>(control, 8);
    const auto index = static_cast<std::uint32_t>(pressed) * 2u | hovered;
    std::uint32_t resource = 0;
    switch (index) {
    case 0: case 2: resource = field<std::uint32_t>(control, 0x1cf); break;
    case 1: resource = field<std::uint32_t>(control, 0x1d7); break;
    case 3: resource = field<std::uint32_t>(control, 0x1d3); break;
    }
    const auto visible = field<std::uint8_t>(control, 0x8f);
    auto result = (index & 0xffffff00u) | visible;
    if (!visible) {
        result = field<std::uint32_t>(control, 0x1db);
        if (result) resource = result;
    }
    if (!resource) return result;
    const auto slot = field<std::uint32_t>(control, 0x1b2);
    auto* child = field<void*>(reinterpret_cast<void*>(slot), 0);
    auto* table = field<const volatile std::uintptr_t*>(child, 0);
    field<std::uint32_t>(child, 0x47) = resource;
    __asm {
        mov eax, slot
        mov ecx, child
        mov edx, table
        call dword ptr [edx+8]
        mov result, eax
    }
    return result;
}
__declspec(noinline) std::uint32_t __fastcall dispatch_repeat_button_event_005ff660(void* control, void*, const std::uint32_t* packet) {
    auto* original = control;
    auto* event = const_cast<std::uint32_t*>(packet);
    const auto kind = field<std::uint32_t>(event, 0);
    if (kind == 0xb0c) {
        const auto flags = field<std::uint32_t>(event, 0x10);
        if (flags & 2u) {
            field<std::uint8_t>(original, 0x1c6) = 1;
            apply_repeat_button_bitmap_005ff590(original, nullptr);
            auto* table = field<const volatile std::uintptr_t*>(original, 0);
            reinterpret_cast<std::uint32_t(__thiscall*)(void*, std::uint32_t)>(table[30])(original, field<std::uint32_t>(original, 0x1ba));
            notify_multiline_selection_005fdc00(original, nullptr, field<std::uint32_t>(original, 0x1b6));
            auto* sound = field<void*>(original, 0x17);
            if (sound && !field<std::uint8_t>(original, 0x1ad))
                play_menu_resource_sound_00619cc0(sound, nullptr, field<std::uint32_t>(original, 0x1b));
        }
        if (flags & 4u) {
            field<std::uint8_t>(original, 0x1c6) = 0;
            field<std::uint32_t>(original, 0x1c7) = 10;
            apply_repeat_button_bitmap_005ff590(original, nullptr);
        }
        return 0xf00d;
    }
    if (kind == 0xb0e) {
        tick_repeat_button_005ff610(original, nullptr);
        return 0xf00d;
    }
    return 0xf00e;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
