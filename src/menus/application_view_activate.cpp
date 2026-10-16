#include "application_view_session.h"
#include "view_registry_geometry.h"
#include "view_registry_renderer.h"
#include "../core/task_clock_math.h"
#include "../core/game_server_session_transition.h"
#include "../network/discovery_configuration.h"
#include "../physics/track_coordinates.h"

namespace nr2003::menus {
using pump_detail::field;
using nr::physics::track_one_006e97d8;
using core::session_packet_third_006f49d0;
using network::discovery_minimum_interval_006e9804;

// NR2003.exe 005FB070..005FB272.
__declspec(noinline) std::uint32_t __cdecl activate_application_view_005fb070() {
    struct Capture { void* view; void* surface; std::uint32_t origin, result; };
    volatile Capture saved;
    saved.view = *application_view_00f727b0;
    if (!saved.view || !field<void*>(saved.view, 0x20)) return 0;
    using Query = std::uint32_t(__thiscall*)(void*);
    auto mode = *reinterpret_cast<volatile std::uint32_t*>(application_view_mode_00f727b4);
    if (mode == 0 || mode == 2) {
        auto* table = field<const volatile std::uintptr_t*>(saved.view, 0);
        if (!reinterpret_cast<Query>(table[0x70 / 4])(saved.view)) return 0;
        saved.view = *application_view_00f727b0;
    }
    field<std::uint8_t>(saved.view, 0x32) = 0;
    auto* resource = field<void*>(saved.view, 0x20);
    field<void*>(resource, 0x3D) = saved.view;
    clear_application_registry_flag_005fba00();
    struct Packet {
        std::uint32_t format, width_bits, requested_height, requested_width;
        std::uint32_t logical_width, logical_height, low, high;
    };
    static_assert(sizeof(Packet) == 32);
    volatile Packet packet;
    packet.logical_width = 800;
    packet.logical_height = 600;
    packet.requested_width = 800;
    packet.requested_height = 600;
    packet.format = 0xFFFFFFFFu;
    saved.surface = get_renderer_surface_005d35f0();
    saved.view = *application_view_00f727b0;
    auto* table = field<const volatile std::uintptr_t*>(saved.view, 0);
    using Dimensions = void(__thiscall*)(void*, std::uint32_t*, std::uint32_t*, std::uint32_t*, std::uint32_t*, std::uint32_t*);
    reinterpret_cast<Dimensions>(table[0x64 / 4])(saved.view,
        const_cast<std::uint32_t*>(&packet.logical_width), const_cast<std::uint32_t*>(&packet.logical_height),
        const_cast<std::uint32_t*>(&packet.requested_width), const_cast<std::uint32_t*>(&packet.requested_height),
        const_cast<std::uint32_t*>(&packet.format));
    if (!application_fullscreen_0060e2a0()) {
        table = field<const volatile std::uintptr_t*>(saved.surface, 0);
        bool change = reinterpret_cast<Query>(table[0])(saved.surface) != packet.requested_width;
        if (!change) {
            table = field<const volatile std::uintptr_t*>(saved.surface, 0);
            change = reinterpret_cast<Query>(table[1])(saved.surface) != packet.requested_height;
        }
        if (!change && packet.format != 0xFFFFFFFFu) {
            table = field<const volatile std::uintptr_t*>(saved.surface, 0);
            change = reinterpret_cast<Query>(table[2])(saved.surface) != packet.format;
        }
        if (change) {
            // Stage the three words before the manager callback, as in the native call.
            auto format = packet.format;
            auto height = packet.requested_height;
            auto width = packet.requested_width;
            if (select_view_mode_0060edd0(get_view_manager_0060ebc0(), nullptr, width, height, format) != 1) return 0;
        }
    }
    saved.surface = get_renderer_surface_005d35f0();
    saved.origin = 0;
    table = field<const volatile std::uintptr_t*>(saved.surface, 0);
    packet.low = reinterpret_cast<Query>(table[0])(saved.surface);
    packet.high = 0;
    __asm {
        fild qword ptr packet.low
        fstp dword ptr packet.width_bits
    }
    table = field<const volatile std::uintptr_t*>(saved.surface, 0);
    packet.low = reinterpret_cast<Query>(table[1])(saved.surface);
    packet.high = 0;
    std::uint32_t status;
    __asm {
        fild qword ptr packet.low
        fld dword ptr packet.width_bits
        fdiv st(0), st(1)
        fcomp dword ptr registry_aspect_limit_006f8e34
        fnstsw ax
        and eax, 100h
        mov status, eax
    }
    if (!status) {
        std::uint32_t cropped, original;
        __asm {
            fld dword ptr discovery_minimum_interval_006e9804
            fmul st(0), st(1)
            fmul dword ptr session_packet_third_006f49d0
            fld st(0)
            call core::ftol_006c5018
            mov cropped, eax
            fld dword ptr packet.width_bits
            call core::ftol_006c5018
            mov original, eax
        }
        auto factor = *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_start_00754638);
        auto difference = original - cropped;
        __asm { fstp dword ptr packet.width_bits }
        saved.origin = factor * static_cast<std::uint32_t>(static_cast<std::int32_t>(difference) / 2);
    }
    packet.high = 0;
    packet.low = packet.logical_width;
    // The height remains on ST0 across the native aspect branch.
    __asm {
        fild qword ptr packet.low
    }
    packet.low = packet.logical_height;
    packet.high = 0;
    __asm {
        fdivr dword ptr packet.width_bits
        fstp dword ptr packet.width_bits
        fild qword ptr packet.low
        fdivr st(0), st(1)
        fstp dword ptr packet.low
        fstp st(0)
    }
    auto* manager = get_view_manager_0060ebc0();
    __asm {
        fld dword ptr track_one_006e97d8
        fdiv dword ptr packet.width_bits
    }
    field<std::uint32_t>(manager, 0x16) = packet.width_bits;
    saved.view = *application_view_00f727b0;
    field<std::uint32_t>(manager, 0x1A) = packet.low;
    field<std::uint32_t>(manager, 0x26) = saved.origin;
    __asm {
        mov eax, manager
        fstp dword ptr [eax+1Eh]
        fld dword ptr track_one_006e97d8
        fdiv dword ptr packet.low
        fstp dword ptr [eax+22h]
    }
    table = field<const volatile std::uintptr_t*>(saved.view, 0);
    saved.result = reinterpret_cast<Query>(table[0x20 / 4])(saved.view);
    if (saved.result) *active_view_profile_00f7279c = *application_view_00f727b0;
    return saved.result;
}

// NR2003.exe 005FB280..005FB2B0.
__declspec(noinline) void __cdecl deactivate_application_view_005fb280() {
    struct Capture { void* view; std::uint32_t mode; };
    volatile Capture saved;
    saved.view = *active_view_profile_00f7279c;
    *active_view_profile_00f7279c = nullptr;
    field<std::uint8_t>(saved.view, 0x32) = 0;
    pump_detail::invoke(saved.view, 0x24);
    saved.mode = *reinterpret_cast<volatile std::uint32_t*>(application_view_mode_00f727b4);
    if (saved.mode == 1 || saved.mode == 2) pump_detail::invoke(saved.view, 0x74);
}
}
