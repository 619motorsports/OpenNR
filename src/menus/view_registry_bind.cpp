#include "view_registry_registration.h"
#include <intrin.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86.
#endif

namespace nr2003::menus {

// Main 00610DA0..00610E12 reloads the identity after its callback.
__declspec(noinline) bool __fastcall bind_registry_identity_00610da0(ViewRegistry* registry, void*, void*, void*) {
    using U = std::uint32_t;
    auto* homes = reinterpret_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    U identity = homes[0];
    const bool inserted = insert_registry_resource_00610e50(registry, nullptr, reinterpret_cast<void*>(identity));
    if (!inserted) return inserted;
    const U resource = homes[1];
    auto* table = *reinterpret_cast<const volatile U* const volatile*>(identity);
    *reinterpret_cast<volatile U*>(identity + 0x43u) = resource;
    reinterpret_cast<void(__thiscall*)(void*)>(table[2])(reinterpret_cast<void*>(identity));
    identity = *reinterpret_cast<const volatile U*>(identity + 0x43u);
    if (!identity) return inserted;
    table = *reinterpret_cast<const volatile U* const volatile*>(identity);
    if (!reinterpret_cast<std::uint8_t(__thiscall*)(void*)>(table[0x5C / 4])(reinterpret_cast<void*>(identity))) return inserted;
    const U self = reinterpret_cast<U>(registry);
    const auto count = *reinterpret_cast<const volatile std::int32_t*>(self + 0x2419u);
    std::int32_t index = 0;
    while (index < count) {
        const U entry = *reinterpret_cast<const volatile U*>(self + 0x1819u + 4u * static_cast<U>(index));
        if (entry == identity) break;
        ++index;
    }
    if (index == count) {
        *reinterpret_cast<volatile U*>(self + 0x1819u + 4u * static_cast<U>(count)) = identity;
        const U live_count = *reinterpret_cast<const volatile U*>(self + 0x2419u);
        *reinterpret_cast<volatile U*>(self + 0x2419u) = live_count + 1u;
    }
    return inserted;
}

// Main 00610E20..00610E46 retains the insertion result across the callback.
__declspec(noinline) bool __fastcall bind_registry_resource_00610e20(ViewRegistry* registry, void*, void*, void*) {
    using U = std::uint32_t;
    auto* homes = reinterpret_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const U identity = homes[0];
    const bool inserted = insert_registry_resource_00610e50(registry, nullptr, reinterpret_cast<void*>(identity));
    if (inserted) {
        const U resource = homes[1];
        auto* table = *reinterpret_cast<const volatile U* const volatile*>(identity);
        *reinterpret_cast<volatile U*>(identity + 0x43u) = resource;
        reinterpret_cast<void(__thiscall*)(void*)>(table[2])(reinterpret_cast<void*>(identity));
    }
    return inserted;
}

}

