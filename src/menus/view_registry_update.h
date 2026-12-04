#pragma once

#include "view_tables.h"

namespace nr2003::menus {

extern std::uint8_t registry_secondary_recursion_0075651d[];
extern std::uint8_t registry_identity_recursion_0075651e[];

std::uint8_t __fastcall update_registry_clock_00611090(ViewRegistry*);
std::uint8_t __fastcall update_registry_secondary_006110e0(ViewRegistry*, void*, std::uint32_t, std::uint32_t);
std::uint8_t __fastcall update_registry_identities_00611210(ViewRegistry*, void*, std::uint32_t);

template<class F> inline F registry_resource_method(void* resource, std::uint32_t slot) {
    auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(resource);
    return reinterpret_cast<F>(table[slot]);
}

}
