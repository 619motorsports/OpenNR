#include "view_registry_registration.h"
#include <intrin.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86.
#endif

namespace nr2003::menus {

// Main 00610E50..00610F48 reloads the public resource home during ordering.
__declspec(noinline) bool __fastcall insert_registry_resource_00610e50(ViewRegistry* registry, void*, void*) {
    using U = std::uint32_t;
    auto* home = reinterpret_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const U self = reinterpret_cast<U>(registry);
    U resource = home[0];
    const auto count = *reinterpret_cast<const volatile std::int32_t*>(self + 0xC11u);
    for (std::int32_t index = 0; index < count; ++index) {
        if (*reinterpret_cast<const volatile U*>(self + 0x11u + 4u * static_cast<U>(index)) == resource) return true;
    }
    if (count == 0x300) return false;
    std::int32_t position = 0;
    if (count > 0) {
        U cursor = self + 0x11u;
        for (;;) {
            const U existing = *reinterpret_cast<const volatile U*>(cursor);
            auto* table = *reinterpret_cast<const volatile U* const volatile*>(existing);
            const auto existing_order = reinterpret_cast<std::int32_t(__thiscall*)(void*)>(table[4])(reinterpret_cast<void*>(existing));
            table = *reinterpret_cast<const volatile U* const volatile*>(resource);
            const auto order = reinterpret_cast<std::int32_t(__thiscall*)(void*)>(table[4])(reinterpret_cast<void*>(resource));
            if (existing_order > order) break;
            ++position;
            cursor += 4u;
            if (position >= count) break;
            resource = home[0];
        }
        resource = home[0];
    }
    if (count > position) {
        U cursor = self + 0x11u + 4u * static_cast<U>(count);
        U remaining = static_cast<U>(count) - static_cast<U>(position);
        do {
            const U value = *reinterpret_cast<const volatile U*>(cursor - 4u);
            *reinterpret_cast<volatile U*>(cursor) = value;
            cursor -= 4u;
        } while (--remaining != 0);
    }
    *reinterpret_cast<volatile U*>(self + 0x11u + 4u * static_cast<U>(position)) = resource;
    const U live_count = *reinterpret_cast<const volatile U*>(self + 0xC11u);
    *reinterpret_cast<volatile U*>(self + 0xC11u) = live_count + 1u;
    auto* table = *reinterpret_cast<const volatile U* const volatile*>(resource);
    bool secondary = reinterpret_cast<std::uint8_t(__thiscall*)(void*)>(table[0x44 / 4])(reinterpret_cast<void*>(resource)) != 0;
    if (!secondary) {
        table = *reinterpret_cast<const volatile U* const volatile*>(resource);
        secondary = reinterpret_cast<std::uint8_t(__thiscall*)(void*)>(table[0x48 / 4])(reinterpret_cast<void*>(resource)) != 0;
    }
    if (secondary) {
        const U index = *reinterpret_cast<const volatile U*>(self + 0x1815u);
        *reinterpret_cast<volatile U*>(self + 0xC15u + 4u * index) = resource;
        const U live_secondary_count = *reinterpret_cast<const volatile U*>(self + 0x1815u);
        *reinterpret_cast<volatile U*>(self + 0x1815u) = live_secondary_count + 1u;
    }
    table = *reinterpret_cast<const volatile U* const volatile*>(resource);
    reinterpret_cast<void(__thiscall*)(void*, ViewRegistry*)>(table[0x5C / 4])(reinterpret_cast<void*>(resource), registry);
    *reinterpret_cast<volatile U*>(resource + 0x43u) = 0;
    return true;
}

}

