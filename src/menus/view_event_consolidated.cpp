#include "view_event_graph.h"
#include "view_tables.h"

// === src/menus/view_event_hit.cpp ===
namespace nr2003::menus {

// NR2003.exe 00613700: the original callback exit is a single RET.
void __fastcall finish_view_callback_00613700(void*, void*) {}

// NR2003.exe 006118C0..0061191A.
__declspec(noinline) void* __fastcall hit_registry_resource_006118c0(ViewRegistry* registry, void*, std::int32_t x, std::int32_t y) {
    auto remaining = static_cast<volatile ViewRegistry*>(registry)->resource_count;
    struct Captured { std::int32_t y; void* result; void* resource; std::int32_t x; };
    volatile Captured captured;
    captured.result = nullptr;
    if (remaining <= 0) return nullptr;
    captured.y = static_cast<volatile std::int32_t&>(y);
    auto cursor = reinterpret_cast<std::uintptr_t>(registry) + 0x11;
    do {
        captured.resource = *reinterpret_cast<void* volatile*>(cursor);
        captured.x = x;
        auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(captured.resource);
        using Hit = std::uint8_t(__thiscall*)(void*, std::int32_t, std::int32_t);
        if (reinterpret_cast<Hit>(table[22])(captured.resource, captured.x, captured.y)) captured.result = captured.resource;
        cursor += 4;
        --remaining;
    } while (remaining);
    return captured.result;
}

// NR2003.exe 00611740..0061175D.
void* __fastcall hit_registry_object_00611740(ViewRegistry* registry, void*, std::int32_t x, std::int32_t y) {
    auto y_value = static_cast<volatile std::int32_t&>(y);
    auto x_value = static_cast<volatile std::int32_t&>(x);
    auto* resource = hit_registry_resource_006118c0(registry, nullptr, x_value, y_value);
    if (!resource) return nullptr;
    return *reinterpret_cast<void* volatile*>(reinterpret_cast<std::uintptr_t>(resource) + 0x43);
}

}

// === src/menus/view_event_allocations.cpp ===
namespace nr2003::menus {

// NR2003.exe 0060F540..0060F59A.
void* __fastcall add_view_allocation_event_0060f540(ViewManager* view, void*, void* resource, std::uint32_t value) {
    ViewManager* volatile captured_view = view;
    void* allocation = view;
    if (!mem_allocate_005cfce4(&allocation, 8) || !allocation) return nullptr;
    auto* record = static_cast<volatile ViewAllocationEvent*>(allocation);
    record->resource = resource;
    record->value = value;
    void* node_mem = nullptr;
    if (!mem_allocate_005cfce4(&node_mem, 8) || !node_mem) return nullptr;
    auto* node = static_cast<ViewListNode*>(node_mem);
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
