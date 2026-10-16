#include "view_registry_finalizers.h"
#include "view_registry.h"
#include "view_registry_renderer.h"
#include "core/task_feedback.h"
#include "graphics/startup_window.h"
#include "physics/track_coordinates.h"

namespace nr2003::menus {

// NR2003.exe 00610480..0061048D.
__declspec(noinline) std::uint32_t __cdecl registry_overlay_disabled_00610480() {
    return !*reinterpret_cast<volatile std::uint8_t*>(registry_overlay_guard_007564d1);
}

// NR2003.exe 00610780..00610783. The staged float is not a formal argument.
__declspec(noinline) std::uint32_t __fastcall registry_view_offset_00610780(ViewManager* view, void*) {
    return static_cast<volatile std::uint32_t&>(view->value_26);
}

// NR2003.exe 006105B0..0061063E.
void __fastcall finish_registry_overlay_006105b0(ViewManager* view, void*) {
    ViewManager* volatile captured_view = view;
    if (!*reinterpret_cast<volatile std::uint8_t*>(registry_overlay_ready_007564d0)) return;
    if (registry_overlay_disabled_00610480()) return;
    auto index = *reinterpret_cast<volatile std::uint32_t*>(registry_overlay_index_00f7287c);
    auto* receiver = static_cast<void* volatile&>(registry_overlay_resources_00f72810[index]);
    struct Packet { std::uint32_t color; float scale_x, scale_y; std::uint32_t zero[5]; };
    volatile Packet packet;
    for (int i = 4; i >= 0; --i) packet.zero[i] = 0;
    packet.scale_y = 1.0f;
    auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(receiver);
    packet.scale_x = 1.0f;
    nr2003::graphics::construct_startup_color_00465b80(
        reinterpret_cast<std::uint8_t*>(const_cast<Packet*>(&packet)), nullptr, 255, 255, 255, 255);
    float y;
    auto height = *reinterpret_cast<volatile std::int32_t*>(registry_overlay_height_00f72878);
    __asm {
        fild height
        fstp y
    }
    auto offset = registry_view_offset_00610780(captured_view, nullptr);
    auto width = *reinterpret_cast<volatile std::uint32_t*>(registry_overlay_width_00f72874);
    auto difference = width - offset;
    index = *reinterpret_cast<volatile std::uint32_t*>(registry_overlay_index_00f7287c);
    float x;
    auto* resources = registry_overlay_resources_00f72810;
    __asm {
        fild difference
        mov eax, index
        mov edx, resources
        mov ecx, [edx + eax*4]
        mov receiver, ecx
        fstp x
    }
    using Draw = void(__thiscall*)(void*, std::uint32_t, float, float, std::uint32_t,
        float, float, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    reinterpret_cast<Draw>(table[2])(receiver, 0, x, y, packet.color, packet.scale_x,
        packet.scale_y, packet.zero[0], packet.zero[1], packet.zero[2], packet.zero[3], packet.zero[4]);
}

// NR2003.exe 00610640..0061077B.
void __cdecl finish_registry_load_00610640() {
    if (nr2003::core::foreground_request_mode_005f8a20() != 2) return;
    if (!*reinterpret_cast<void* volatile*>(registry_load_overlay_00f72880)) return;
    auto* registry = get_view_registry_00610890();
    auto left = static_cast<volatile std::int32_t&>(registry->rectangle[0]);
    auto right = static_cast<volatile std::int32_t&>(registry->rectangle[2]);
    auto top = static_cast<volatile std::int32_t&>(registry->rectangle[1]);
    auto bottom = static_cast<volatile std::int32_t&>(registry->rectangle[3]);
    struct Dimensions { std::int32_t width, height; };
    volatile Dimensions dimensions;
    // The fill callback receives the first word of this native five-word record.
    struct Packet { std::uint32_t color; float scale_y, scale_x, y, x; };
    volatile Packet packet;
    dimensions.width = static_cast<std::uint32_t>(right) - static_cast<std::uint32_t>(left) + 1;
    dimensions.height = static_cast<std::uint32_t>(bottom) - static_cast<std::uint32_t>(top) + 1;
    auto width = dimensions.width;
    auto height = dimensions.height;
    auto* overlay = *reinterpret_cast<void* volatile*>(registry_load_overlay_00f72880);
    auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(overlay);
    float scale_x, scale_y;
    auto* scale_x_factor = registry_load_scale_x_006ef60c;
    auto* scale_y_factor = registry_load_scale_y_006ef608;
    __asm {
        fild width
        mov eax, scale_x_factor
        fmul dword ptr [eax]
        fstp scale_x
        fild height
        mov eax, scale_y_factor
        fmul dword ptr [eax]
        fstp scale_y
    }
    packet.scale_x = scale_x;
    packet.scale_y = scale_y;
    using Extent = std::int32_t(__thiscall*)(void*, std::uint32_t);
    auto overlay_width = reinterpret_cast<Extent>(table[3])(overlay, 0);
    auto half_width = dimensions.width >> 1;
    overlay = *reinterpret_cast<void* volatile*>(registry_load_overlay_00f72880);
    table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(overlay);
    auto half_height = dimensions.height >> 1;
    float x, y_center;
    scale_x = packet.scale_x;
    auto* half = &nr::physics::track_half_006ea44c;
    __asm {
        fild half_width
        fild overlay_width
        fmul scale_x
        mov eax, half
        fmul dword ptr [eax]
        fsubp st(1), st(0)
        fstp x
        fild half_height
        fstp y_center
    }
    packet.x = x;
    auto overlay_height = reinterpret_cast<Extent>(table[4])(overlay, 0);
    scale_y = packet.scale_y;
    float y;
    __asm {
        fild overlay_height
        fmul scale_y
        mov eax, half
        fmul dword ptr [eax]
        fsubr y_center
        fstp y
    }
    packet.color = 0x50000000;
    packet.y = y;
    fill_registry_renderer_005d4180(0, 0, dimensions.width, dimensions.height,
        const_cast<const std::uint32_t*>(&packet.color));
    struct DrawPacket { std::uint32_t color; float scale_x, scale_y; std::uint32_t zero[5]; };
    volatile DrawPacket draw;
    draw.scale_y = packet.scale_y;
    draw.scale_x = packet.scale_x;
    overlay = *reinterpret_cast<void* volatile*>(registry_load_overlay_00f72880);
    table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(overlay);
    for (int i = 4; i >= 0; --i) draw.zero[i] = 0;
    nr2003::graphics::construct_startup_color_00465b80(
        reinterpret_cast<std::uint8_t*>(const_cast<DrawPacket*>(&draw)), nullptr, 255, 255, 255, 255);
    using Draw = void(__thiscall*)(void*, std::uint32_t, float, float, std::uint32_t,
        float, float, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    reinterpret_cast<Draw>(table[2])(overlay, 0, packet.x, packet.y, draw.color,
        draw.scale_x, draw.scale_y, draw.zero[0], draw.zero[1], draw.zero[2], draw.zero[3], draw.zero[4]);
}

}
