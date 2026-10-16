#include "view_registry_renderer.h"
#include "bff_input.h"

namespace nr2003::menus {

// NR2003.exe 005D4410..005D4420.
__declspec(noinline) void __cdecl query_registry_renderer_005d4410(std::uint32_t* output) {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* captured_output = static_cast<std::uint32_t* volatile&>(output);
    auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(receiver);
    using Query = void(__thiscall*)(void*, std::uint32_t*);
    reinterpret_cast<Query>(table[6])(receiver, captured_output);
}

// NR2003.exe 005D4180..005D427D.
void __cdecl fill_registry_renderer_005d4180(volatile std::int32_t x, volatile std::int32_t y,
    volatile std::int32_t width, volatile std::int32_t height, const void* volatile color) {
    const auto enabled = *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_bounds_enabled_00f5e860);
    struct Captured { std::int32_t x, width; };
    volatile Captured captured;
    captured.x = 0;
    captured.width = static_cast<volatile std::int32_t&>(width);
    struct Rectangle { std::int32_t height, y, width, x; };
    Rectangle saved;
    saved.x = 0;
    saved.y = 0;
    saved.width = 0;
    saved.height = 0;
    bool restore = false;
    if (enabled && static_cast<std::uint32_t>(captured.width) ==
        *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_extent_00f5e864)) {
        captured.width = *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_width_00f5e868);
        std::uint32_t query[2] = {0, 0};
        auto start = *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_start_00754638);
        auto stride = *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_stride_00f5e86c);
        volatile std::uint32_t offset = start * stride;
        restore = true;
        query_registry_renderer_005d4410(query);
        if (!query[0]) captured.x = static_cast<std::int32_t>(0u - offset);
        auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
        auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(receiver);
        using Bounds = void(__thiscall*)(void*, std::int32_t*, std::int32_t*, std::int32_t*, std::int32_t*);
        reinterpret_cast<Bounds>(table[4])(receiver, &saved.x, &saved.y, &saved.width, &saved.height);
        set_registry_renderer_bounds_005d43c0(0, saved.y, captured.width, saved.height);
        set_registry_renderer_viewport_005d4380(captured.x, 0, captured.width, saved.height);
    } else {
        captured.x = static_cast<volatile std::int32_t&>(x);
    }
    // MSVC otherwise copies this incoming word before the query callbacks.
    const void* color_value;
    __asm {
        mov eax, dword ptr [ebp + 18h]
        mov color_value, eax
    }
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto height_value = static_cast<volatile std::int32_t&>(height);
    auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(receiver);
    auto y_value = static_cast<volatile std::int32_t&>(y);
    using Fill = void(__thiscall*)(void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, const void*);
    reinterpret_cast<Fill>(table[33])(receiver, captured.x, y_value, captured.width, height_value, color_value);
    if (restore) {
        auto saved_height = static_cast<volatile std::int32_t&>(saved.height);
        receiver = static_cast<void* volatile&>(renderer_00f5e874);
        auto saved_width = static_cast<volatile std::int32_t&>(saved.width);
        table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(receiver);
        auto saved_y = static_cast<volatile std::int32_t&>(saved.y);
        auto saved_x = static_cast<volatile std::int32_t&>(saved.x);
        using Restore = void(__thiscall*)(void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
        reinterpret_cast<Restore>(table[3])(receiver, saved_x, saved_y, saved_width, saved_height);
    }
}

}
