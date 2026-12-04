#include "menus/view_object.h"
#include "menus/view_manager_pump.h"
#include "menus/view_registry_dispose.h"

namespace nr2003::menus {

// Main 00613620..00613627 changes only the low callback-result BYTE.
__declspec(noinline) std::uint32_t __fastcall activate_view_object_00613620(void* view, void*) {
    auto* table = pump_detail::field<const volatile std::uintptr_t*>(view, 0);
    const auto result = reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(table[8])(view);
    return (result & 0xFFFFFF00u) | 1u;
}

// Main 00613630..00613634 forwards the complete callback result.
__declspec(noinline) std::uint32_t __fastcall deactivate_view_object_00613630(void* view, void*) {
    auto* table = pump_detail::field<const volatile std::uintptr_t*>(view, 0);
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(table[7])(view);
}

// Main 00613640..00613658 reads the parent after the child callback.
__declspec(noinline) std::uint32_t __fastcall notify_view_object_00613640(void* view, void*) {
    using pump_detail::field;
    using Callback = std::uint32_t(__thiscall*)(void*);
    auto* child = field<void*>(view, 4);
    auto* table = field<const volatile std::uintptr_t*>(child, 0);
    const auto result = reinterpret_cast<Callback>(table[5])(child);
    auto* parent = field<void*>(view, 0xA);
    if (!parent) return result;
    table = field<const volatile std::uintptr_t*>(parent, 0);
    return reinterpret_cast<Callback>(table[2])(parent);
}

// Main 00613660..00613667 forwards the complete child callback result.
__declspec(noinline) std::uint32_t __fastcall forward_view_object_00613660(void* view, void*) {
    auto* child = pump_detail::field<void*>(view, 4);
    auto* table = pump_detail::field<const volatile std::uintptr_t*>(child, 0);
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(table[6])(child);
}

// Main 00613670..00613692 preserves overlapping coordinate reads and callback EAX.
__declspec(noinline) std::uint32_t __fastcall move_view_object_00613670(void* view, void*, const std::int32_t* coordinates) {
    using pump_detail::field;
    using U = std::uint32_t;
    const auto* point = reinterpret_cast<const volatile U*>(coordinates);
    const U first_x = point[0], first_y = point[1];
    field<U>(view, 0xE) = first_x;
    const U next_y = point[1], next_x = point[0];
    field<U>(view, 0x12) = next_y;
    auto* child = field<void*>(view, 4);
    auto* table = field<const volatile std::uintptr_t*>(child, 0);
    return reinterpret_cast<U(__thiscall*)(void*, U, U)>(table[7])(child, next_x, first_y);
}

// Main 006136B0..006136CD snapshots the flag before publishing the enabled BYTE.
__declspec(noinline) std::uint32_t __fastcall enable_view_object_006136b0(void* view, void*) {
    using pump_detail::field;
    const auto flag = field<std::uint8_t>(view, 0x16);
    field<std::uint8_t>(view, 9) = 1;
    auto* child = field<void*>(view, 4);
    auto* table = field<const volatile std::uintptr_t*>(child, 0);
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*, std::int32_t)>(table[3])(child, flag ? -10 : 6);
}

// Main 006136D0..006136ED retains the native five-versus-minus-ten command.
__declspec(noinline) std::uint32_t __fastcall disable_view_object_006136d0(void* view, void*) {
    using pump_detail::field;
    const auto flag = field<std::uint8_t>(view, 0x16);
    field<std::uint8_t>(view, 9) = 0;
    auto* child = field<void*>(view, 4);
    auto* table = field<const volatile std::uintptr_t*>(child, 0);
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*, std::int32_t)>(table[3])(child, flag ? -10 : 5);
}

}
