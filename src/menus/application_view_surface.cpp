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
        std::uint8_t refresh_byte;
        __asm {
            mov al, byte ptr [ebp+0Ch]
            mov refresh_byte, al
        }
        if (!refresh_byte) {
            __asm {
                mov eax, dword ptr [ebp+8]
                mov output, eax
            }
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
    modes = static_cast<void* volatile&>(renderer_auxiliary_00f5e858);
    __asm {
        mov eax, dword ptr [ebp+8]
        mov output, eax
    }
    *output = modes;
    return 1;
}

// NR2003.exe 005D3600..005D36B9.
__declspec(noinline) std::uint32_t __cdecl select_renderer_mode_005d3600(void* mode) {
    auto* renderer = static_cast<void* volatile&>(renderer_00f5e874);
    if (!renderer || !static_cast<void* volatile&>(renderer_context_00f5e854)) return 0;
    struct Capture { void* mode; void* context; std::int32_t height, width; std::uint32_t status; };
    volatile Capture saved;
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.mode, eax
    }
    auto* table = field<const volatile std::uintptr_t*>(renderer, 0);
    using Select = void*(__thiscall*)(void*, void*);
    saved.context = reinterpret_cast<Select>(table[0x40 / 4])(renderer, saved.mode);
    if (!saved.context) return 0;
    static_cast<void* volatile&>(renderer_surface_00f5e85c) = saved.mode;
    using Query = std::int32_t(__thiscall*)(void*);
    table = field<const volatile std::uintptr_t*>(saved.mode, 0);
    saved.height = reinterpret_cast<Query>(table[1])(saved.mode);
    table = field<const volatile std::uintptr_t*>(saved.mode, 0);
    saved.width = reinterpret_cast<Query>(table[0])(saved.mode);
    auto width = saved.width;
    auto height = saved.height;
    __asm {
        mov eax, width
        mov dword ptr [ebp+8], eax
        fild dword ptr [ebp+8]
        fidiv dword ptr height
        fcomp qword ptr renderer_mode_aspect_limit_006f85d0
        fnstsw ax
        and eax, 100h
        mov saved.status, eax
    }
    if (!saved.status) {
        auto extent = static_cast<std::int32_t>(static_cast<std::uint32_t>(height) * 4u) / 3;
        *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_width_00f5e868) = width;
        *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_extent_00f5e864) = extent;
        auto difference = static_cast<std::int32_t>(static_cast<std::uint32_t>(width) - static_cast<std::uint32_t>(extent));
        *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_stride_00f5e86c) = difference / 2;
        std::int32_t quotient;
        // Keep the original divide-by-zero and signed-overflow faults.
        __asm {
            mov eax, width
            cdq
            idiv extent
            mov quotient, eax
        }
        *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_bounds_enabled_00f5e860) = quotient;
    }
    static_cast<void* volatile&>(renderer_context_00f5e854) = saved.context;
    return 1;
}

// NR2003.exe 0060EDD0..0060EEC5. Incoming manager is unused.
__declspec(noinline) std::uint32_t __fastcall select_view_mode_0060edd0(ViewManager*, void*,
    std::uint32_t width, std::uint32_t height, std::uint32_t format) {
    struct Capture { void* modes; void* mode; std::uint32_t index, format, width, height, right, bottom; };
    volatile Capture saved;
    if (query_renderer_modes_005d35a0(const_cast<void**>(&saved.modes), 0) != 1) return 0;
    saved.index = 0;
    using Count = std::uint32_t(__thiscall*)(void*);
    using Item = void*(__thiscall*)(void*, std::uint32_t);
    auto* table = field<const volatile std::uintptr_t*>(saved.modes, 0);
    if (!reinterpret_cast<Count>(table[2])(saved.modes)) return 0;
    __asm {
        mov eax, dword ptr [ebp+10h]
        mov saved.format, eax
        mov eax, dword ptr [ebp+8]
        mov saved.width, eax
    }
    for (;;) {
        table = field<const volatile std::uintptr_t*>(saved.modes, 0);
        saved.mode = reinterpret_cast<Item>(table[3])(saved.modes, saved.index);
        table = field<const volatile std::uintptr_t*>(saved.mode, 0);
        auto candidate_width = reinterpret_cast<Count>(table[0])(saved.mode);
        bool match = candidate_width == saved.width;
        if (match) {
            table = field<const volatile std::uintptr_t*>(saved.mode, 0);
            auto candidate_height = reinterpret_cast<Count>(table[1])(saved.mode);
            __asm {
                mov eax, dword ptr [ebp+0Ch]
                mov saved.height, eax
            }
            match = candidate_height == saved.height;
        }
        if (match && saved.format != 0xFFFFFFFFu) {
            table = field<const volatile std::uintptr_t*>(saved.mode, 0);
            match = saved.format == reinterpret_cast<Count>(table[2])(saved.mode);
        }
        if (match && (saved.mode == get_renderer_surface_005d35f0() || select_renderer_mode_005d3600(saved.mode) == 1)) break;
        ++saved.index;
        table = field<const volatile std::uintptr_t*>(saved.modes, 0);
        if (saved.index >= reinterpret_cast<Count>(table[2])(saved.modes)) return 0;
    }
    table = field<const volatile std::uintptr_t*>(saved.mode, 0);
    saved.right = reinterpret_cast<Count>(table[0])(saved.mode) - 1u;
    table = field<const volatile std::uintptr_t*>(saved.mode, 0);
    saved.bottom = reinterpret_cast<Count>(table[1])(saved.mode) - 1u;
    set_foreground_rectangle_00619a30(core::game_foreground_view_00f75168, nullptr, 0, 0, saved.right, saved.bottom);
    refresh_registry_geometry_00610b10(get_view_registry_00610890(), nullptr);
    return 1;
}
}
