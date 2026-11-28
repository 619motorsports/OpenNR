#include "layout_controls.h"

namespace nr2003::menus {
using pump_detail::field;

const char layout_text_sprite_name_0075660c[] = "TextSprite";
const char layout_rectangle_sprite_name_00756620[] = "RectSprite";
const char layout_bitmap_sprite_name_0075662c[] = "BitmapSprite";
const char layout_scaled_bitmap_sprite_name_0075663c[] = "BitmapSprite";

// NR2003.exe 00613980..006139BB.
__declspec(noinline) void* __fastcall initialize_layout_empty_sprite_00613980(void* sprite, void*, std::uint32_t x, std::uint32_t y, std::uint32_t width, std::uint32_t height) {
    struct Capture { void* sprite; }; volatile Capture saved;
    saved.sprite = sprite;
    initialize_view_resource_base_00614fd0(saved.sprite, nullptr, x, y, width, height, 0, 0);
    field<std::uint32_t>(saved.sprite, 0x47) = 0;
    field<std::uint32_t>(saved.sprite, 0x4B) = 0;
    field<void* const*>(saved.sprite, 0) = layout_empty_sprite_table_006fa0c8;
    return saved.sprite;
}

// NR2003.exe 00615640..00615689.
__declspec(noinline) void* __fastcall initialize_layout_rectangle_sprite_00615640(void* sprite, void*, std::uint32_t x, std::uint32_t y, std::uint32_t width, std::uint32_t height, std::uint32_t) {
    struct Capture { void* sprite; std::uint32_t color; }; volatile Capture saved;
    saved.sprite = sprite;
    initialize_view_resource_base_00614fd0(saved.sprite, nullptr, x, y, width, height, 0, 0);
    __asm {
        mov eax, dword ptr [ebp+18h]
        mov saved.color, eax
    }
    field<std::uint8_t>(saved.sprite, 0x47) = static_cast<std::uint8_t>(saved.color);
    field<std::uint8_t>(saved.sprite, 0x48) = static_cast<std::uint8_t>(saved.color >> 8);
    __asm {
        movzx eax, word ptr [ebp+1Ah]
        mov saved.color, eax
    }
    field<std::uint8_t>(saved.sprite, 0x49) = static_cast<std::uint8_t>(saved.color);
    field<std::uint8_t>(saved.sprite, 0x4A) = static_cast<std::uint8_t>(saved.color >> 8);
    field<void* const*>(saved.sprite, 0) = layout_rectangle_sprite_table_006fa5c0;
    field<const char*>(saved.sprite, 4) = layout_rectangle_sprite_name_00756620;
    return saved.sprite;
}

// NR2003.exe 00615260..006152FF.
__declspec(noinline) void* __fastcall initialize_layout_text_sprite_00615260(void* sprite, void*, std::uint32_t x, std::uint32_t y, std::uint32_t width, std::uint32_t height, std::uint32_t, std::uint32_t, const char*) {
    struct Capture { void* sprite; std::uint32_t y, width, x, mode, text, height, text_result; const char* font; void* font_resource; }; volatile Capture saved;
    saved.y = y;
    saved.width = width;
    saved.sprite = sprite;
    initialize_view_resource_base_00614fd0(saved.sprite, nullptr, x, saved.y, saved.width, height, 0, 0);
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.x, eax
        mov eax, dword ptr [ebp+20h]
        mov saved.font, eax
        mov eax, dword ptr [ebp+18h]
        mov saved.mode, eax
    }
    field<std::uint32_t>(saved.sprite, 0x57) = saved.x;
    field<std::uint32_t>(saved.sprite, 0x5B) = saved.y;
    field<std::uint32_t>(saved.sprite, 0x5F) = saved.mode;
    field<std::uint32_t>(saved.sprite, 0x67) = 0;
    field<void* const*>(saved.sprite, 0) = layout_text_sprite_table_006fa528;
    field<void*>(saved.sprite, 0x47) = nullptr;
    field<std::uint32_t>(saved.sprite, 0x4B) = 0;
    __asm {
        mov eax, saved.font
        push eax
        call resource_manager_00611db0
        mov ecx, eax
        call load_layout_font_00612040
        mov saved.font_resource, eax
    }
    field<void*>(saved.sprite, 0x4F) = saved.font_resource;
    __asm {
        mov eax, dword ptr [ebp+1Ch]
        mov saved.text, eax
        mov byte ptr [ebp+8], 0
        mov byte ptr [ebp+9], 0
        mov byte ptr [ebp+0Ah], 0
        mov byte ptr [ebp+0Bh], 0
        mov eax, dword ptr [ebp+8]
        mov saved.x, eax
    }
    field<std::uint32_t>(saved.sprite, 0x63) = 0;
    field<std::uint32_t>(saved.sprite, 0x53) = saved.x;
    saved.text_result = set_layout_text_id_006153b0(saved.sprite, nullptr, saved.text);
    bool resize = !saved.width;
    if (!resize) {
        __asm {
            mov eax, dword ptr [ebp+14h]
            mov saved.height, eax
        }
        resize = !saved.height;
    }
    if (resize) {
        __asm {
            mov ecx, saved.sprite
            mov eax, saved.text_result
            call auto_size_layout_text_00615520
        }
    }
    field<const char*>(saved.sprite, 4) = layout_text_sprite_name_0075660c;
    return saved.sprite;
}

