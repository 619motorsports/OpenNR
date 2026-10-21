#include "layout_bitmap_observer.h"
#include "view_object_initialize.h"
#include "../core/car_resources.h"
#include "../core/profile_series.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
using pump_detail::field;

// Main 0061ACA0..0061AEC6. File open and allocation share the actual public cursor word.
__declspec(noinline) void* __fastcall initialize_layout_control_0061aca0(void* control, void*, LayoutCursor*) {
    struct Capture { void* control; LayoutCursor* cursor; void* record; void* sprite; void* bitmap; std::uint32_t scale, loaded, kind; volatile std::uint32_t* home; }; volatile Capture saved;
    saved.control = control;
    __asm {
        mov eax, [ebp+8]
        mov saved.cursor, eax
        lea eax, [ebp+8]
        mov saved.home, eax
    }
    initialize_layout_base_00609880(saved.control, nullptr, saved.cursor);
    saved.record = field<void*>(saved.cursor, 4);
    field<void* const*>(saved.control, 0) = layout_bitmap_observer_table_006fa978;
    field<std::uint32_t>(saved.control, 0x1C2) = 0;
    saved.kind = field<std::uint32_t>(saved.record, 0x439) ? 4u : 3u;
    saved.scale = field<std::uint32_t>(saved.record, 0x435);
    field<std::uint32_t>(saved.control, 0x1BA) = 0;
    field<std::uint32_t>(saved.control, 0x1BE) = 0;
    field<std::uint32_t>(saved.control, 0x1AD) = 0;
    field<std::uint32_t>(saved.control, 0x1B5) = 0;
    field<std::uint32_t>(saved.control, 0x1C6) = saved.scale;
    if (static_cast<std::int32_t>(saved.scale) <= 0) field<std::uint32_t>(saved.control, 0x1C6) = 1;
    auto* name = static_cast<const char*>(saved.record) + 0x32F;
    if (*reinterpret_cast<const volatile char*>(name)) {
        if (!core::file_change_directory_005cfd14(core::file_home_directory_005cfd1a())) return saved.control;
        if (!core::file_change_directory_005cfd14(bitmap_observer_directory_0075667c)) return saved.control;
        if (!core::file_open_read_005cfd0e(reinterpret_cast<core::PapyFile**>(const_cast<std::uint32_t*>(saved.home)), name)) return saved.control;
        auto* output = reinterpret_cast<void**>(static_cast<char*>(saved.control) + 0x1B1);
        saved.loaded = load_bitmap_observer_surface_0061aa60(output, reinterpret_cast<void*>(saved.home[0]));
        if (saved.loaded) {
            if (field<std::uint32_t>(saved.record, 0x10C)) bitmap_width_0061a8c0(field<void*>(output, 0));
            if (field<std::uint32_t>(saved.record, 0x110)) bitmap_height_0061a8d0(field<void*>(output, 0));
        }
        field<std::uint8_t>(saved.control, 0x1B9) = 1;
        core::file_close_005cfd08(reinterpret_cast<core::PapyFile*>(saved.home[0]));
    } else {
        field<std::uint8_t>(saved.control, 0x1B9) = 0;
        saved.loaded = allocate_tiled_surface_0061a9f0(reinterpret_cast<void**>(static_cast<char*>(saved.control) + 0x1B1),
            saved.kind, field<std::uint32_t>(saved.record, 0x10C), field<std::uint32_t>(saved.record, 0x110), 0);
        if (!saved.loaded) return saved.control;
        clear_tiled_surface_0061a9d0(field<void*>(saved.control, 0x1B1), 0xFF000000u);
    }
    if (!saved.loaded) return saved.control;
    field<std::uint8_t>(saved.control, 0x1CA) = 0;
    saved.sprite = nullptr;
    if (mem_allocate_005cfce4(reinterpret_cast<void**>(const_cast<std::uint32_t*>(saved.home)), 0x57)) {
        saved.sprite = reinterpret_cast<void*>(saved.home[0]);
        if (saved.sprite) {
            saved.bitmap = field<void*>(saved.control, 0x1B1);
            saved.scale = field<std::uint32_t>(saved.control, 0x1C6);
            // Height and both zero words remain pending during the width callback.
            __asm {
                push 0
                push 0
                push saved.bitmap
                call bitmap_height_0061a8d0
                imul eax, saved.scale
                add esp, 4
                push eax
                push saved.bitmap
                call bitmap_width_0061a8c0
                imul eax, saved.scale
                add esp, 4
                mov edx, saved.record
                push eax
                push dword ptr [edx+108h]
                push dword ptr [edx+104h]
                mov ecx, saved.sprite
                call initialize_view_resource_base_00614fd0
            }
            field<void* const*>(saved.sprite, 0) = layout_bitmap_observer_sprite_table_006fa910;
            field<void*>(saved.sprite, 0x47) = saved.bitmap;
            field<std::uint32_t>(saved.sprite, 0x4B) = 0;
            field<std::uint32_t>(saved.sprite, 0x53) = saved.scale;
            field<void*>(saved.sprite, 0x4F) = saved.control;
        }
    }
    field<void*>(saved.control, 0x1C2) = saved.sprite;
    field<void*>(saved.control, 0x12) = nullptr;
    if (saved.sprite) {
        field<void*>(saved.control, 0x12) = saved.sprite;
        field<std::uint8_t>(saved.control, 0x8F) = 1;
    }
    return saved.control;
}

// Main 0061AA60..0061AA62 and 0061AC90..0061AC92 retain the native empty backend.
__declspec(naked) std::uint32_t __cdecl load_bitmap_observer_surface_0061aa60(void**, void*) {
    __asm { xor eax, eax }
    __asm { _emit 0xC3 }
}
__declspec(naked) void __fastcall draw_bitmap_observer_sprite_0061ac90(void*, void*, std::uint32_t, std::uint32_t) {
    __asm { ret 8 }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
