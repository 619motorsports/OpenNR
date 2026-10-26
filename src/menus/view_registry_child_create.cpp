#include "menus/view_registry_geometry.h"
#include "menus/view_manager_pump.h"
#include <intrin.h>

namespace nr2003::menus {

std::int32_t __cdecl mem_allocate_005cfce4(void**, std::uint32_t);
void __cdecl mem_free_005cfccc(void*);

// Main 006108D0..006109B5 reuses the public height home as the resized buffer output.
__declspec(noinline) ViewRegistry* __cdecl create_child_registry_006108d0(
    std::int32_t, std::int32_t, std::int32_t, std::int32_t) {
    using pump_detail::field;
    using U = std::uint32_t;
    if (!*reinterpret_cast<ViewRegistryArray* volatile*>(&view_registry_array_00f728d0)) return nullptr;
    void* volatile allocation;
    if (!mem_allocate_005cfce4(const_cast<void**>(&allocation), 0x2428u)) return nullptr;
    auto* allocated = static_cast<ViewRegistry*>(allocation);
    if (!allocated) return nullptr;
    auto* home = reinterpret_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U height = home[3], width = home[2], y = home[1], x = home[0];
    auto* result = initialize_child_registry_00610c30(allocated, nullptr, static_cast<std::int32_t>(x),
        static_cast<std::int32_t>(y), static_cast<std::int32_t>(width), static_cast<std::int32_t>(height));
    if (!result) return result;
    auto* array = *reinterpret_cast<ViewRegistryArray* volatile*>(&view_registry_array_00f728d0);
    const U count = field<U>(array, 0);
    const U capacity = field<U>(array, 4);
    if (static_cast<std::int32_t>(count) >= static_cast<std::int32_t>(capacity)) {
        const U growth = field<U>(array, 8);
        const U next_capacity = growth + capacity;
        home[3] = 0;
        if (!mem_allocate_005cfce4(reinterpret_cast<void**>(const_cast<U*>(home + 3)), next_capacity * 4u)) return result;
        field<U>(array, 4) = next_capacity;
        for (U index = 0; static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count); ++index) {
            const U destination = home[3] + index * 4u;
            if (destination) {
                const U source = field<U>(array, 12);
                const U value = field<U>(reinterpret_cast<void*>(source + index * 4u), 0);
                field<U>(reinterpret_cast<void*>(destination), 0) = value;
            }
        }
        auto* previous = field<void*>(array, 12);
        if (previous) mem_free_005cfccc(previous);
        const U replacement = home[3];
        field<U>(array, 12) = replacement;
    }
    const U values = field<U>(array, 12);
    const U destination = values + count * 4u;
    if (destination) field<ViewRegistry*>(reinterpret_cast<void*>(destination), 0) = result;
    field<U>(array, 0) = count + 1u;
    return result;
}

}
