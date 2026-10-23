#include "layout_slider.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
using pump_detail::field;
__declspec(noinline) void* __fastcall initialize_multiline_base_cursor_005fdbb0(void* control, void*, LayoutCursor* cursor) {
    auto* original = control;
    initialize_layout_button_base_0061abf0(original, nullptr, cursor);
    field<std::uint32_t>(original, 0x1ae) = 0;
    field<void* const*>(original, 0) = layout_multiline_base_table_006f9010;
    return original;
}
__declspec(noinline) void* __fastcall initialize_layout_control_005fe3f0(void* control, void*, LayoutCursor*) {
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* original = control;
    auto* cursor = reinterpret_cast<LayoutCursor*>(incoming[0]);
    initialize_multiline_base_cursor_005fdbb0(original, nullptr, cursor);
    auto* record = field<char*>(cursor, 4);
    field<std::uint32_t>(original, 0x1bc) = 0;
    const auto orientation = field<std::uint32_t>(record, 0x441);
    const auto upper = field<std::uint32_t>(record, 0x439);
    field<std::uint32_t>(original, 0x1c0) = 0;
    field<void*>(original, 0x1d0) = static_cast<char*>(original) + 0x12;
    const auto lower = field<std::uint32_t>(record, 0x435);
    field<void* const*>(original, 0) = layout_slider_table_006f91a0;
    field<std::uint32_t>(original, 0x1bc) = lower;
    field<std::uint32_t>(original, 0x1c8) = lower;
    field<std::uint32_t>(original, 0x1c4) = lower;
    const auto step = field<std::uint32_t>(record, 0x43d);
    field<std::uint8_t>(original, 0x16) = 0;
    field<std::uint8_t>(original, 0x1b2) = 0;
    field<std::uint8_t>(original, 0x1b3) = 0;
    field<std::uint32_t>(original, 0x1b4) = orientation;
    field<std::uint32_t>(original, 0x1c0) = upper;
    field<std::uint32_t>(original, 0x1cc) = step ? step : 1;
    void* child = nullptr;
    if (mem_allocate_005cfce4(reinterpret_cast<void**>(const_cast<std::uint32_t*>(incoming)), 0x69) && incoming[0]) {
        child = initialize_slider_sprite_005fdf70(reinterpret_cast<void*>(incoming[0]), nullptr,
            field<std::uint32_t>(record, 0x104), field<std::uint32_t>(record, 0x108),
            field<std::uint32_t>(record, 0x10c), field<std::uint32_t>(record, 0x110),
            reinterpret_cast<std::uintptr_t>(record + 0x1cc), reinterpret_cast<std::uintptr_t>(record + 0x250),
            reinterpret_cast<std::uintptr_t>(record + 0x20e), orientation);
    }
    field<void*>(original, 0x12) = child;
    if (child) {
        auto* table = field<const volatile std::uintptr_t*>(child, 0);
        if (static_cast<std::uint8_t>(reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(table[10])(child))) {
            field<std::uint8_t>(original, 0x16) = 1;
            return original;
        }
        table = field<const volatile std::uintptr_t*>(child, 0);
        reinterpret_cast<void*(__thiscall*)(void*, std::uint32_t)>(table[1])(child, 1);
        field<void*>(original, 0x12) = nullptr;
    }
    return original;
}
__declspec(noinline) void __fastcall dispose_layout_slider_005fe630(void* control, void*) {
    auto* original = control;
    const auto owned = field<std::uint8_t>(original, 0x16);
    field<void* const*>(original, 0) = layout_slider_table_006f91a0;
    if (owned) {
        auto* child = field<void*>(original, 0x12);
        if (child) {
            auto* table = field<const volatile std::uintptr_t*>(child, 0);
            reinterpret_cast<void*(__thiscall*)(void*, std::uint32_t)>(table[1])(child, 1);
        }
        field<void*>(original, 0x12) = nullptr;
    }
    dispose_multiline_base_005fdbe0(original, nullptr);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
