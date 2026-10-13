#include "view_manager.h"

namespace nr2003::menus {

bool __fastcall select_view_resource_0060f730(ViewManager* view, void*, void* resource) {
    if (resource == view->current_resource) return true;
    return activate_view_resource_0060f7f0(view, nullptr, resource);
}

bool __fastcall rotate_view_resource_0060f750(ViewManager* view, void*, void* resource) {
    auto* previous = view->resources;
    if (previous->value == resource) {
        if (auto* next = previous->next) {
            view->resources = next;
            auto* tail = next;
            while (tail->next) tail = tail->next;
            tail->next = previous;
            previous->next = nullptr;
        }
    } else {
        auto* node = previous->next;
        while (node && node->value != resource) { previous = node; node = node->next; }
        if (!node) return false;
        if (auto* next = node->next) {
            previous->next = next;
            auto* tail = next;
            while (tail->next) tail = tail->next;
            tail->next = node;
            node->next = nullptr;
        }
    }
    auto* head = view->resources;
    void* first = nullptr;
    if (head) { first = head->value; view->resource_cursor = head->next; }
    return activate_view_resource_0060f7f0(view, nullptr, first);
}

bool __fastcall activate_view_resource_0060f7f0(ViewManager* view, void*, void* resource) {
    if (resource == view->current_resource) return true;
    using Action = void (__thiscall*)(void*);
    if (auto* old = view->current_resource)
        reinterpret_cast<Action>((*static_cast<void***>(old))[6])(old);
    view->current_resource = resource;
    auto* head = view->resources;
    if (!head) return false;
    if (head->value != resource) {
        auto* previous = head;
        auto* node = head->next;
        while (node && node->value != resource) { previous = node; node = node->next; }
        if (!node) return false;
        if (view->resource_cursor == node) view->resource_cursor = node->next;
        view->resources = node;
        previous->next = node->next;
        node->next = head;
    }
    reinterpret_cast<Action>((*static_cast<void***>(resource))[5])(resource);
    return true;
}

}
