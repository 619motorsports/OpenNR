#include "menus/view_registry_dispose.h"
#include "menus/view_manager_pump.h"

namespace nr2003::menus {

void __cdecl mem_free_005cfccc(void*);

// Main 00610CF0..00610D9B reads the child from the compacted buffer.
__declspec(noinline) void __fastcall dispose_registry_00610cf0(ViewRegistry* registry, void*) {
    using pump_detail::field;
    using U = std::uint32_t;
    if (registry != *reinterpret_cast<ViewRegistry* volatile*>(&view_registry_00f728a4)) return;
    auto* array = *reinterpret_cast<ViewRegistryArray* volatile*>(&view_registry_array_00f728d0);
    if (array && field<std::int32_t>(array, 0) > 0) {
        do {
            const U count = field<U>(array, 0);
            const U values = field<U>(array, 12);
            if (count != 0) {
                U source = values + 4u;
                const U end = values + count * 4u;
                while (source != end) {
                    const U value = field<U>(reinterpret_cast<void*>(source), 0);
                    field<U>(reinterpret_cast<void*>(source - 4u), 0) = value;
                    source += 4u;
                }
                field<U>(array, 0) = count - 1u;
            }
            auto* child = field<ViewRegistry*>(reinterpret_cast<void*>(values), 0);
            if (child) {
                dispose_registry_00610cf0(child, nullptr);
                mem_free_005cfccc(child);
                array = *reinterpret_cast<ViewRegistryArray* volatile*>(&view_registry_array_00f728d0);
            }
        } while (field<std::int32_t>(array, 0) > 0);
    }
    if (array) {
        auto* values = field<void*>(array, 12);
        if (values) {
            mem_free_005cfccc(values);
            field<U>(array, 12) = 0;
            field<U>(array, 0) = 0;
            field<U>(array, 4) = 0;
        }
        mem_free_005cfccc(array);
    }
    *reinterpret_cast<ViewRegistryArray* volatile*>(&view_registry_array_00f728d0) = nullptr;
}

}
