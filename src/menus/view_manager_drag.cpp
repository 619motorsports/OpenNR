#include "view_manager_pump.h"
#include "view_tables.h"
#include "../core/task_state_exchange.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 00613800..0061381D.
__declspec(noinline) std::uint8_t __fastcall query_view_drag_00613800(void* resource, void*, std::int32_t x, std::int32_t y) {
    auto* receiver = field<void*>(resource, 0xA);
    auto* rectangle = static_cast<std::uint8_t*>(field<void*>(resource, 4)) + 8;
    auto* table = field<const volatile std::uintptr_t*>(receiver, 0);
    using Query = std::uint8_t(__thiscall*)(void*, std::int32_t, std::int32_t, void*);
    return reinterpret_cast<Query>(table[0x6C / 4])(receiver, x, y, rectangle);
}

// NR2003.exe 00613820..0061383D.
__declspec(noinline) std::uint8_t __fastcall query_view_close_00613820(void* resource, void*, std::int32_t x, std::int32_t y) {
    auto* receiver = field<void*>(resource, 0xA);
    auto* rectangle = static_cast<std::uint8_t*>(field<void*>(resource, 4)) + 8;
    auto* table = field<const volatile std::uintptr_t*>(receiver, 0);
    using Query = std::uint8_t(__thiscall*)(void*, std::int32_t, std::int32_t, void*);
    return reinterpret_cast<Query>(table[0x68 / 4])(receiver, x, y, rectangle);
}

// NR2003.exe 0060FC60..0060FC70. Incoming manager is unused.
__declspec(noinline) void __fastcall move_view_object_bridge_0060fc60(ViewManager*, void*, void* resource, std::uint32_t* point) {
    auto* table = field<const volatile std::uintptr_t*>(resource, 0);
    reinterpret_cast<void(__thiscall*)(void*, std::uint32_t*)>(table[9])(resource, point);
}

// NR2003.exe 0060EA60..0060EA7F. Arguments are captured after the first getter.
__declspec(noinline) void __cdecl move_view_object_0060ea60(void* resource, std::uint32_t* point) {
    if (!get_view_manager_0060ebc0()) return;
    struct Capture { void* resource; std::uint32_t* point; };
    volatile Capture saved;
    __asm {
        mov eax, dword ptr [ebp+12]
        mov saved.point, eax
        mov eax, dword ptr [ebp+8]
        mov saved.resource, eax
    }
    move_view_object_bridge_0060fc60(get_view_manager_0060ebc0(), nullptr, saved.resource, saved.point);
}

// NR2003.exe 0060F220..0060F287.
__declspec(noinline) void __fastcall wait_view_close_0060f220(ViewManager* view, void*, void* resource) {
    struct Capture { void* resource; ViewManager* view; std::uint32_t done; };
    volatile Capture saved;
    saved.resource = resource;
    saved.view = view;
    saved.done = 0;
    std::uint32_t event[5];
    do {
        if (poll_view_event_0061a750(event) && (reinterpret_cast<volatile std::uint8_t*>(event)[0x10] & 4)) {
            if (query_view_close_00613820(saved.resource, nullptr, event[1], event[2])) release_view_resource_0060eb30(saved.resource);
            saved.done = 1;
        }
        advance_view_resources_0060f670(saved.view, nullptr);
        advance_view_draw_0060f6c0();
        if (saved.done) break;
    } while (!field<std::uint8_t>(saved.view, 0x12));
}

// NR2003.exe 0060F290..0060F374.
__declspec(noinline) void __fastcall drag_view_object_0060f290(ViewManager* view, void*, void* resource) {
    struct Capture { ViewManager* receiver; void* resource; std::uint32_t x, y, done; };
    volatile Capture saved;
    saved.receiver = view;
    saved.x = scaled_pointer_x_00619ab0(core::game_foreground_view_00f75168, nullptr);
    saved.y = scaled_pointer_y_00619af0(core::game_foreground_view_00f75168, nullptr);
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.resource, eax
    }
    saved.done = 0;
    std::uint32_t event[5];
    do {
        if (poll_view_event_0061a750(event) && event[0] == 0xB0C) {
            auto flags = reinterpret_cast<volatile std::uint8_t*>(event)[0x10];
            if (flags & 4) saved.done = 1;
            if (flags & 1) {
                auto dx = static_cast<std::uint32_t>(scaled_pointer_x_00619ab0(core::game_foreground_view_00f75168, nullptr)) - saved.x;
                saved.x = scaled_pointer_x_00619ab0(core::game_foreground_view_00f75168, nullptr);
                auto dy = static_cast<std::uint32_t>(scaled_pointer_y_00619af0(core::game_foreground_view_00f75168, nullptr)) - saved.y;
                saved.y = scaled_pointer_y_00619af0(core::game_foreground_view_00f75168, nullptr);
                std::uint32_t point[2];
                point[1] = field<std::uint32_t>(saved.resource, 0x12) + dy;
                point[0] = field<std::uint32_t>(saved.resource, 0xE) + dx;
                move_view_object_0060ea60(saved.resource, point);
                // Native reloads the saved manager before it removes both arguments.
            }
        }
        advance_view_resources_0060f670(saved.receiver, nullptr);
        advance_view_draw_0060f6c0();
        if (saved.done) break;
    } while (!field<std::uint8_t>(saved.receiver, 0x12));
}

// NR2003.exe 0060F180..0060F21E.
__declspec(noinline) std::uint8_t __fastcall preprocess_view_event_0060f180(ViewManager* view, void*, std::uint32_t* event) {
    struct Capture { ViewManager* view; void* resource; std::uint32_t x, y; };
    volatile Capture saved;
    saved.view = view;
    auto* packet = static_cast<volatile std::uint32_t*>(event);
    if (packet[0] != 0xB0C || !(static_cast<volatile std::uint8_t*>(static_cast<void*>(event))[0x10] & 2)) return 0;
    saved.y = packet[2];
    saved.x = packet[1];
    saved.resource = hit_registry_object_00611740(get_view_registry_00610890(), nullptr, saved.x, saved.y);
    if (!saved.resource || field<std::uint8_t>(saved.resource, 0x16)) return 0;
    if (field<std::uint8_t>(saved.view, 0x13) && saved.resource != field<void*>(saved.view, 4)) return 0;
    view_object_noop_006136f0(saved.resource, nullptr);
    if (query_view_close_00613820(saved.resource, nullptr, saved.x, saved.y)) {
        wait_view_close_0060f220(saved.view, nullptr, saved.resource);
        return 1;
    }
    if (query_view_drag_00613800(saved.resource, nullptr, saved.x, saved.y)) {
        drag_view_object_0060f290(saved.view, nullptr, saved.resource);
        return 1;
    }
    return 0;
}
}
