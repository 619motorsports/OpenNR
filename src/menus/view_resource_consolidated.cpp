#include "menus/view_tables.h"
#include "menus/view_manager_pump.h"
#include "menus/view_object_initialize.h"
#include "view_manager.h"
#include "view_registry.h"
#include "view_tables.h"

// === src/menus/view_resource_methods.cpp ===
namespace nr2003::menus {

// Main 00615080..006150A8 reloads the registry after the query.
__declspec(noinline) void __fastcall dispose_view_resource_base_00615080(void* resource, void*) {
    auto* bytes = static_cast<std::uint8_t*>(resource);
    auto* registry = *reinterpret_cast<ViewRegistry* volatile*>(bytes + 0x3F);
    *static_cast<void* const* volatile*>(resource) = view_resource_base_table_006fa4c0;
    if (registry && registry_has_resource_00611050(registry, nullptr, resource)) {
        registry = *reinterpret_cast<ViewRegistry* volatile*>(bytes + 0x3F);
        remove_registry_resource_00610f50(registry, nullptr, resource);
    }
    *reinterpret_cast<volatile std::uint8_t*>(bytes + 0x3E) = 0;
}

// Main 00613950..00613971 reads the public flag after disposal.
__declspec(noinline) void* __fastcall destroy_view_resource_00613950(void* resource, void*, std::uint32_t flags) {
    dispose_view_resource_base_00615080(resource, nullptr);
    if ((*reinterpret_cast<volatile std::uint8_t*>(&flags) & 1) != 0 && resource)
        mem_free_005cfccc(resource);
    return resource;
}

// Main 00616F30..00616F51 retains its separate native deleting entry.
__declspec(noinline) void* __fastcall destroy_view_resource_base_00616f30(void* resource, void*, std::uint32_t flags) {
    dispose_view_resource_base_00615080(resource, nullptr);
    if ((*reinterpret_cast<volatile std::uint8_t*>(&flags) & 1) != 0 && resource)
        mem_free_005cfccc(resource);
    return resource;
}

// Main 00613930..00613940 loads the child only after resource invalidation.
__declspec(noinline) void __fastcall invalidate_child_view_resource_00613930(void* resource, void*) {
    invalidate_view_resource_006150b0(resource, nullptr);
    auto* child = pump_detail::field<void*>(resource, 0x47);
    // The primary invalidator ignores its receiver, but the native tail still loads ECX.
    using Invalidate = void(__fastcall*)(void*);
    reinterpret_cast<Invalidate>(&invalidate_primary_registry_00611930)(child);
}

// shortcut: incidental registers differ; restore ABI frames if callers require them.
// Main 006151B0..006151D6 keeps the requested order across invalidation.
__declspec(noinline) void __fastcall set_view_resource_order_006151b0(void* resource, void*, std::int32_t order) {
    auto* bytes = static_cast<std::uint8_t*>(resource);
    const auto requested = order;
    if (requested != *reinterpret_cast<volatile std::int32_t*>(bytes + 0x2E)) {
        auto* table = *static_cast<const volatile std::uintptr_t* volatile*>(resource);
        reinterpret_cast<void(__thiscall*)(void*)>(table[2])(resource);
        auto* registry = *reinterpret_cast<ViewRegistry* volatile*>(bytes + 0x3F);
        *reinterpret_cast<volatile std::int32_t*>(bytes + 0x2E) = requested;
        if (registry) sort_registry_resources_006115e0(registry, nullptr, resource);
    }
}

// Main 006151E0..006151F4 invalidates before clearing the visibility BYTE.
__declspec(noinline) void __fastcall hide_view_resource_006151e0(void* resource, void*) {
    auto* visible = reinterpret_cast<volatile std::uint8_t*>(static_cast<std::uint8_t*>(resource) + 0x18);
    if (*visible) {
        auto* table = *static_cast<const volatile std::uintptr_t* volatile*>(resource);
        reinterpret_cast<void(__thiscall*)(void*)>(table[2])(resource);
        *visible = 0;
    }
}

// Main 00615200..00615210 captures the table before setting visibility.
__declspec(noinline) void __fastcall show_view_resource_00615200(void* resource, void*) {
    auto* visible = reinterpret_cast<volatile std::uint8_t*>(static_cast<std::uint8_t*>(resource) + 0x18);
    if (!*visible) {
        auto* table = *static_cast<const volatile std::uintptr_t* volatile*>(resource);
        *visible = 1;
        reinterpret_cast<void(__thiscall*)(void*)>(table[2])(resource);
    }
}

// Main 006150D0..0061513C reloads the bounds after the first invalidation.
__declspec(noinline) void __fastcall move_view_resource_006150d0(void* resource, void*, std::int32_t x, std::int32_t y) {
    using pump_detail::field;
    using U = std::uint32_t;
    // Keep captured coordinates out of the public argument words.
    struct Coordinates { U x, y; };
    volatile Coordinates requested{static_cast<U>(x), static_cast<U>(y)};
    const U initial_origin_x = field<U>(resource, 0x36);
    const U initial_left = field<U>(resource, 8);
    bool changed = requested.x - initial_origin_x != initial_left;
    if (!changed) {
        const U initial_origin_y = field<U>(resource, 0x3A);
        const U initial_top = field<U>(resource, 12);
        changed = requested.y - initial_origin_y != initial_top;
    }
    if (!changed) return;
    auto* table = field<const volatile std::uintptr_t*>(resource, 0);
    reinterpret_cast<void(__thiscall*)(void*)>(table[2])(resource);
    const U origin_x = field<U>(resource, 0x36);
    const U left = field<U>(resource, 8);
    const U origin_y = field<U>(resource, 0x3A);
    const U right = field<U>(resource, 16);
    const U top = field<U>(resource, 12);
    const U moved_x = requested.x - origin_x, moved_y = requested.y - origin_y;
    field<U>(resource, 8) = moved_x;
    field<U>(resource, 12) = moved_y;
    field<U>(resource, 16) = right - left + moved_x;
    const U bottom = field<U>(resource, 20);
    field<U>(resource, 20) = bottom - top + moved_y;
    table = field<const volatile std::uintptr_t*>(resource, 0);
    reinterpret_cast<void(__thiscall*)(void*)>(table[2])(resource);
}

// Main 00615140..006151A0 clamps signed nonpositive dimensions after invalidation.
__declspec(noinline) void __fastcall resize_view_resource_00615140(void* resource, void*, std::int32_t width, std::int32_t height) {
    using pump_detail::field;
    using U = std::uint32_t;
    const U requested_width = static_cast<U>(width), requested_height = static_cast<U>(height);
    const U initial_right = field<U>(resource, 16);
    const U initial_left = field<U>(resource, 8);
    bool changed = initial_right - initial_left + 1u != requested_width;
    if (!changed) {
        const U initial_bottom = field<U>(resource, 20);
        const U initial_top = field<U>(resource, 12);
        changed = initial_bottom - initial_top + 1u != requested_height;
    }
    if (!changed) return;
    auto* table = field<const volatile std::uintptr_t*>(resource, 0);
    reinterpret_cast<void(__thiscall*)(void*)>(table[2])(resource);
    const U width_extent = static_cast<std::int32_t>(requested_width) > 0 ? requested_width - 1u : 0;
    const U left = field<U>(resource, 8);
    field<U>(resource, 16) = left + width_extent;
    const U height_extent = static_cast<std::int32_t>(requested_height) > 0 ? requested_height - 1u : 0;
    const U top = field<U>(resource, 12);
    table = field<const volatile std::uintptr_t*>(resource, 0);
    field<U>(resource, 20) = top + height_extent;
    reinterpret_cast<void(__thiscall*)(void*)>(table[2])(resource);
}

// Main 00615220..00615229 stores the captured registry pointer.
__declspec(noinline) void __fastcall attach_view_resource_registry_00615220(void* resource, void*, ViewRegistry* registry) {
    pump_detail::field<ViewRegistry*>(resource, 0x3F) = registry;
}

// Main 00613880..0061388E ignores both public words and removes them on return.
__declspec(noinline) void __fastcall draw_child_view_resource_00613880(void* resource, void*, std::int32_t, std::int32_t) {
    auto* child = pump_detail::field<ViewRegistry*>(resource, 0x47);
    if (child) draw_view_registry_006112a0(child, nullptr);
}

// Main 00613890..006138B5 moves the child before the base resource.
__declspec(noinline) void __fastcall move_child_view_resource_00613890(void* resource, void*, std::int32_t x, std::int32_t y) {
    struct Coordinates { std::int32_t x, y; };
    volatile Coordinates saved{x, y};
    auto* child = pump_detail::field<ViewRegistry*>(resource, 0x47);
    move_view_registry_00611760(child, nullptr, saved.x, saved.y);
    move_view_resource_006150d0(resource, nullptr, saved.x, saved.y);
}

// Main 006138D0..006138F3 reloads the child after resizing the base resource.
__declspec(noinline) void __fastcall resize_child_view_resource_006138d0(void* resource, void*, std::int32_t width, std::int32_t height) {
    struct Dimensions { std::int32_t width, height; };
    volatile Dimensions saved{width, height};
    resize_view_resource_00615140(resource, nullptr, saved.width, saved.height);
    auto* child = pump_detail::field<ViewRegistry*>(resource, 0x47);
    resize_view_registry_00611820(child, nullptr, saved.width, saved.height);
}

}

