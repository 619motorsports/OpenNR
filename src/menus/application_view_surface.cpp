#include "application_view_session.h"
#include "view_registry_geometry.h"
#include "view_registry_renderer.h"
#include "bff_input.h"
#include "../graphics/main_renderer.h"
#include "../core/task_state_exchange.h"

namespace nr2003::menus {
using pump_detail::field;

// Keep the original 64-bit limit for the x87 comparison.
const double renderer_mode_aspect_limit_006f85d0 = 0x1.570a3d70a3d71p+0;

// NR2003.exe 005D35A0..005D35EA.
__declspec(noinline) std::uint32_t __cdecl query_renderer_modes_005d35a0(void** output, std::uint32_t refresh) {
    auto* modes = static_cast<void* volatile&>(renderer_auxiliary_00f5e858);
    if (modes) {
        if (!static_cast<std::uint8_t>(refresh)) {
            *output = modes;
            return 1;
        }
        pump_detail::invoke(modes, 4);
        static_cast<void* volatile&>(renderer_auxiliary_00f5e858) = nullptr;
    }
    auto* renderer = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = field<const volatile std::uintptr_t*>(renderer, 0);
    using Query = std::uint32_t(__thiscall*)(void*, void**);
    if (reinterpret_cast<Query>(table[0x30 / 4])(renderer, &renderer_auxiliary_00f5e858) != 1) return 0;
    *output = static_cast<void* volatile&>(renderer_auxiliary_00f5e858);
    return 1;
}

// NR2003.exe 005D3600..005D36B9.
__declspec(noinline) std::uint32_t __cdecl select_renderer_mode_005d3600(void* mode) {
    auto* renderer = static_cast<void* volatile&>(renderer_00f5e874);
    if (!renderer || !static_cast<void* volatile&>(renderer_context_00f5e854)) return 0;
    auto* table = field<const volatile std::uintptr_t*>(renderer, 0);
    using Select = void*(__thiscall*)(void*, void*);
    void* context = reinterpret_cast<Select>(table[0x40 / 4])(renderer, mode);
    if (!context) return 0;
    static_cast<void* volatile&>(renderer_surface_00f5e85c) = mode;
    using Query = std::int32_t(__thiscall*)(void*);
    table = field<const volatile std::uintptr_t*>(mode, 0);
    const std::int32_t height = reinterpret_cast<Query>(table[1])(mode);
    table = field<const volatile std::uintptr_t*>(mode, 0);
    const std::int32_t width = reinterpret_cast<Query>(table[0])(mode);
    if (!(static_cast<double>(width) / static_cast<double>(height) < renderer_mode_aspect_limit_006f85d0)) {
        auto extent = static_cast<std::int32_t>(static_cast<std::uint32_t>(height) * 4u) / 3;
        *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_width_00f5e868) = static_cast<std::uint32_t>(width);
        *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_extent_00f5e864) = static_cast<std::uint32_t>(extent);
        auto difference = static_cast<std::int32_t>(static_cast<std::uint32_t>(width) - static_cast<std::uint32_t>(extent));
        *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_stride_00f5e86c) = static_cast<std::uint32_t>(difference / 2);
        const std::int32_t quotient = width / extent;
        *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_bounds_enabled_00f5e860) = static_cast<std::uint32_t>(quotient);
    }
    static_cast<void* volatile&>(renderer_context_00f5e854) = context;
    return 1;
}

// NR2003.exe 0060EDD0..0060EEC5. Incoming manager is unused.
__declspec(noinline) std::uint32_t __fastcall select_view_mode_0060edd0(ViewManager*, void*,
    std::uint32_t width, std::uint32_t height, std::uint32_t format) {
    void* modes = nullptr;
    if (query_renderer_modes_005d35a0(&modes, 0) != 1) return 0;
    std::uint32_t index = 0;
    using Count = std::uint32_t(__thiscall*)(void*);
    using Item = void*(__thiscall*)(void*, std::uint32_t);
    auto* table = field<const volatile std::uintptr_t*>(modes, 0);
    if (!reinterpret_cast<Count>(table[2])(modes)) return 0;
    void* mode = nullptr;
    for (;;) {
        table = field<const volatile std::uintptr_t*>(modes, 0);
        mode = reinterpret_cast<Item>(table[3])(modes, index);
        table = field<const volatile std::uintptr_t*>(mode, 0);
        auto candidate_width = reinterpret_cast<Count>(table[0])(mode);
        bool match = candidate_width == width;
        if (match) {
            table = field<const volatile std::uintptr_t*>(mode, 0);
            auto candidate_height = reinterpret_cast<Count>(table[1])(mode);
            match = candidate_height == height;
        }
        if (match && format != 0xFFFFFFFFu) {
            table = field<const volatile std::uintptr_t*>(mode, 0);
            match = format == reinterpret_cast<Count>(table[2])(mode);
        }
        if (match && (mode == get_renderer_surface_005d35f0() || select_renderer_mode_005d3600(mode) == 1)) break;
        ++index;
        table = field<const volatile std::uintptr_t*>(modes, 0);
        if (index >= reinterpret_cast<Count>(table[2])(modes)) return 0;
    }
    table = field<const volatile std::uintptr_t*>(mode, 0);
    const std::uint32_t right = reinterpret_cast<Count>(table[0])(mode) - 1u;
    table = field<const volatile std::uintptr_t*>(mode, 0);
    const std::uint32_t bottom = reinterpret_cast<Count>(table[1])(mode) - 1u;
    set_foreground_rectangle_00619a30(core::game_foreground_view_00f75168, nullptr, 0, 0, right, bottom);
    refresh_registry_geometry_00610b10(get_view_registry_00610890(), nullptr);
    return 1;
}
}
