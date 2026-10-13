#include "view_list.h"

namespace nr2003::menus {

void __fastcall dispose_view_0060ece0(ViewManager* view, void*) {
    // The original caches this node even when the release call removes it.
    auto* const resource_head = view->resources;
    while (resource_head) {
        view->resource_cursor = resource_head->next;
        if (!resource_head->value) break;
        release_view_resource_0060eb30(resource_head->value);
    }
    while (auto* head = view->allocations) {
        auto* value = head->value;
        view->allocation_cursor = head->next;
        if (!value) break;
        ::_memFree(value);
        remove_view_node(view->allocations, view->allocation_cursor, value);
    }
    view->ready = 0;
    auto* node = view->allocations;
    while (node) { auto* next = node->next; ::_memFree(node); node = next; }
    view->allocations = nullptr;
    view->allocation_cursor = nullptr;
    node = view->resources;
    while (node) { auto* next = node->next; ::_memFree(node); node = next; }
    view->resources = nullptr;
    view->resource_cursor = nullptr;
}

}
