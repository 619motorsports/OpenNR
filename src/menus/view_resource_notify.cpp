#include "view_manager.h"
#include "view_registry.h"
#include "view_tables.h"

namespace nr2003::menus {

// Main 006138C0..006138C9 returns the captured value after the store.
__declspec(noinline) std::uint32_t __fastcall set_view_resource_value_006138c0(void* resource, void*, std::uint32_t value) {
    *reinterpret_cast<std::uint32_t*>(static_cast<std::uint8_t*>(resource) + 0x4B) = value;
    return value;
}

// Main 006137B0..006137B3 reads the linked resource.
__declspec(noinline) void* __fastcall get_view_resource_006137b0(void* view, void*) {
    return static_cast<void**>(view)[1];
}

// Main 00613760..0061376E clears the linked resource's value.
__declspec(noinline) std::uint32_t __fastcall clear_view_resource_value_00613760(void* view, void*) {
    return set_view_resource_value_006138c0(get_view_resource_006137b0(view, nullptr), nullptr, 0);
}

// Main 00614680..0061469C captures the child before publishing its table.
__declspec(noinline) void __fastcall dispose_linked_view_resource_00614680(void* resource, void*) {
    auto* child = *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(resource) + 0x47);
    *static_cast<void* const* volatile*>(resource) = linked_view_resource_table_006fa3c0;
    if (child) clear_view_resource_value_00613760(child, nullptr);
    dispose_view_resource_base_00615080(resource, nullptr);
}

// Main 005FC980..005FC9A1 reads the public delete flag after disposal.
__declspec(noinline) void* __fastcall destroy_linked_view_resource_005fc980(void* resource, void*, std::uint32_t flags) {
    dispose_linked_view_resource_00614680(resource, nullptr);
    if ((*reinterpret_cast<volatile std::uint8_t*>(&flags) & 1) != 0 && resource)
        mem_free_005cfccc(resource);
    return resource;
}

// Main 00614F20..00614F41 is the linked table's separate deleting entry.
__declspec(noinline) void* __fastcall destroy_linked_view_base_00614f20(void* resource, void*, std::uint32_t flags) {
    dispose_linked_view_resource_00614680(resource, nullptr);
    if ((*reinterpret_cast<volatile std::uint8_t*>(&flags) & 1) != 0 && resource)
        mem_free_005cfccc(resource);
    return resource;
}

// Native leaves only set AL or remove their public argument words.
bool __fastcall view_resource_entry_28_005fc910(void*, void*) { return false; }
bool __fastcall view_resource_entry_30_005fc920(void*, void*) { return false; }
bool __fastcall linked_view_entry_29_00614f10(void*, void*) { return false; }
void __fastcall cached_view_entry_21_005fc930(void*, void*, std::uint32_t, std::uint32_t) {}
bool __fastcall cached_view_entry_26_005fc940(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) { return false; }
bool __fastcall cached_view_entry_27_005fc950(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) { return false; }
bool __fastcall cached_view_entry_29_005fc960(void*, void*) { return true; }
bool __fastcall cached_view_entry_31_005fc970(void*, void*) { return false; }

void __fastcall notify_view_resource_removed_00613740(void* resource, void*) {
    if (get_view_registry_00610890()) {
        auto* identity = static_cast<void**>(resource)[1];
        remove_registry_resource_00610f50(get_view_registry_00610890(), nullptr, identity);
    }
}

}
