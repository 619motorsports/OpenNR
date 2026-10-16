#include "view_registry_renderer.h"
#include "bff_input.h"

namespace nr2003::menus {

void __cdecl begin_registry_renderer_005d4430(std::int32_t first, std::int32_t second) {
    auto second_value = static_cast<volatile std::int32_t&>(second);
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto first_value = static_cast<volatile std::int32_t&>(first);
    auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(receiver);
    using Callback = void(__thiscall*)(void*, std::int32_t, std::int32_t);
    reinterpret_cast<Callback>(table[5])(receiver, first_value, second_value);
}

void __cdecl set_registry_renderer_bounds_005d43c0(std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height) {
    auto height_value = static_cast<volatile std::int32_t&>(height);
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    struct Coordinates { std::int32_t x, width; };
    volatile Coordinates captured;
    captured.x = static_cast<volatile std::int32_t&>(x);
    auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(receiver);
    captured.width = static_cast<volatile std::int32_t&>(width);
    auto y_value = static_cast<volatile std::int32_t&>(y);
    using Callback = void(__thiscall*)(void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
    reinterpret_cast<Callback>(table[3])(receiver, captured.x, y_value, captured.width, height_value);
    if (*reinterpret_cast<volatile std::uint32_t*>(registry_renderer_bounds_enabled_00f5e860)) {
        auto left = *reinterpret_cast<volatile std::int32_t*>(registry_renderer_left_0075463c);
        auto first = captured.x;
        if (first < left) *reinterpret_cast<volatile std::int32_t*>(registry_renderer_left_0075463c) = first;
        auto right = *reinterpret_cast<volatile std::int32_t*>(registry_renderer_right_00f5e870);
        auto end = static_cast<std::uint32_t>(first) + static_cast<std::uint32_t>(captured.width);
        if (static_cast<std::int32_t>(end) > right)
            *reinterpret_cast<volatile std::int32_t*>(registry_renderer_right_00f5e870) = static_cast<std::int32_t>(end);
    }
}

void __cdecl set_registry_renderer_viewport_005d4380(std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height) {
    auto height_value = static_cast<volatile std::int32_t&>(height);
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto width_value = static_cast<volatile std::int32_t&>(width);
    auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(receiver);
    auto y_value = static_cast<volatile std::int32_t&>(y);
    auto x_value = static_cast<volatile std::int32_t&>(x);
    using Callback = void(__thiscall*)(void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
    reinterpret_cast<Callback>(table[20])(receiver, x_value, y_value, width_value, height_value);
}

void __cdecl present_registry_renderer_005d4100(std::uint32_t flags, const void* color) {
    if (*reinterpret_cast<volatile std::uint32_t*>(registry_renderer_bounds_enabled_00f5e860)) {
        auto start = *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_start_00754638);
        auto left = *reinterpret_cast<volatile std::int32_t*>(registry_renderer_left_0075463c);
        auto stride = *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_stride_00f5e86c);
        auto first = start * stride;
        if (left >= static_cast<std::int32_t>(first)) {
            auto extent = *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_extent_00f5e864);
            auto end = extent + first;
            auto right = *reinterpret_cast<volatile std::int32_t*>(registry_renderer_right_00f5e870);
            if (right <= static_cast<std::int32_t>(end))
                *reinterpret_cast<volatile std::uint8_t*>(&flags) = 1;
        }
        *reinterpret_cast<volatile std::int32_t*>(registry_renderer_left_0075463c) = 0xFFFF;
        *reinterpret_cast<volatile std::int32_t*>(registry_renderer_right_00f5e870) = 0;
    }
    auto* color_value = static_cast<const void* volatile&>(color);
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto flags_value = static_cast<volatile std::uint32_t&>(flags);
    auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(receiver);
    using Callback = void(__thiscall*)(void*, std::uint32_t, const void*);
    reinterpret_cast<Callback>(table[18])(receiver, flags_value, color_value);
}

}
