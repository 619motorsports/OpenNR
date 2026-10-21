#include "layout_composite_button.h"
#include "view_object_initialize.h"
#include "application_profile.h"
#include <intrin.h>

namespace nr2003::menus {
using pump_detail::field;

__declspec(noinline) void* __fastcall initialize_bitmap_text_sprite_0060a760(void* sprite, void*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*) {
    auto* words = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* original = sprite;
    const auto x = words[0];
    const auto y = words[1];
    initialize_view_resource_base_00614fd0(original, nullptr, x, y, 0, 0, 0, 0);
    initialize_layout_bitmap_sprite_00615880(static_cast<char*>(original) + 0x47, nullptr,
        x, y, 0, 0, reinterpret_cast<void*>(words[6]));
    const auto identifier = words[5];
    const auto mode = words[4];
    const auto offset_y = words[3];
    const auto offset_x = words[2];
    initialize_layered_text_00616830(static_cast<char*>(original) + 0x137, nullptr,
        static_cast<std::int32_t>(x + offset_x), static_cast<std::int32_t>(y + offset_y), 6, mode, identifier);
    field<std::uint32_t>(original, 0x1ba) = offset_x;
    field<std::uint32_t>(original, 0x1be) = offset_y;
    field<void* const*>(original, 0) = layout_bitmap_text_sprite_table_006f9c28;
    merge_composite_bounds_0060a920(original, nullptr);
    return original;
}

std::uint32_t __fastcall merge_composite_bounds_0060a920(void* sprite, void*) {
    const auto left = field<std::uint32_t>(sprite, 0x4f);
    const auto top = field<std::uint32_t>(sprite, 0x53);
    const auto right = field<std::uint32_t>(sprite, 0x57);
    const auto bottom = field<std::uint32_t>(sprite, 0x5b);
    auto* text = static_cast<char*>(sprite) + 0x137;
    auto* table = field<const volatile std::uintptr_t*>(text, 0);
    reinterpret_cast<void(__thiscall*)(void*)>(table[0x68 / 4])(text);
    const auto text_left = field<std::uint32_t>(sprite, 0x13f);
    const auto text_top = field<std::uint32_t>(sprite, 0x143);
    const auto text_right = field<std::uint32_t>(sprite, 0x147);
    const auto text_bottom = field<std::uint32_t>(sprite, 0x14b);
    field<std::uint32_t>(sprite, 8) = left;
    field<std::uint32_t>(sprite, 12) = top;
    field<std::uint32_t>(sprite, 16) = right;
    field<std::uint32_t>(sprite, 20) = bottom;
    if (static_cast<std::int32_t>(text_left) < static_cast<std::int32_t>(left)) field<std::uint32_t>(sprite, 8) = text_left;
    if (static_cast<std::int32_t>(text_top) < static_cast<std::int32_t>(top)) field<std::uint32_t>(sprite, 12) = text_top;
    if (static_cast<std::int32_t>(text_right) > static_cast<std::int32_t>(right)) field<std::uint32_t>(sprite, 16) = text_right;
    if (static_cast<std::int32_t>(text_bottom) > static_cast<std::int32_t>(bottom)) field<std::uint32_t>(sprite, 20) = text_bottom;
    return text_bottom;
}

std::uint32_t __fastcall replace_composite_bitmap_0060a840(void* sprite, void*, void* bitmap) {
    auto* original = sprite;
    auto* replacement = bitmap;
    auto* image = static_cast<char*>(original) + 0x47;
    if (field<void*>(original, 0x8e) != replacement) {
        // The height remains pending while width runs; the resize table predates both calls.
        __asm {
            mov esi, image
            mov ecx, esi
            mov eax, [esi]
            call dword ptr [eax+8]
            mov ebx, [esi]
            mov edi, replacement
            push edi
            mov [esi+47h], edi
            call bitmap_height_0061a8d0
            add esp, 4
            push eax
            push edi
            call bitmap_width_0061a8c0
            add esp, 4
            push eax
            mov ecx, esi
            call dword ptr [ebx+24h]
            mov edx, [esi]
            mov ecx, esi
            call dword ptr [edx+8]
        }
    }
    return merge_composite_bounds_0060a920(original, nullptr);
}

// Native pending color packets retain their separate low/high word loads.
__declspec(naked) std::uint32_t __fastcall set_composite_text_layer_0060a8a0(void*, void*,
    std::uint32_t, std::uint32_t, std::uint32_t, const char*, std::uint32_t) {
    __asm {
        push esi
        push ecx
        mov esi, ecx
        mov ecx, [esp+1ch]
        mov eax, esp
        mov edx, [esp+10h]
        mov [eax], cl
        mov [eax+1], ch
        mov cx, [esp+1eh]
        mov [eax+2], cl
        mov [eax+3], ch
        mov eax, [esp+18h]
        mov ecx, [esp+14h]
        push eax
        mov eax, [esp+10h]
        push ecx
        push edx
        push eax
        lea ecx, [esi+137h]
        call set_text_layer_00616b20
        mov ecx, esi
        call merge_composite_bounds_0060a920
        pop esi
        ret 14h
    }
}
__declspec(naked) std::uint32_t __fastcall set_composite_layer_color_0060a8f0(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        mov edx, [esp+8]
        push ecx
        mov eax, esp
        add ecx, 137h
        mov [eax], dl
        mov [eax+1], dh
        mov dx, [esp+0eh]
        mov [eax+2], dl
        mov [eax+3], dh
        mov eax, [esp+8]
        push eax
        call set_text_layer_color_00616bf0
        ret 8
    }
}
}
