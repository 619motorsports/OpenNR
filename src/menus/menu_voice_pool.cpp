#include "menu_voice_lifecycle.h"

namespace nr2003::menus {
using pump_detail::field;
using namespace nr2003::network;

// Main 004F0560..004F05AB: 1,024 links include the reserved tail slot.
void __cdecl initialize_menu_voice_pool_004f0560() {
    auto* header = session_reference_pool_header_00a6fee0;
    std::uintptr_t cursor = reinterpret_cast<std::uintptr_t>(header + 20);
    std::uint32_t stride = 347;
    field<std::uintptr_t>(header, 8) = cursor;
    field<std::uint32_t>(header, 12) = 355328;
    field<std::uint32_t>(header, 16) = stride;
    do {
        field<std::uintptr_t>(reinterpret_cast<void*>(cursor), 0) = cursor + stride;
        stride = field<std::uint32_t>(header, 16);
        cursor += stride;
    } while (cursor < reinterpret_cast<std::uintptr_t>(header + 355348));
    cursor -= stride;
    field<void*>(reinterpret_cast<void*>(cursor), 0) = nullptr;
    field<std::uintptr_t>(header, 0) = field<std::uintptr_t>(header, 8);
    field<std::uintptr_t>(header, 4) = cursor;
}

// Main 004F0710..004F0726. The size word is ignored.
void* __cdecl allocate_menu_voice_004f0710(std::uint32_t) {
    void* header = field<void*>(session_reference_pool_slot_00ac6af4, 0);
    void* head = field<void*>(header, 0);
    void* tail = field<void*>(header, 4);
    if (head == tail) return nullptr;
    field<void*>(header, 0) = field<void*>(head, 0);
    return head;
}

// Main 004F0730..004F0741: append at the tail without clearing the new tail.
void* __cdecl recycle_menu_voice_004f0730(void* voice, std::uint32_t) {
    void* header = field<void*>(session_reference_pool_slot_00ac6af4, 0);
    void* tail = field<void*>(header, 4);
    field<void*>(header, 4) = voice;
    field<void*>(tail, 0) = voice;
    return header;
}
}
