#include "view_event_graph.h"

namespace nr2003::menus {

// NR2003.exe 00613700: the original callback exit is a single RET.
void __fastcall finish_view_callback_00613700(void*, void*) {}

// NR2003.exe 006118C0..0061191A.
__declspec(noinline) void* __fastcall hit_registry_resource_006118c0(ViewRegistry* registry, void*, std::int32_t x, std::int32_t y) {
    auto remaining = static_cast<volatile ViewRegistry*>(registry)->resource_count;
    struct Captured { std::int32_t y; void* result; void* resource; std::int32_t x; };
    volatile Captured captured;
    captured.result = nullptr;
    if (remaining <= 0) return nullptr;
    captured.y = static_cast<volatile std::int32_t&>(y);
    auto cursor = reinterpret_cast<std::uintptr_t>(registry) + 0x11;
    do {
        captured.resource = *reinterpret_cast<void* volatile*>(cursor);
        // Each callback can change the caller's actual incoming x word.
        __asm {
            mov eax, dword ptr [ebp + 8]
            mov captured.x, eax
        }
        auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(captured.resource);
        using Hit = std::uint8_t(__thiscall*)(void*, std::int32_t, std::int32_t);
        if (reinterpret_cast<Hit>(table[22])(captured.resource, captured.x, captured.y)) captured.result = captured.resource;
        cursor += 4;
        --remaining;
    } while (remaining);
    return captured.result;
}

// NR2003.exe 00611740..0061175D.
void* __fastcall hit_registry_object_00611740(ViewRegistry* registry, void*, std::int32_t x, std::int32_t y) {
    auto y_value = static_cast<volatile std::int32_t&>(y);
    auto x_value = static_cast<volatile std::int32_t&>(x);
    auto* resource = hit_registry_resource_006118c0(registry, nullptr, x_value, y_value);
    if (!resource) return nullptr;
    return *reinterpret_cast<void* volatile*>(reinterpret_cast<std::uintptr_t>(resource) + 0x43);
}

}
