#include "view_event_graph.h"
#include "view_tables.h"
#include "view_registry_registration.h"

namespace nr2003::menus {

// NR2003.exe 0060F910..0060FAA8.
std::uint8_t __fastcall register_view_resource_0060f910(ViewManager* view, void*, void* resource) {
    struct Captured { ViewManager* view; void* resource; ViewAllocationEvent* record; };
    volatile Captured captured;
    captured.view = view;
    void* allocation = view;
    if (!mem_allocate_005cfce4(&allocation, 8) || !allocation) return 0;
    auto* fields = static_cast<volatile ViewManager*>(captured.view);
    auto* head = fields->resources;
    void* incoming_resource;
    __asm {
        mov eax, dword ptr [ebp + 8]
        mov incoming_resource, eax
    }
    captured.resource = incoming_resource;
    auto* added = static_cast<volatile ViewListNode*>(allocation);
    added->next = head;
    added->value = captured.resource;
    fields->resources = const_cast<ViewListNode*>(added);
    if (attach_registry_resource_00613710(captured.resource, nullptr)) {
        if (select_view_resource_0060f730(captured.view, nullptr, captured.resource)) {
            auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(captured.resource);
            using Ready = std::uint8_t(__thiscall*)(void*);
            if (reinterpret_cast<Ready>(table[10])(captured.resource)) return 1;
            auto* node = fields->allocations;
            captured.record = nullptr;
            if (node) {
                auto* next = static_cast<volatile ViewListNode*>(node)->next;
                captured.record = static_cast<ViewAllocationEvent*>(static_cast<volatile ViewListNode*>(node)->value);
                fields->allocation_cursor = next;
            }
            while (captured.record) {
                if (static_cast<volatile ViewAllocationEvent*>(captured.record)->resource == captured.resource) {
                    auto* first = fields->allocations;
                    if (first) {
                        if (static_cast<volatile ViewListNode*>(first)->value == captured.record) {
                            if (fields->allocation_cursor == first)
                                fields->allocation_cursor = static_cast<volatile ViewListNode*>(first)->next;
                            fields->allocations = static_cast<volatile ViewListNode*>(first)->next;
                            mem_free_005cfccc(first);
                        } else {
                            auto* previous = first;
                            node = static_cast<volatile ViewListNode*>(first)->next;
                            while (node && static_cast<volatile ViewListNode*>(node)->value != captured.record) {
                                previous = node;
                                node = static_cast<volatile ViewListNode*>(node)->next;
                            }
                            if (node) {
                                if (fields->allocation_cursor == node)
                                    fields->allocation_cursor = static_cast<volatile ViewListNode*>(node)->next;
                                static_cast<volatile ViewListNode*>(previous)->next = static_cast<volatile ViewListNode*>(node)->next;
                                mem_free_005cfccc(node);
                            }
                        }
                    }
                    mem_free_005cfccc(captured.record);
                }
                node = fields->allocation_cursor;
                captured.record = nullptr;
                if (node) {
                    captured.record = static_cast<ViewAllocationEvent*>(static_cast<volatile ViewListNode*>(node)->value);
                    auto* next = static_cast<volatile ViewListNode*>(node)->next;
                    fields->allocation_cursor = next;
                }
            }
        }
        notify_view_resource_removed_00613740(captured.resource, nullptr);
    }
    head = fields->resources;
    if (head) {
        if (static_cast<volatile ViewListNode*>(head)->value == captured.resource) {
            if (fields->resource_cursor == head)
                fields->resource_cursor = static_cast<volatile ViewListNode*>(head)->next;
            fields->resources = static_cast<volatile ViewListNode*>(head)->next;
            mem_free_005cfccc(head);
        } else {
            auto* previous = head;
            auto* node = static_cast<volatile ViewListNode*>(head)->next;
            while (node && static_cast<volatile ViewListNode*>(node)->value != captured.resource) {
                previous = node;
                node = static_cast<volatile ViewListNode*>(node)->next;
            }
            if (node) {
                if (fields->resource_cursor == node)
                    fields->resource_cursor = static_cast<volatile ViewListNode*>(node)->next;
                static_cast<volatile ViewListNode*>(previous)->next = static_cast<volatile ViewListNode*>(node)->next;
                mem_free_005cfccc(node);
            }
        }
    }
    head = fields->resources;
    fields->current_resource = nullptr;
    if (head) {
        auto* next = static_cast<volatile ViewListNode*>(head)->next;
        auto* first = static_cast<volatile ViewListNode*>(head)->value;
        fields->resource_cursor = next;
        select_view_resource_0060f730(captured.view, nullptr, first);
    }
    return 0;
}

}
