#include "menus/view_object_initialize.h"
#include "menus/view_manager_pump.h"
#include <intrin.h>

namespace nr2003::menus {

// Main 00613840..0061387B reloads both public pointers after base construction.
__declspec(noinline) void* __fastcall initialize_view_resource_00613840(void* resource, void*,
    std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height, void* child, void* value) {
    initialize_view_resource_base_00614fd0(resource, nullptr, x, y, width, height, 0, 0);
    auto* current_child = *reinterpret_cast<void* volatile*>(&child);
    auto* current_value = *reinterpret_cast<void* volatile*>(&value);
    auto* bytes = static_cast<std::uint8_t*>(resource);
    *reinterpret_cast<void* volatile*>(bytes + 0x47) = current_child;
    *reinterpret_cast<void* volatile*>(bytes + 0x4B) = current_value;
    *static_cast<void* const* volatile*>(resource) = view_resource_table_006fa058;
    return resource;
}

// Main 00614FD0..00615076 retains each public-word read among the packed stores.
__declspec(noinline) void* __fastcall initialize_view_resource_base_00614fd0(void* resource, void*,
    std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t) {
    using pump_detail::field;
    using U = std::uint32_t;
    auto* home = reinterpret_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    field<U>(resource, 8) = 0;
    field<U>(resource, 12) = 0;
    field<U>(resource, 16) = 0;
    field<U>(resource, 20) = 0;
    field<U>(resource, 0x1D) = 0;
    const U requested_width = home[2];
    field<U>(resource, 0x19) = 0;
    field<U>(resource, 0x21) = 0;
    field<U>(resource, 0x25) = 0;
    field<void* const*>(resource, 0) = view_resource_base_table_006fa4c0;
    field<std::uint8_t>(resource, 0x3E) = 1;
    field<U>(resource, 0x2E) = 0;
    field<U>(resource, 0x32) = 0x3F800000u;
    const U width = static_cast<std::int32_t>(requested_width) > 0 ? requested_width : 1u;
    const U requested_height = home[3];
    const U height = static_cast<std::int32_t>(requested_height) > 0 ? requested_height : 1u;
    const U y = home[1], x = home[0], origin_x = home[4], origin_y = home[5];
    const U left = x - origin_x, top = y - origin_y;
    field<U>(resource, 8) = left;
    field<U>(resource, 12) = top;
    const U current_origin_y = home[5];
    field<U>(resource, 16) = left + width - 1u;
    field<U>(resource, 20) = top + height - 1u;
    field<std::uint8_t>(resource, 0x18) = 1;
    field<U>(resource, 0x36) = origin_x;
    field<U>(resource, 0x3A) = current_origin_y;
    field<U>(resource, 0x3F) = 0;
    field<U>(resource, 0x43) = 0;
    field<U>(resource, 4) = 0;
    field<U>(resource, 0x2A) = 0;
    field<std::uint8_t>(resource, 0x29) = 0;
    invalidate_view_resource_006150b0(resource, nullptr);
    return resource;
}

}
