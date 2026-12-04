#include "menus/view_registry_dispose.h"
#include "menus/view_manager_pump.h"
#include <intrin.h>

namespace nr2003::menus {

void __cdecl mem_free_005cfccc(void*);

// Main 006109C0..00610A32 retains the native end position when the search misses.
__declspec(noinline) void __cdecl remove_child_registry_006109c0(ViewRegistry*) {
    using pump_detail::field;
    using U = std::uint32_t;
    auto* array = *reinterpret_cast<ViewRegistryArray* volatile*>(&view_registry_array_00f728d0);
    if (!array) return;
    auto* home = reinterpret_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const U child = home[0];
    if (!child) return;
    const U count = field<U>(array, 0);
    U position = 0;
    bool found = false;
    if (static_cast<std::int32_t>(count) > 0) {
        const U values = field<U>(array, 12);
        U cursor = values, index = 0;
        do {
            if (field<U>(reinterpret_cast<void*>(cursor), 0) == child) {
                position = values + index * 4u;
                found = true;
                break;
            }
            ++index;
            cursor += 4u;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
    }
    if (!found) {
        const U values = field<U>(array, 12);
        position = values + count * 4u;
    }
    const U current_count = field<U>(array, 0);
    if (current_count != 0) {
        const U values = field<U>(array, 12);
        U source = position + 4u;
        const U end = values + current_count * 4u;
        while (source != end) {
            const U value = field<U>(reinterpret_cast<void*>(source), 0);
            field<U>(reinterpret_cast<void*>(source - 4u), 0) = value;
            source += 4u;
        }
        field<U>(array, 0) = current_count - 1u;
    }
    dispose_registry_00610cf0(reinterpret_cast<ViewRegistry*>(child), nullptr);
    mem_free_005cfccc(reinterpret_cast<void*>(child));
}

}
