#include "view_event_graph.h"
#include "view_tables.h"

namespace nr2003::menus {

// NR2003.exe 0060F380..0060F524. Native switch targets: 0060F528..0060F537.
void __fastcall dispatch_view_event_0060f380(ViewManager* view, void*, std::uint32_t* event) {
    struct Captured { ViewManager* view; std::uint32_t* event; void* resource; std::uint32_t code; };
    volatile Captured captured;
    captured.event = event;
    captured.code = *reinterpret_cast<volatile std::uint32_t*>(captured.event);
    captured.view = view;
    auto* fields = static_cast<volatile ViewManager*>(captured.view);
    auto* message = static_cast<volatile std::uint32_t*>(captured.event);
    using Event = std::uint32_t(__thiscall*)(void*, std::uint32_t*);
    using Hook = void(__cdecl*)(std::uint32_t*);
    std::uint32_t result = 0xF00E;
    switch (captured.code) {
    case 0xB0B: {
        auto* node = fields->resources;
        if (node) {
            captured.resource = static_cast<volatile ViewListNode*>(node)->value;
            auto* next = static_cast<volatile ViewListNode*>(node)->next;
            fields->resource_cursor = next;
            while (captured.resource) {
                if (result == 0xF00D) break;
                view_object_noop_006136f0(captured.resource, nullptr);
                auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(captured.resource);
                result = reinterpret_cast<Event>(table[4])(captured.resource, captured.event);
                finish_view_callback_00613700(captured.resource, nullptr);
                if (fields->flag_13) break;
                node = fields->resource_cursor;
                if (!node) break;
                captured.resource = static_cast<volatile ViewListNode*>(node)->value;
                next = static_cast<volatile ViewListNode*>(node)->next;
                fields->resource_cursor = next;
            }
        }
        if (result != 0xF00E) return;
        auto callback = fields->value_0c;
        if (callback) reinterpret_cast<Hook>(callback)(captured.event);
        return;
    }
    case 0xB0D: {
        auto callback = fields->value_0c;
        if (callback) reinterpret_cast<Hook>(callback)(captured.event);
        return;
    }
    case 0xB0C: {
        if (fields->flag_15) {
            auto callback = fields->value_0c;
            if (callback) reinterpret_cast<Hook>(callback)(captured.event);
        }
        break;
    }
    case 0xB0E: {
        auto* node = fields->allocations;
        ViewAllocationEvent* record = nullptr;
        if (node) {
            auto* next = static_cast<volatile ViewListNode*>(node)->next;
            record = static_cast<ViewAllocationEvent*>(static_cast<volatile ViewListNode*>(node)->value);
            fields->allocation_cursor = next;
        }
        while (record) {
            captured.resource = static_cast<volatile ViewAllocationEvent*>(record)->resource;
            auto value = static_cast<volatile ViewAllocationEvent*>(record)->value;
            message[2] = value;
            view_object_noop_006136f0(captured.resource, nullptr);
            auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(captured.resource);
            result = reinterpret_cast<Event>(table[4])(captured.resource, captured.event);
            finish_view_callback_00613700(captured.resource, nullptr);
            node = fields->allocation_cursor;
            if (!node) break;
            record = static_cast<ViewAllocationEvent*>(static_cast<volatile ViewListNode*>(node)->value);
            auto* next = static_cast<volatile ViewListNode*>(node)->next;
            fields->allocation_cursor = next;
        }
        if (fields->flag_14 && result == 0xF00E) {
            auto callback = fields->value_0c;
            if (callback) reinterpret_cast<Hook>(callback)(captured.event);
        }
        break;
    }
    default:
        return;
    }
    struct Route { std::int32_t y, x; void* target; };
    volatile Route route;
    route.y = message[2];
    route.x = message[1];
    route.target = hit_registry_object_00611740(get_view_registry_00610890(), nullptr, route.x, route.y);
    if (!route.target) {
        route.target = fields->current_resource;
        if (!route.target) return;
    }
    const auto captured_mode = fields->flag_13;
    if (captured.code == 0xB0E) message[2] = 0;
    if (captured_mode) {
        auto* current = fields->current_resource;
        if (route.target != current) {
            auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(current);
            reinterpret_cast<Event>(table[4])(current, captured.event);
            return;
        }
    }
    auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(route.target);
    reinterpret_cast<Event>(table[4])(route.target, captured.event);
}

}
