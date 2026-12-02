#include "menus/view_tables.h"

namespace nr2003::menus {

// Main 005FC770.
bool __fastcall view_object_ready_005fc770(void*, void*) { return true; }

// Main 005FC780.
void __fastcall view_object_idle_005fc780(void*, void*) {}

// Main 006136A0.
std::uint32_t __fastcall view_object_code_006136a0(void*, void*, std::uint32_t) { return 0xf00eu; }

// Main 005FC7D0.
std::int32_t __fastcall view_resource_order_005fc7d0(void* resource, void*) {
    return *reinterpret_cast<const volatile std::int32_t*>(static_cast<const std::uint8_t*>(resource) + 0x2e);
}

// Main 005FC7E0.
void __fastcall view_resource_notify_005fc7e0(void* resource, void*) {
    auto* table = *static_cast<void* const**>(resource);
    reinterpret_cast<void(__thiscall*)(void*)>(table[0x1c / 4])(resource);
}

// Main 005FC7F0.
std::uint8_t __fastcall view_resource_live_005fc7f0(void* resource, void*) {
    return *reinterpret_cast<const volatile std::uint8_t*>(static_cast<const std::uint8_t*>(resource) + 0x3e);
}

// Main 005FC800.
bool __fastcall view_resource_ready_005fc800(void*, void*) { return true; }

// Main 005FC810.
void __fastcall view_resource_entry_12_005fc810(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {}

// Main 005FC820.
void __fastcall view_resource_entry_11_005fc820(void*, void*) {}

// Main 005FC830.
bool __fastcall view_resource_entry_13_005fc830(void*, void*, std::uint32_t) { return false; }

// Main 005FC840.
void __fastcall view_resource_entry_15_005fc840(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {}

// Main 005FC850.
void __fastcall view_resource_entry_14_005fc850(void*, void*) {}

// Main 005FC860.
bool __fastcall view_resource_entry_16_005fc860(void*, void*, std::uint32_t) { return false; }

// Main 005FC870.
bool __fastcall view_resource_entry_17_005fc870(void*, void*) { return false; }

// Main 005FC880.
bool __fastcall view_resource_entry_18_005fc880(void*, void*) { return false; }

// Main 005FC890.
void __fastcall view_resource_entry_19_005fc890(void*, void*, std::uint32_t) {}

// Main 005FC8A0.
void __fastcall view_resource_entry_20_005fc8a0(void*, void*, std::uint32_t) {}

// Main 005FC8B0..005FC8E6.
__declspec(noinline) std::uint32_t __fastcall view_resource_contains_005fc8b0(void* resource, void*, std::int32_t x, std::int32_t y) {
    auto* bytes = static_cast<std::uint8_t*>(resource);
    if (!*reinterpret_cast<const volatile std::uint8_t*>(bytes + 0x18)) return 0;
    if (*reinterpret_cast<const volatile std::int32_t*>(bytes + 8) > x) return 0;
    if (*reinterpret_cast<const volatile std::int32_t*>(bytes + 0xC) > y) return 0;
    if (*reinterpret_cast<const volatile std::int32_t*>(bytes + 0x10) < x) return 0;
    return *reinterpret_cast<const volatile std::int32_t*>(bytes + 0x14) >= y;
}

// Main 005FC8F0.
bool __fastcall view_resource_entry_24_005fc8f0(void*, void*) { return false; }

// Main 005FC900.
bool __fastcall view_resource_entry_25_005fc900(void*, void*) { return false; }

}
