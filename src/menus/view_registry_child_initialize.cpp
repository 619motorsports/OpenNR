#include "menus/view_registry_geometry.h"
#include "menus/view_manager_pump.h"
#include <intrin.h>

namespace nr2003::menus {

// Main 00610C30..00610CE8 preserves public-word reads among rectangle clears.
__declspec(noinline) ViewRegistry* __fastcall initialize_child_registry_00610c30(ViewRegistry* registry, void*,
    std::int32_t, std::int32_t, std::int32_t, std::int32_t) {
    using pump_detail::field;
    using U = std::uint32_t;
    auto* home = reinterpret_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    field<U>(registry, 8) = 0;
    const U x = home[0];
    field<U>(registry, 0) = 0;
    const U width = home[2];
    field<U>(registry, 12) = 0;
    const U y = home[1];
    field<U>(registry, 4) = 0;
    const U height = home[3];
    set_registry_rectangle_00610a70(registry, nullptr, static_cast<std::int32_t>(x), static_cast<std::int32_t>(y),
        static_cast<std::int32_t>(x + width - 1u), static_cast<std::int32_t>(y + height - 1u));
    field<std::uint8_t>(registry, 0x10) = 0;
    auto* primary = get_view_registry_00610890();
    const U primary_right = field<U>(primary, 8);
    const U primary_left = field<U>(primary, 0);
    const U primary_top = field<U>(primary, 4);
    const U primary_bottom = field<U>(primary, 12);
    const U left = field<U>(registry, 0);
    const U top = field<U>(registry, 4);
    const U right = field<U>(registry, 8);
    const U bottom = field<U>(registry, 12);
    if (primary_left == left && primary_top == top && primary_right == right && primary_bottom == bottom)
        field<std::uint8_t>(registry, 0x10) = 1;
    field<std::uint8_t>(registry, 0x241D) = 1;
    field<U>(registry, 0xC11) = 0;
    field<U>(registry, 0x1815) = 0;
    field<U>(registry, 0x2419) = 0;
    field<U>(registry, 0x2424) = 0;
    return registry;
}

}
