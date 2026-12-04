#include "layout_bitmap_observer.h"
#include "layout_control_lifetime.h"
#include "view_tables.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 0061B180..0061B1E3. Ownership is read after child deletion and its callbacks.
void __fastcall dispose_bitmap_observer_0061b180(void* control, void*) {
    field<void* const*>(control, 0) = layout_bitmap_observer_table_006fa978;
    set_bitmap_observer_0061aee0(control, nullptr, nullptr);
    auto* child = field<void*>(control, 0x12);
    if (child) {
        auto* table = field<const volatile std::uintptr_t*>(child, 0);
        reinterpret_cast<void*(__thiscall*)(void*, std::uint32_t)>(table[1])(child, 1);
        field<void*>(control, 0x12) = nullptr;
        field<void*>(control, 0x1C2) = nullptr;
    }
    auto* bitmap = field<void*>(control, 0x1B1);
    if (bitmap) {
        if (field<std::uint8_t>(control, 0x1B9)) release_profile_bitmap_0061aa50(bitmap);
        else free_tiled_surface_0061a9e0(bitmap);
    }
    dispose_layout_control_base_00609c30(control, nullptr);
}

// Main 0061B210..0061B231 and 0061B240..0061B261 sample the caller flag after disposal.
void* __fastcall destroy_bitmap_observer_sprite_0061b210(void* sprite, void*, std::uint32_t flags) {
    dispose_view_resource_base_00615080(sprite, nullptr);
    if ((flags & 1u) && sprite) mem_free_005cfccc(sprite);
    return sprite;
}

void* __fastcall destroy_bitmap_observer_0061b240(void* control, void*, std::uint32_t flags) {
    dispose_bitmap_observer_0061b180(control, nullptr);
    if ((flags & 1u) && control) mem_free_005cfccc(control);
    return control;
}
}
