#pragma once

#include "view_manager.h"
#include "runtime/rts.h"

namespace nr2003::menus {

inline bool remove_view_node(ViewListNode*& head, ViewListNode*& cursor, void* value) {
    if (!head) return false;
    ViewListNode* node = head;
    ViewListNode* previous = nullptr;
    while (node && node->value != value) { previous = node; node = node->next; }
    if (!node) return false;
    if (cursor == node) cursor = node->next;
    if (previous) previous->next = node->next;
    else head = node->next;
    ::_memFree(node);
    return true;
}

inline ViewManager* initialize_view_fields(ViewManager* view) {
    view->resource_cursor = nullptr;
    view->resources = nullptr;
    view->allocation_cursor = nullptr;
    view->allocations = nullptr;
    view->current_resource = nullptr;
    view->dirty = view->flag_12 = view->flag_13 = view->flag_14 = view->flag_15 = 0;
    view->value_08 = 0;
    view->value_0c = 0;
    view->value_00 = 0;
    view->ready = 1;
    view->scale_x = view->scale_y = view->value_1e = view->value_22 = 1.0f;
    view->value_26 = 0;
    return view;
}

template <auto Notify>
bool release_view_fields(ViewManager* view, void* resource) {
    using Action = void (__thiscall*)(void*);
    reinterpret_cast<Action>((*static_cast<void***>(resource))[11])(resource);
    const bool removed = remove_view_node(view->resources, view->resource_cursor, resource);
    if (removed) {
        Notify(resource, nullptr);
        if (!view->resources) {
            view->current_resource = nullptr;
            view->dirty = 1;
        } else if (view->current_resource == resource) {
            view->current_resource = nullptr;
            void* first = nullptr;
            if (auto* head = view->resources) {
                first = head->value;
                view->resource_cursor = head->next;
            }
            select_view_resource_0060f730(view, nullptr, first);
        }
    }
    auto* next = view->allocations;
    while (next) {
        auto* item = next->value;
        view->allocation_cursor = next->next;
        if (!item) break;
        if (*static_cast<void**>(item) == resource) {
            remove_view_node(view->allocations, view->allocation_cursor, item);
            ::_memFree(item);
        }
        next = view->allocation_cursor;
    }
    using Release = void (__thiscall*)(void*, std::uint32_t);
    reinterpret_cast<Release>((*static_cast<void***>(resource))[1])(resource, 1);
    return removed;
}

template <auto ReleaseResource>
void dispose_view_fields(ViewManager* view) {
    // The native loop keeps this node even if the release removes it.
    auto* const first = view->resources;
    while (first) {
        view->resource_cursor = first->next;
        if (!first->value) break;
        ReleaseResource(first->value);
    }
    while (auto* head = view->allocations) {
        auto* value = head->value;
        view->allocation_cursor = head->next;
        if (!value) break;
        ::_memFree(value);
        remove_view_node(view->allocations, view->allocation_cursor, value);
    }
    view->ready = 0;
    auto clear = [](ViewListNode* head) {
        while (head) {
            auto* next = head->next;
            ::_memFree(head);
            head = next;
        }
    };
    clear(view->allocations);
    view->allocations = view->allocation_cursor = nullptr;
    clear(view->resources);
    view->resources = view->resource_cursor = nullptr;
}

}
