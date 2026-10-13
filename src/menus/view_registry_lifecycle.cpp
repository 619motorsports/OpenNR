#include "view_registry.h"
#include "runtime/rts.h"

namespace nr2003::menus {

ViewRegistry* view_registry_00f728a4 = nullptr;
ViewRegistryArray* view_registry_array_00f728d0 = nullptr;

ViewRegistry* __cdecl get_view_registry_00610890() {
    if (!view_registry_00f728a4) {
        void* allocation;
        const auto status = ::_memAlloc(&allocation, 0x2428);
        view_registry_00f728a4 = static_cast<int>(status) == 0 || !allocation ? nullptr
            : initialize_view_registry_00610b90(static_cast<ViewRegistry*>(allocation), nullptr);
    }
    return view_registry_00f728a4;
}

ViewRegistry* __fastcall initialize_view_registry_00610b90(ViewRegistry* registry, void*) {
    registry->rectangle[2] = 0;
    registry->flag_241d = 1;
    registry->flag_10 = 1;
    registry->rectangle[0] = registry->rectangle[1] = registry->rectangle[3] = 0;
    registry->flag_241f = 0;
    registry->value_2424 = 0;
    registry->resource_count = registry->secondary_count = registry->identity_count = 0;
    void* allocation;
    const auto status = ::_memAlloc(&allocation, 16);
    if (static_cast<int>(status) != 0 && allocation) {
        auto* array = static_cast<ViewRegistryArray*>(allocation);
        array->count = 0;
        array->capacity = array->growth = 4;
        if (static_cast<int>(::_memAlloc(reinterpret_cast<void**>(&array->values), 16)) == 0)
            array->values = nullptr;
        view_registry_array_00f728d0 = array;
    } else view_registry_array_00f728d0 = nullptr;
    return registry;
}

}
