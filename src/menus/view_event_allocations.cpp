#include "view_event_graph.h"
#include "view_tables.h"

namespace nr2003::menus {

// NR2003.exe 0060F540..0060F59A.
void* __fastcall add_view_allocation_event_0060f540(ViewManager* view, void*, void* resource, std::uint32_t value) {
    ViewManager* volatile captured_view = view;
    void* allocation = view;
    if (!mem_allocate_005cfce4(&allocation, 8) || !allocation) return nullptr;
    auto* record = static_cast<volatile ViewAllocationEvent*>(allocation);
    void* captured_resource;
    std::uint32_t captured_value;
    void** incoming_output;
    __asm {
        mov eax, dword ptr [ebp + 8]
        mov captured_resource, eax
        mov eax, dword ptr [ebp + 0ch]
        mov captured_value, eax
        lea eax, [ebp + 8]
        mov incoming_output, eax
    }
    record->resource = captured_resource;
    record->value = captured_value;
    // The second output replaces the actual incoming resource word; failure leaks the first allocation.
    if (!mem_allocate_005cfce4(incoming_output, 8)) return nullptr;
    ViewListNode* node;
    __asm {
        mov eax, dword ptr [ebp + 8]
        mov node, eax
    }
    if (!node) return nullptr;
    auto* fields = static_cast<volatile ViewManager*>(captured_view);
    auto* head = fields->allocations;
    static_cast<volatile ViewListNode*>(node)->value = const_cast<ViewAllocationEvent*>(record);
    static_cast<volatile ViewListNode*>(node)->next = head;
    fields->allocations = node;
    return node;
}

// NR2003.exe 0060F5A0..0060F660.
void __fastcall remove_view_allocation_event_0060f5a0(ViewManager* view, void*, void* resource, std::uint32_t value) {
    auto* fields = static_cast<volatile ViewManager*>(view);
    auto* node = fields->allocations;
    ViewAllocationEvent* record = nullptr;
    if (node) {
        auto* next = static_cast<volatile ViewListNode*>(node)->next;
        record = static_cast<ViewAllocationEvent*>(static_cast<volatile ViewListNode*>(node)->value);
        fields->allocation_cursor = next;
    }
    if (!record) return;
    const auto expected_value = static_cast<volatile std::uint32_t&>(value);
    auto* expected_resource = static_cast<void* volatile&>(resource);
    while (static_cast<volatile ViewAllocationEvent*>(record)->resource != expected_resource ||
        static_cast<volatile ViewAllocationEvent*>(record)->value != expected_value) {
        node = fields->allocation_cursor;
        record = nullptr;
        if (node) {
            record = static_cast<ViewAllocationEvent*>(static_cast<volatile ViewListNode*>(node)->value);
            auto* next = static_cast<volatile ViewListNode*>(node)->next;
            fields->allocation_cursor = next;
        }
        if (!record) return;
    }
    auto* head = fields->allocations;
    if (head) {
        if (static_cast<volatile ViewListNode*>(head)->value == record) {
            if (fields->allocation_cursor == head)
                fields->allocation_cursor = static_cast<volatile ViewListNode*>(head)->next;
            fields->allocations = static_cast<volatile ViewListNode*>(head)->next;
            mem_free_005cfccc(head);
        } else {
            auto* previous = head;
            node = static_cast<volatile ViewListNode*>(head)->next;
            while (node && static_cast<volatile ViewListNode*>(node)->value != record) {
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
    mem_free_005cfccc(record);
}

}
