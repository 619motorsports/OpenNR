#include "menus/view_tables.h"
#include "menus/view_manager_pump.h"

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