// NR2003.exe 00615880..00615939.
__declspec(noinline) void* __fastcall initialize_layout_bitmap_sprite_00615880(void* sprite, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*) {
    struct Capture { void* sprite; void* bitmap; }; volatile Capture saved;
    saved.sprite = sprite;
    // The two origin words and height stay pending across both bitmap callbacks.
    __asm {
        mov eax, dword ptr [ebp+14h]
        mov ecx, dword ptr [ebp+10h]
        mov edi, dword ptr [ebp+18h]
        mov saved.bitmap, edi
        push eax
        push ecx
        push edi
        call bitmap_height_0061a8d0
        add esp, 4
        push eax
        push edi
        call bitmap_width_0061a8c0
        mov edx, dword ptr [ebp+0Ch]
        add esp, 4
        mov ecx, saved.sprite
        push eax
        mov eax, dword ptr [ebp+8]
        push edx
        push eax
        call initialize_view_resource_base_00614fd0
    }
    field<std::uint32_t>(saved.sprite, 0x7A) = 0;
    field<std::uint32_t>(saved.sprite, 0x7E) = 0;
    field<std::uint32_t>(saved.sprite, 0x82) = 0;
    field<std::uint32_t>(saved.sprite, 0x86) = 0;
    field<std::uint32_t>(saved.sprite, 0xB3) = 0;
    field<std::uint32_t>(saved.sprite, 0xB7) = 0;
    field<std::uint32_t>(saved.sprite, 0xBB) = 0xBF800000;
    field<std::uint32_t>(saved.sprite, 0xBF) = 0xBF800000;
    field<std::uint32_t>(saved.sprite, 0xC3) = 0xBF800000;
    field<std::uint32_t>(saved.sprite, 0xC7) = 0xBF800000;
    field<std::uint32_t>(saved.sprite, 0xCB) = 0;
    field<std::uint32_t>(saved.sprite, 0xCF) = 0;
    field<std::uint32_t>(saved.sprite, 0xD3) = 0;
    field<std::uint32_t>(saved.sprite, 0xD7) = 0;
    field<std::uint32_t>(saved.sprite, 0xDB) = 0;
    field<std::uint32_t>(saved.sprite, 0xDF) = 0;
    field<std::uint32_t>(saved.sprite, 0xE3) = 0;
    field<std::uint32_t>(saved.sprite, 0xE7) = 0;
    field<void*>(saved.sprite, 0x47) = saved.bitmap;
    field<void* const*>(saved.sprite, 0) = layout_bitmap_sprite_table_006fa698;
    field<const char*>(saved.sprite, 4) = layout_bitmap_sprite_name_0075662c;
    for (std::uint32_t i = 0; i < 14; ++i) field<std::uint32_t>(saved.sprite, 0x50 + i * 4u) = 0;
    field<std::uint16_t>(saved.sprite, 0x88) = 0;
    for (std::uint32_t i = 0; i < 25; ++i) field<std::uint32_t>(saved.sprite, 0x8A + i * 4u) = 0;
    field<std::uint16_t>(saved.sprite, 0xEE) = 0;
    field<std::uint32_t>(saved.sprite, 0x4B) = 0;
    field<std::uint8_t>(saved.sprite, 0x4F) = 0;
    return saved.sprite;
}

