#include "view_event_graph.h"
#include "view_tables.h"
#include "graphics/main_renderer.h"
#include <windows.h>

namespace nr2003::menus {

// NR2003.exe 0060F670..0060F6BA.
void __fastcall advance_view_resources_0060f670(ViewManager* view, void*) {
    struct Captured { ViewManager* view; void* resource; };
    volatile Captured captured;
    captured.view = view;
    auto* fields = static_cast<volatile ViewManager*>(captured.view);
    auto callback = fields->value_08;
    if (callback) reinterpret_cast<void(__cdecl*)()>(callback)();
    auto* node = fields->resources;
    if (!node) return;
    captured.resource = static_cast<volatile ViewListNode*>(node)->value;
    auto* next = static_cast<volatile ViewListNode*>(node)->next;
    fields->resource_cursor = next;
    while (captured.resource) {
        view_object_noop_006136f0(captured.resource, nullptr);
        auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(captured.resource);
        using Advance = void(__thiscall*)(void*);
        reinterpret_cast<Advance>(table[2])(captured.resource);
        finish_view_callback_00613700(captured.resource, nullptr);
        node = fields->resource_cursor;
        if (!node) return;
        captured.resource = static_cast<volatile ViewListNode*>(node)->value;
        next = static_cast<volatile ViewListNode*>(node)->next;
        fields->resource_cursor = next;
    }
}

// NR2003.exe 0060F6C0..0060F72A.
void __cdecl advance_view_draw_0060f6c0() {
    if (*reinterpret_cast<volatile std::uint8_t*>(view_draw_enabled_00f72869)) {
        *reinterpret_cast<volatile std::uint8_t*>(view_draw_active_00f7286a) = 1;
        if (*reinterpret_cast<volatile std::uint8_t*>(view_draw_enabled_00f72869)) {
            if (*reinterpret_cast<volatile std::int32_t*>(view_draw_countdown_00f7286c) > 0) {
                if (*reinterpret_cast<volatile std::int32_t*>(view_draw_countdown_00f7286c) == 10)
                    renderer_flag_on_005d3370();
                get_view_registry_00610890();
                invalidate_primary_registry_00611930();
                auto count = *reinterpret_cast<volatile std::uint32_t*>(view_draw_countdown_00f7286c);
                *reinterpret_cast<volatile std::uint32_t*>(view_draw_countdown_00f7286c) = count - 1;
            }
            draw_view_registry_006112a0(get_view_registry_00610890(), nullptr);
            *reinterpret_cast<volatile std::uint8_t*>(view_draw_active_00f7286a) = 0;
            return;
        }
    }
    *reinterpret_cast<volatile std::uint8_t*>(view_draw_active_00f7286a) = 0;
    ::Sleep(20);
}

}
