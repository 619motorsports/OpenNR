#include "menus/view_object.h"
#include "menus/view_registry_dispose.h"
#include "menus/view_manager_pump.h"

namespace nr2003::menus {

// shortcut: callback volatile registers differ; retain ABI frames if callers require them.
// Main 006135C0..00613610 retains parent, child, and registry capture epochs.
__declspec(noinline) void __fastcall dispose_view_object_006135c0(void* view, void*) {
    using pump_detail::field;
    auto* parent = field<void*>(view, 0xA);
    field<void* const*>(view, 0) = view_object_table_006fa028;
    if (parent && field<void*>(parent, 0x47) == view)
        field<void*>(parent, 0x47) = nullptr;
    auto* child = field<void*>(view, 4);
    if (child) {
        auto* table = field<const volatile std::uintptr_t*>(child, 0);
        reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(table[1])(child, 1);
        field<void*>(view, 4) = nullptr;
    }
    auto* registry = field<ViewRegistry*>(view, 0x17);
    if (registry) {
        get_view_registry_00610890();
        remove_child_registry_006109c0(registry);
        field<ViewRegistry*>(view, 0x17) = nullptr;
    }
}

}
