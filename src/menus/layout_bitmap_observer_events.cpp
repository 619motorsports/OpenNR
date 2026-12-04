#include "layout_bitmap_observer.h"
#include "layout_multiline_events.h"
#include "layout_control_state.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 0061AF40..0061B0EA.
std::uint32_t __fastcall dispatch_bitmap_observer_0061af40(void* control, void*, const std::uint32_t* event) {
    auto* ev = const_cast<std::uint32_t*>(event);
    const auto kind = field<std::uint32_t>(ev, 0);
    if (kind == 0xB0C) {
        auto* child = field<void*>(control, 0x12);
        const auto event_y = field<std::uint32_t>(ev, 8);
        const auto child_y = field<std::uint32_t>(child, 0xC);
        const auto scale = field<std::uint32_t>(control, 0x1C6);
        // Native signed division follows wrapping coordinate subtraction.
        auto y = static_cast<std::int32_t>(event_y - child_y) / static_cast<std::int32_t>(scale);
        const auto child_x = field<std::uint32_t>(child, 8);
        auto filter = field<std::uint32_t(__cdecl*)(volatile std::uint32_t*)>(control, 0x1BA);
        volatile std::uint32_t point[2];
        point[1] = static_cast<std::uint32_t>(y);
        point[0] = static_cast<std::uint32_t>(static_cast<std::int32_t>(field<std::uint32_t>(ev, 4) - child_x) / static_cast<std::int32_t>(scale));
        if (filter) filter(point);
        const std::uint32_t px = point[0];
        const std::uint32_t py = point[1];
        const std::uint32_t flags = field<std::uint32_t>(ev, 0x10);
        const std::uint32_t masks[] = {2, 4, 8, 16};
        const std::uint32_t slots[] = {0x10, 0x18, 0x14, 0x1C};
        for (std::uint32_t index = 0; index != 4; ++index) {
            if (flags & masks[index]) {
                auto* observer = field<void*>(control, 0x1AD);
                if (observer) {
                    auto* table = field<const volatile std::uintptr_t*>(observer, 0);
                    const auto result = reinterpret_cast<std::uint32_t(__thiscall*)(void*, std::uint32_t, std::uint32_t, void*)>(table[slots[index] / 4])(observer, px, py, control);
                    if (static_cast<std::uint8_t>(result)) {
                        auto* current = field<const volatile std::uintptr_t*>(control, 0);
                        reinterpret_cast<void(__thiscall*)(void*)>(current[0x70 / 4])(control);
                    }
                }
            }
        }
        if (flags & 1u) {
            auto* observer = field<void*>(control, 0x1AD);
            if (observer && field<std::uint8_t>(control, 0x1CA)) {
                auto* table = field<const volatile std::uintptr_t*>(observer, 0);
                const auto result = reinterpret_cast<std::uint32_t(__thiscall*)(void*, std::uint32_t, std::uint32_t, void*)>(table[8])(observer, px, py, control);
                if (static_cast<std::uint8_t>(result)) {
                    auto* current = field<const volatile std::uintptr_t*>(control, 0);
                    reinterpret_cast<void(__thiscall*)(void*)>(current[0x70 / 4])(control);
                }
                field<std::uint8_t>(control, 0x1CA) = 0;
            }
        }
        return 0xF00D;
    }
    if (kind == 0xB0B) {
        auto handler = field<std::uint32_t(__cdecl*)(std::uint32_t)>(control, 0x1BE);
        if (handler && static_cast<std::uint8_t>(handler(field<std::uint32_t>(ev, 4)))) return 0xF00D;
    } else if (kind == 0xB0E) {
        auto* observer = field<void*>(control, 0x1AD);
        if (observer && field<std::uint32_t>(control, 0x1B1)) {
            auto* table = field<const volatile std::uintptr_t*>(observer, 0);
            const auto result = reinterpret_cast<std::uint32_t(__thiscall*)(void*, void*)>(table[3])(observer, control);
            if (static_cast<std::uint8_t>(result)) {
                auto* current = field<const volatile std::uintptr_t*>(control, 0);
                reinterpret_cast<void(__thiscall*)(void*)>(current[0x70 / 4])(control);
            }
            return 0xF00D;
        }
    }
    return 0xF00E;
}

// Main 0061AEE0.
std::uint32_t __fastcall set_bitmap_observer_0061aee0(void* control, void*, void* observer) {
    auto* prev = field<void*>(control, 0x1AD);
    if (prev) {
        auto* table = field<const volatile std::uintptr_t*>(prev, 0);
        reinterpret_cast<void(__thiscall*)(void*, void*)>(table[2])(prev, control);
    }
    field<void*>(control, 0x1AD) = observer;
    if (observer) {
        auto* table = field<const volatile std::uintptr_t*>(observer, 0);
        reinterpret_cast<void(__thiscall*)(void*, void*)>(table[1])(observer, control);
    }
    if (field<std::uint8_t>(control, 8) != 0) {
        auto* active = field<void*>(control, 0x1AD);
        if (active) {
            auto* table = field<const volatile std::uintptr_t*>(active, 0);
            const auto value = reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(table[0])(active);
            return route_view_value_0060e960(value);
        }
    }
    return 0;
}

// Main 0061AF30.
std::uint32_t __fastcall refresh_bitmap_observer_0061af30(void* control, void*) {
    return apply_control_child_configuration_00609d40(control, nullptr);
}

// Main 0061B0F0.
std::uint32_t __fastcall activate_bitmap_observer_0061b0f0(void* control, void*) {
    if (field<std::uint8_t>(control, 8) != 0) return 1;
    field<std::uint8_t>(control, 8) = 1;
    field<std::uint32_t>(control, 0x1B5) = current_view_value_0060e980();
    auto* observer = field<void*>(control, 0x1AD);
    if (!observer) return 0;
    auto* table = field<const volatile std::uintptr_t*>(observer, 0);
    const auto value = reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(table[0])(observer);
    route_view_value_0060e960(value);
    table = field<const volatile std::uintptr_t*>(observer, 0);
    reinterpret_cast<void(__thiscall*)(void*)>(table[0x24 / 4])(observer);
    table = field<const volatile std::uintptr_t*>(observer, 0);
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(table[0])(observer);
}

// Main 0061B140.
std::uint32_t __fastcall deactivate_bitmap_observer_0061b140(void* control, void*) {
    if (field<std::uint8_t>(control, 8) != 1) return 0;
    auto* observer = field<void*>(control, 0x1AD);
    field<std::uint8_t>(control, 8) = 0;
    if (observer) {
        auto* table = field<const volatile std::uintptr_t*>(observer, 0);
        reinterpret_cast<void(__thiscall*)(void*)>(table[0x28 / 4])(observer);
    }
    const auto saved_value = field<std::uint32_t>(control, 0x1B5);
    if (saved_value) return route_view_value_0060e960(saved_value);
    return 0;
}

// Main 0061B1F0.
std::uint32_t __fastcall bind_bitmap_observer_view_0061b1f0(void* control, void*, std::uint32_t view) {
    bind_layout_event_view_00609d10(control, nullptr, view);
    return register_layout_allocation_00609e60(control, nullptr);
}
}
