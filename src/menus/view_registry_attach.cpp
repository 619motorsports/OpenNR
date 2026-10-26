#include "view_registry_registration.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86.
#endif

namespace nr2003::menus {

// Main 00613710..00613732 captures the identity before the second lookup.
__declspec(noinline) bool __fastcall attach_registry_resource_00613710(void* resource, void*) {
    if (!get_view_registry_00610890()) return false;
    auto* identity = *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(resource) + 4);
    auto* registry = get_view_registry_00610890();
    return bind_registry_resource_00610e20(registry, nullptr, identity, resource);
}

}