// === src/menus/view_resource_invalidate.cpp ===
#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86.
#endif

namespace nr2003::menus {

// Main 006150B0..006150C9 retains the full result on both early exits.
__declspec(noinline) void* __fastcall invalidate_view_resource_006150b0(void* resource, void*) {
    auto* bytes = static_cast<std::uint8_t*>(resource);
    if (!*reinterpret_cast<volatile std::uint8_t*>(bytes + 0x18)) return resource;
    auto* registry = *reinterpret_cast<ViewRegistry* volatile*>(bytes + 0x3F);
    if (!registry) return resource;
    return invalidate_registry_rectangle_00611940(
        registry, nullptr, reinterpret_cast<const std::int32_t*>(bytes + 8));
}

// Main 006136F0: no-op slot.
void __fastcall view_object_noop_006136f0(void*, void*) {}

// Main 00611940..00611947 ignores its receiver and rectangle.
__declspec(noinline) ViewRegistry* __fastcall invalidate_registry_rectangle_00611940(ViewRegistry*, void*, const std::int32_t*) {
    return invalidate_primary_registry_00611930();
}

// Main 00611930..0061193C returns the getter result after its BYTE clear.
__declspec(noinline) ViewRegistry* __fastcall invalidate_primary_registry_00611930() {
    auto* registry = get_view_registry_00610890();
    static_cast<volatile ViewRegistry*>(registry)->unknown_241e = 0;
    return registry;
}

}

// === src/menus/view_resource_notify.cpp ===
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
