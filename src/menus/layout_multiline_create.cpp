#include "layout_multiline.h"
#include "../graphics/main_bitmap.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FC9B0..005FCA64.
__declspec(noinline) void* __fastcall initialize_multiline_sprite_005fc9b0(void* sprite, void*, const std::uint32_t* rectangle, const char*, std::uint32_t, std::uint32_t, std::uint32_t) {
    struct Capture { void* sprite; std::uint32_t top, height, left, width, color, mode, spacing, divisor, visible; const char* font; void* resource; void** output; }; volatile Capture saved;
    saved.sprite = sprite;
    saved.top = field<std::uint32_t>(const_cast<std::uint32_t*>(rectangle), 4);
    saved.height = field<std::uint32_t>(const_cast<std::uint32_t*>(rectangle), 0xC) - saved.top + 1u;
    saved.left = field<std::uint32_t>(const_cast<std::uint32_t*>(rectangle), 0);
    saved.width = field<std::uint32_t>(const_cast<std::uint32_t*>(rectangle), 8) - saved.left + 1u;
    initialize_view_resource_base_00614fd0(saved.sprite, nullptr, saved.left, saved.top, saved.width, saved.height, 0, 0);
    saved.output = const_cast<void**>(&field<void*>(saved.sprite, 0x53));
    field<std::uint32_t>(saved.sprite, 0x47) = 0;
    field<std::uint32_t>(saved.sprite, 0x4B) = 4;
    field<std::uint32_t>(saved.sprite, 0x4F) = 4;
    if (!mem_allocate_005cfce4(saved.output, 16)) *saved.output = nullptr;
    __asm {
        mov eax, dword ptr [ebp+10h]
        mov saved.color, eax
        mov edx, dword ptr [ebp+0Ch]
        mov saved.font, edx
        mov ecx, dword ptr [ebp+14h]
        mov saved.mode, ecx
        mov edi, dword ptr [ebp+18h]
        mov saved.spacing, edi
    }
    field<std::uint8_t>(saved.sprite, 0x73) = static_cast<std::uint8_t>(saved.color);
    field<std::uint8_t>(saved.sprite, 0x74) = static_cast<std::uint8_t>(saved.color >> 8);
    __asm {
        movzx eax, word ptr [ebp+12h]
        mov saved.color, eax
        push saved.font
    }
    field<std::uint8_t>(saved.sprite, 0x75) = static_cast<std::uint8_t>(saved.color);
    field<std::uint8_t>(saved.sprite, 0x76) = static_cast<std::uint8_t>(saved.color >> 8);
    field<std::uint32_t>(saved.sprite, 0x77) = saved.mode;
    field<std::uint32_t>(saved.sprite, 0x7B) = saved.spacing;
    field<void* const*>(saved.sprite, 0) = layout_multiline_sprite_table_006f8f10;
    __asm {
        call resource_manager_00611db0
        mov ecx, eax
        call load_layout_font_00612040
        mov saved.resource, eax
    }
    field<void*>(saved.sprite, 0x6F) = saved.resource;
    if (saved.resource) {
        saved.divisor = field<std::uint32_t>(saved.resource, 0x10);
        saved.divisor += field<std::uint32_t>(saved.resource, 0xC);
        saved.divisor += saved.spacing + 1u;
        __asm {
            mov eax, saved.height
            cdq
            mov ecx, saved.divisor
            idiv ecx
            mov saved.visible, eax
        }
        field<std::uint32_t>(saved.sprite, 0x6B) = saved.visible;
    }
    clear_multiline_rows_005fcee0(saved.sprite, nullptr);
    return saved.sprite;
}

// NR2003.exe 005FCAC0..005FCB4F.
__declspec(noinline) void* __fastcall initialize_layout_control_005fcac0(void* control, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    struct Capture { void* control; volatile std::uint32_t* incoming; const char* name; std::uint32_t top, left, flags, result; void** child; void** output; }; volatile Capture saved;
    saved.control = control;
    __asm {
        lea eax, [ebp+8]
        mov saved.incoming, eax
        mov eax, dword ptr [ebp+10h]
        mov saved.top, eax
        mov edx, dword ptr [ebp+2Ch]
        mov saved.flags, edx
        mov ecx, dword ptr [ebp+0Ch]
        mov saved.left, ecx
        mov eax, dword ptr [ebp+8]
        mov saved.name, eax
    }
    initialize_multiline_base_005fdb60(saved.control, nullptr, saved.name, 8, saved.flags, saved.left, saved.top, 0);
    saved.child = const_cast<void**>(&field<void*>(saved.control, 0x12));
    field<void**>(saved.control, 0x1B2) = saved.child;
    field<void* const*>(saved.control, 0) = layout_multiline_control_table_006f8f78;
    field<std::uint8_t>(saved.control, 0x16) = 0;
    saved.output = reinterpret_cast<void**>(const_cast<std::uint32_t*>(saved.incoming + 9));
    saved.result = 0;
    if (mem_allocate_005cfce4(saved.output, 0x7F) && *saved.output) {
        // The child receives the original by-value rectangle and late caller words.
        __asm {
            mov esi, saved.incoming
            mov ebx, dword ptr [esi+24h]
            push dword ptr [esi+20h]
            push dword ptr [esi+1Ch]
            push ecx
            lea edx, [esi+18h]
            mov ecx, esp
            push edx
            call BitmapColorView::copy_bitmap_color_00446e70
            push dword ptr [esi+14h]
            lea ecx, [esi+4]
            push ecx
            mov ecx, ebx
            call initialize_multiline_sprite_005fc9b0
            mov saved.result, eax
        }
    }
    *saved.child = reinterpret_cast<void*>(saved.result);
    if (saved.result) field<std::uint8_t>(saved.control, 0x16) = 1;
    return saved.control;
}
}
