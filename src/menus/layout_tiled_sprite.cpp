#include "layout_tiled_button.h"
#include "layout_text_methods.h"
#include "view_object_initialize.h"
#include "view_tables.h"
#include <intrin.h>

namespace nr2003::menus {
using pump_detail::field;
namespace {
std::uint32_t invalidate(void* object) {
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(field<void**>(object, 0)[2])(object);
}
__declspec(naked) void* __cdecl load_font(const char*) {
    __asm {
       push dword ptr [esp+4]
        call resource_manager_00611db0
        mov ecx, eax
        call load_layout_font_00612040
        ret
    }
}
__declspec(naked) void __cdecl release_font(void*) {
    __asm {
       push dword ptr [esp+4]
        call resource_manager_00611db0
        mov ecx, eax
        call ResourceManager::release_00612950
        ret
    }
}
}
__declspec(noinline) std::uint32_t __fastcall set_tiled_sprite_text_0060a9b0(void* sprite, void*, std::uint32_t identifier) {
    auto* original = sprite;
    struct Scratch { void* output; std::uint16_t text[4096]; } scratch;
    auto raw = translate_layout_text_005f9730(layout_text_catalog_00f72794, nullptr, identifier, scratch.text, 0xfff);
    if (raw == 1) {
        auto* old = field<void*>(original, 0x4f);
        auto* text = scratch.text;
        __asm {
            push old
            push text
            mov eax, raw
            call equal_layout_text_005faa90
            add esp, 8
            mov raw, eax
        }
        if (!static_cast<std::uint8_t>(raw)) {
            if (old) mem_free_005cfccc(old);
            const auto bytes = layout_text_length_005fa9d0(scratch.text) * 2u + 2u;
            auto* output = mem_allocate_005cfce4(&scratch.output, bytes) ? scratch.output : nullptr;
            field<void*>(original, 0x4f) = output;
            raw = reinterpret_cast<std::uint32_t>(output);
            if (output) {
                invalidate(original);
                copy_layout_text_005fa9f0(field<std::uint16_t*>(original, 0x4f), scratch.text);
                raw = invalidate(original);
            }
        }
    }
    return raw;
}
__declspec(noinline) void* __fastcall initialize_tiled_sprite_0060aa60(void* sprite, void*, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, const char*, void*) {
    auto* original = sprite;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* bitmap = reinterpret_cast<void*>(incoming[6]);
    // The base arguments remain pending across the two dimension callbacks.
    __asm {
        push 0
        push 0
        push bitmap
        call bitmap_height_0061a8d0
        add esp, 4
        push eax
        push bitmap
        call bitmap_width_0061a8c0
        add esp, 4
        push eax
        mov edx, incoming
        push dword ptr [edx+4]
        push dword ptr [edx]
        mov ecx, original
        call initialize_view_resource_base_00614fd0
    }
    field<void* const*>(original, 0) = layout_tiled_sprite_table_006f9c90;
    auto* font_name = reinterpret_cast<const char*>(incoming[5]);
    field<void*>(original, 0x57) = font_name ? load_font(font_name) : nullptr;
    const auto identifier = incoming[4];
    for (unsigned i = 0; i != 4; ++i) reinterpret_cast<volatile std::uint8_t*>(incoming + 6)[i] = 0;
    field<std::uint32_t>(original, 0x5b) = incoming[6];
    field<void*>(original, 0x4f) = nullptr;
    field<std::uint32_t>(original, 0x53) = 0;
    field<void*>(original, 0x5f) = bitmap;
    set_tiled_sprite_text_0060a9b0(original, nullptr, identifier);
    const auto x = incoming[2];
    const auto y = incoming[3];
    field<std::uint32_t>(original, 0x47) = x;
    field<std::uint32_t>(original, 0x4b) = y;
    return original;
}
void __fastcall dispose_tiled_sprite_0060ab00(void* sprite, void*) {
    auto* original = sprite;
    auto* font = field<void*>(original, 0x57);
    field<void* const*>(original, 0) = layout_tiled_sprite_table_006f9c90;
    if (font) release_font(font);
    dispose_view_resource_base_00615080(original, nullptr);
}
__declspec(noinline) void* __fastcall destroy_tiled_sprite_0060d130(void* sprite, void*, std::uint32_t) {
    auto* original = sprite;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    dispose_tiled_sprite_0060ab00(original, nullptr);
    if ((*reinterpret_cast<volatile std::uint8_t*>(incoming) & 1) && original) mem_free_005cfccc(original);
    return original;
}
static __declspec(noinline) std::uint32_t __fastcall replace_bitmap(void* sprite, void* bitmap, std::uint32_t raw) {
    auto* original = sprite;
    auto* replacement = bitmap;
    if (field<void*>(original, 0x5f) != replacement) {
        invalidate(original);
        auto* table = field<void**>(original, 0);
        field<void*>(original, 0x5f) = replacement;
        __asm {
            push replacement
            call bitmap_height_0061a8d0
            add esp, 4
            push eax
            push replacement
            call bitmap_width_0061a8c0
            add esp, 4
            push eax
            mov ecx, original
            mov edx, table
            call dword ptr [edx+24h]
        }
        return invalidate(original);
    }
    return raw;
}
__declspec(naked) std::uint32_t __fastcall replace_tiled_sprite_bitmap_0060abd0(void*, void*, void*) {
    __asm {
       push eax
        mov edx, [esp+8]
        call replace_bitmap
        ret 4
    }
}
}
