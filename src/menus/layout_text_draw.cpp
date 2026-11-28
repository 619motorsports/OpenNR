#include "layout_text_methods.h"
#include "bff_draw.h"
#include "../graphics/main_bitmap.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FDB50..005FDB53.
__declspec(noinline) void* __fastcall layout_draw_origin_005fdb50(void* sprite, void*) {
    return static_cast<std::uint8_t*>(sprite) + 8;
}

// NR2003.exe 006029C0..006029C3.
__declspec(noinline) std::uint32_t __fastcall layout_font_top_006029c0(void* font, void*) {
    return field<std::uint32_t>(font, 0xC);
}

// NR2003.exe 006029F0..00602A04.
__declspec(noinline) std::uint32_t __fastcall get_layout_text_origin_006029f0(void* sprite, void*, std::uint32_t* x, std::uint32_t*) {
    struct Capture { std::uint32_t value; std::uint32_t* output; }; volatile Capture saved;
    *x = field<std::uint32_t>(sprite, 0x57);
    saved.value = field<std::uint32_t>(sprite, 0x5B);
    __asm {
        mov ecx, dword ptr [ebp+0Ch]
        mov saved.output, ecx
    }
    *saved.output = saved.value;
    return saved.value;
}

// NR2003.exe 00602A10..00602A20.
__declspec(noinline) std::uint32_t __fastcall set_layout_text_origin_00602a10(void* sprite, void*, std::uint32_t x, std::uint32_t y) {
    struct Capture { std::uint32_t x, y; }; volatile Capture saved;
    saved.x = x; saved.y = y;
    field<std::uint32_t>(sprite, 0x57) = saved.x;
    field<std::uint32_t>(sprite, 0x5B) = saved.y;
    return saved.x;
}

// NR2003.exe 00602A30..00602A59.
__declspec(noinline) std::uint32_t __fastcall move_layout_text_origin_00602a30(void* sprite, void*, std::uint32_t x, std::uint32_t y) {
    struct Capture { void* sprite; std::uint32_t x, y, result; const volatile std::uintptr_t* table; }; volatile Capture saved;
    saved.sprite = sprite; saved.x = x; saved.y = y;
    __asm {
        mov ecx, saved.sprite
        push saved.y
        push saved.x
        mov eax, dword ptr [ecx]
        call dword ptr [eax+1Ch]
        mov saved.result, eax
    }
    saved.table = field<const volatile std::uintptr_t*>(saved.sprite, 0);
    field<std::uint32_t>(saved.sprite, 0x57) = saved.x;
    field<std::uint32_t>(saved.sprite, 0x5B) = saved.y;
    __asm {
        mov edx, saved.table
        mov ecx, saved.sprite
        mov eax, saved.result
        call dword ptr [edx+90h]
        mov saved.result, eax
    }
    return saved.result;
}

// NR2003.exe 00602A60..00602A69.
__declspec(noinline) std::uint32_t __fastcall set_layout_text_width_00602a60(void* sprite, void*, std::uint32_t width) {
    field<std::uint32_t>(sprite, 0x67) = width;
    return width;
}

// NR2003.exe 00602A70..00602A7A.
__declspec(noinline) std::uint32_t __fastcall layout_text_ready_00602a70(void* sprite, void*) {
    return field<void*>(sprite, 0x4F) != nullptr;
}

// NR2003.exe 00615340..006153AA.
__declspec(noinline) void __fastcall draw_layout_text_00615340(void* sprite, void*, std::uint32_t, std::uint32_t) {
    struct Capture { void* sprite; const std::uint16_t* text; void* first; void* second; std::uint32_t top, x, y; }; volatile Capture saved;
    saved.sprite = sprite;
    saved.text = field<const std::uint16_t*>(saved.sprite, 0x47);
    if (!saved.text || !*reinterpret_cast<const volatile std::uint16_t*>(saved.text) || !field<void*>(saved.sprite, 0x4F)) return;
    // The text and color words stay pending across both origin and font calls.
    __asm {
        mov ecx, saved.sprite
        call layout_draw_origin_005fdb50
        mov saved.first, eax
        push saved.text
        mov ecx, saved.sprite
        push ecx
        mov eax, saved.sprite
        add eax, 53h
        mov ecx, esp
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx, saved.sprite
        call layout_draw_origin_005fdb50
        mov saved.second, eax
        mov ecx, saved.sprite
        mov ecx, dword ptr [ecx+4Fh]
        call layout_font_top_006029c0
        mov saved.top, eax
    }
    auto origin_y = field<std::uint32_t>(saved.second, 4);
    auto local_y = field<std::uint32_t>(saved.sprite, 0x3A);
    __asm {
        mov edx, dword ptr [ebp+0Ch]
        mov saved.y, edx
    }
    saved.y = origin_y + saved.top + local_y + saved.y;
    auto origin_x = field<std::uint32_t>(saved.first, 0);
    auto local_x = field<std::uint32_t>(saved.sprite, 0x36);
    __asm {
        push saved.y
        mov ecx, dword ptr [ebp+8]
        mov saved.x, ecx
    }
    saved.x = local_x + origin_x + saved.x;
    __asm {
        mov ecx, saved.sprite
        mov ecx, dword ptr [ecx+4Fh]
        push saved.x
        call draw_bff_text_005fa340
    }
}
}