// NR2003.exe 00615940..006159F3.
__declspec(noinline) void* __fastcall initialize_layout_scaled_bitmap_sprite_00615940(void* sprite, void*, std::uint32_t x, std::uint32_t y, std::uint32_t origin_x, std::uint32_t origin_y, void*, std::uint32_t width, std::uint32_t height) {
    struct Capture { void* sprite; void* bitmap; }; volatile Capture saved;
    saved.sprite = sprite;
    initialize_view_resource_base_00614fd0(saved.sprite, nullptr, x, y, width, height, origin_x, origin_y);
    field<std::uint32_t>(saved.sprite, 0x7A) = 0;
    field<std::uint32_t>(saved.sprite, 0x7E) = 0;
    field<std::uint32_t>(saved.sprite, 0x82) = 0;
    field<std::uint32_t>(saved.sprite, 0x86) = 0;
    field<std::uint32_t>(saved.sprite, 0xB3) = 0;
    field<std::uint32_t>(saved.sprite, 0xB7) = 0;
    field<std::uint32_t>(saved.sprite, 0xBB) = 0xBF800000;
    field<std::uint32_t>(saved.sprite, 0xBF) = 0xBF800000;
    field<std::uint32_t>(saved.sprite, 0xC3) = 0xBF800000;
    field<std::uint32_t>(saved.sprite, 0xC7) = 0xBF800000;
    __asm {
        mov eax, dword ptr [ebp+18h]
        mov saved.bitmap, eax
    }
    field<std::uint32_t>(saved.sprite, 0xCB) = 0;
    field<std::uint32_t>(saved.sprite, 0xCF) = 0;
    field<std::uint32_t>(saved.sprite, 0xD3) = 0;
    field<std::uint32_t>(saved.sprite, 0xD7) = 0;
    field<std::uint32_t>(saved.sprite, 0xDB) = 0;
    field<std::uint32_t>(saved.sprite, 0xDF) = 0;
    field<std::uint32_t>(saved.sprite, 0xE3) = 0;
    field<std::uint32_t>(saved.sprite, 0xE7) = 0;
    field<void*>(saved.sprite, 0x47) = saved.bitmap;
    field<void* const*>(saved.sprite, 0) = layout_bitmap_sprite_table_006fa698;
    field<const char*>(saved.sprite, 4) = layout_scaled_bitmap_sprite_name_0075663c;
    for (std::uint32_t i = 0; i < 14; ++i) field<std::uint32_t>(saved.sprite, 0x50 + i * 4u) = 0;
    field<std::uint16_t>(saved.sprite, 0x88) = 0;
    for (std::uint32_t i = 0; i < 25; ++i) field<std::uint32_t>(saved.sprite, 0x8A + i * 4u) = 0;
    field<std::uint16_t>(saved.sprite, 0xEE) = 0;
    field<std::uint32_t>(saved.sprite, 0x4B) = 3;
    field<std::uint8_t>(saved.sprite, 0x4F) = 0;
    return saved.sprite;
}
}
