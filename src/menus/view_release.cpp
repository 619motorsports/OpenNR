#include "view_list.h"

namespace nr2003::menus {

bool __fastcall release_view_object_0060fab0(ViewManager* view, void*, void* resource) {
    using Action = void (__thiscall*)(void*);
    reinterpret_cast<Action>((*static_cast<void***>(resource))[11])(resource);
    const bool removed = remove_view_node(view->resources, view->resource_cursor, resource);
    if (removed) {
        notify_view_resource_removed_00613740(resource, nullptr);
        if (!view->resources) {
            view->current_resource = nullptr;
            mark_view_dirty_0060eee0(view, nullptr);
        } else if (view->current_resource == resource) {
            view->current_resource = nullptr;
            auto* head = view->resources;
            void* first = nullptr;
            if (head) { first = head->value; view->resource_cursor = head->next; }
            select_view_resource_0060f730(view, nullptr, first);
        }
    }
    auto* head = view->allocations;
    void* value = nullptr;
    if (head) { value = head->value; view->allocation_cursor = head->next; }
    while (value) {
        if (*static_cast<void**>(value) == resource) {
            remove_view_node(view->allocations, view->allocation_cursor, value);
            ::_memFree(value);
        }
        auto* next = view->allocation_cursor;
        value = nullptr;
        if (next) { value = next->value; view->allocation_cursor = next->next; }
    }
    using Release = void (__thiscall*)(void*, std::uint32_t);
    reinterpret_cast<Release>((*static_cast<void***>(resource))[1])(resource, 1);
    return removed;
}

}
