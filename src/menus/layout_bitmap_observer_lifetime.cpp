#include "layout_bitmap_observer.h"
#include "layout_control_lifetime.h"
#include "view_tables.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
using pump_detail::field;

// Main 0061B180..0061B1E3. Ownership is read after child deletion and its callbacks.
__declspec(noinline) void __fastcall dispose_bitmap_observer_0061b180(void* control, void*) {
    struct Capture { void* control; }; volatile Capture saved;
    saved.control = control;
    field<void* const*>(saved.control, 0) = layout_bitmap_observer_table_006fa978;
    set_bitmap_observer_0061aee0(saved.control, nullptr, nullptr);
    auto* child = field<void*>(saved.control, 0x12);
    if (child) {
        auto* table = field<const volatile std::uintptr_t*>(child, 0);
        reinterpret_cast<void*(__thiscall*)(void*, std::uint32_t)>(table[1])(child, 1);
        field<void*>(saved.control, 0x12) = nullptr;
        field<void*>(saved.control, 0x1C2) = nullptr;
    }
    auto* bitmap = field<void*>(saved.control, 0x1B1);
    if (bitmap) {
        if (field<std::uint8_t>(saved.control, 0x1B9)) release_profile_bitmap_0061aa50(bitmap);
        else free_tiled_surface_0061a9e0(bitmap);
    }
    dispose_layout_control_base_00609c30(saved.control, nullptr);
}

// Main 0061B210..0061B231 and 0061B240..0061B261 sample the caller flag after disposal.
__declspec(noinline) void* __fastcall destroy_bitmap_observer_sprite_0061b210(void* sprite, void*, std::uint32_t) {
    struct Capture { void* object; volatile std::uint32_t* home; }; volatile Capture saved;
    saved.object = sprite;
    __asm { lea eax, [ebp+8] }
    __asm { mov saved.home, eax }
    dispose_view_resource_base_00615080(saved.object, nullptr);
    if ((reinterpret_cast<volatile std::uint8_t*>(saved.home)[0] & 1u) && saved.object) mem_free_005cfccc(saved.object);
    return saved.object;
}
__declspec(noinline) void* __fastcall destroy_bitmap_observer_0061b240(void* control, void*, std::uint32_t) {
    struct Capture { void* object; volatile std::uint32_t* home; }; volatile Capture saved;
    saved.object = control;
    __asm { lea eax, [ebp+8] }
    __asm { mov saved.home, eax }
    dispose_bitmap_observer_0061b180(saved.object, nullptr);
    if ((reinterpret_cast<volatile std::uint8_t*>(saved.home)[0] & 1u) && saved.object) mem_free_005cfccc(saved.object);
    return saved.object;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
