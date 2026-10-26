#include "menus/view_object_initialize.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86.
#endif

namespace nr2003::menus {

// Main 006150B0..006150C9 retains the full result on both early exits.
__declspec(noinline) void* __fastcall invalidate_view_resource_006150b0(void* resource, void*) {
    auto* bytes = static_cast<std::uint8_t*>(resource);
    if (!*reinterpret_cast<volatile std::uint8_t*>(bytes + 0x18)) return resource;
    auto* registry = *reinterpret_cast<ViewRegistry* volatile*>(bytes + 0x3F);
    if (!registry) return resource;
    return invalidate_registry_rectangle_00611940(
        registry, nullptr, reinterpret_cast<const std::int32_t*>(bytes + 8));
}

__declspec(naked) void __fastcall view_object_noop_006136f0(void*, void*) {
    __asm {
        // MSVC otherwise emits RET 0 instead of the original one-byte RET.
        _emit 0xc3
    }
}

// Main 00611940..00611947 ignores its receiver and rectangle.
__declspec(noinline) ViewRegistry* __fastcall invalidate_registry_rectangle_00611940(ViewRegistry*, void*, const std::int32_t*) {
    return invalidate_primary_registry_00611930();
}

// Main 00611930..0061193C returns the getter result after its BYTE clear.
__declspec(noinline) ViewRegistry* __fastcall invalidate_primary_registry_00611930() {
    auto* registry = get_view_registry_00610890();
    static_cast<volatile ViewRegistry*>(registry)->unknown_241e = 0;
    return registry;
}

}
