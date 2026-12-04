#include "menus/view_registry_geometry.h"
#include "menus/view_manager_pump.h"

namespace nr2003::menus {

// Main 00610B10..00610B84 keeps the child buffer end across recursive callbacks.
__declspec(noinline) void __fastcall refresh_registry_geometry_00610b10(ViewRegistry* registry, void*) {
    using pump_detail::field;
    using U = std::uint32_t;
    auto* primary = *reinterpret_cast<ViewRegistry* volatile*>(&view_registry_00f728a4);
    if (registry == primary) {
        auto* array = *reinterpret_cast<ViewRegistryArray* volatile*>(&view_registry_array_00f728d0);
        if (array) {
            U cursor = field<U>(array, 12);
            const U count = field<U>(array, 0);
            const U end = cursor + count * 4u;
            while (cursor != end) {
                auto* child = field<ViewRegistry*>(reinterpret_cast<void*>(cursor), 0);
                refresh_registry_geometry_00610b10(child, nullptr);
                cursor += 4u;
            }
        }
    }
    if (field<std::uint8_t>(registry, 0x10) != 0) {
        using Dimension = U(__thiscall*)(void*);
        auto* surface = get_renderer_surface_005d35f0();
        auto* table = field<const volatile std::uintptr_t*>(surface, 0);
        const U bottom = reinterpret_cast<Dimension>(table[1])(surface) - 1u;
        table = field<const volatile std::uintptr_t*>(surface, 0);
        const U right = reinterpret_cast<Dimension>(table[0])(surface) - 1u;
        set_registry_rectangle_00610a70(registry, nullptr, 0, 0,
            static_cast<std::int32_t>(right), static_cast<std::int32_t>(bottom));
    }
    field<std::uint8_t>(registry, 0x241E) = 0;
}

}
