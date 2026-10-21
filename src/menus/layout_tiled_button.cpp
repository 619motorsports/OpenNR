#include "layout_tiled_button.h"
#include "layout_control_lifetime.h"
#include "layout_text_methods.h"
#include <intrin.h>
#include <cstddef>
#include <initializer_list>

namespace nr2003::menus {
using pump_detail::field;
namespace {
__declspec(naked) void* __cdecl load_font(const char*) {
    __asm {
       push dword ptr [esp+4]
        call resource_manager_00611db0
        mov ecx, eax
        call load_layout_font_00612040
        ret
    }
}
__declspec(naked) void* __cdecl load_bitmap(const char*) {
    __asm {
       push dword ptr [esp+4]
        call resource_manager_00611db0
        mov ecx, eax
        call load_bitmap_name_00611f50
        ret
    }
}
__declspec(naked) void __cdecl release_resource(void*) {
    __asm {
       push dword ptr [esp+4]
        call resource_manager_00611db0
        mov ecx, eax
        call ResourceManager::release_00612950
        ret
    }
}
void append_path(char* path, const char* name, unsigned state) {
    auto* output = reinterpret_cast<volatile char*>(path);
    for (;;) {
        const auto byte = *reinterpret_cast<const volatile char*>(name++);
        *output++ = byte;
        if (!byte) break;
    }
    std::uint8_t captured_tail = 0;
    std::uint16_t captured_high = 0;
    if (state == 1) captured_high = static_cast<const volatile std::uint16_t&>(tiled_pressed_suffix_007564b4);
    else if (state == 0) captured_tail = static_cast<const volatile std::uint8_t&>(tiled_first_suffix_007564ae);
    else if (state == 2) captured_tail = static_cast<const volatile std::uint8_t&>(tiled_hover_suffix_007564be);
    else captured_tail = static_cast<const volatile std::uint8_t&>(tiled_disabled_suffix_007564c6);
    auto* end = reinterpret_cast<volatile char*>(path);
    std::uint32_t remaining = UINT32_MAX;
    while (remaining) { --remaining; if (!*end++) break; }
    auto* suffix = const_cast<char*>(end - 1);
    if (state == 0) {
        const auto tail = captured_tail;
        const auto low = static_cast<const volatile std::uint32_t&>(tiled_first_suffix_007564a8);
        const auto high = static_cast<const volatile std::uint16_t&>(tiled_first_suffix_007564ac);
        field<std::uint32_t>(suffix, 0) = low; field<std::uint16_t>(suffix, 4) = high; suffix[6] = tail;
    } else if (state == 1) {
        const auto high = captured_high;
        const auto low = static_cast<const volatile std::uint32_t&>(tiled_pressed_suffix_007564b0);
        const auto tail = static_cast<const volatile std::uint8_t&>(tiled_pressed_suffix_007564b6);
        field<std::uint32_t>(suffix, 0) = low; field<std::uint16_t>(suffix, 4) = high; suffix[6] = tail;
    } else if (state == 2) {
        const auto tail = captured_tail;
        const auto low = static_cast<const volatile std::uint32_t&>(tiled_hover_suffix_007564b8);
        const auto high = static_cast<const volatile std::uint16_t&>(tiled_hover_suffix_007564bc);
        field<std::uint32_t>(suffix, 0) = low; field<std::uint16_t>(suffix, 4) = high; suffix[6] = tail;
    } else {
        const auto tail = captured_tail;
        const auto low = static_cast<const volatile std::uint32_t&>(tiled_disabled_suffix_007564c0);
        const auto high = static_cast<const volatile std::uint16_t&>(tiled_disabled_suffix_007564c4);
        field<std::uint32_t>(suffix, 0) = low; field<std::uint16_t>(suffix, 4) = high; suffix[6] = tail;
    }
}
}
__declspec(noinline) void* __fastcall initialize_layout_control_0060c6e0(void* button, void*, LayoutCursor*) {
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* original = button;
    auto* cursor = reinterpret_cast<LayoutCursor*>(incoming[0]);
    initialize_layout_button_list_0060ac10(original, nullptr, cursor);
    auto* record = field<char*>(cursor, 4);
    field<void* const*>(original, 0) = layout_tiled_button_table_006f9f20;
    field<std::uint8_t>(original, 0x16) = 0;
    auto* first_font_name = record + 0x305;
    for (unsigned i = 0; i != 4; ++i) {
        auto* font = load_font(i == 2 ? record + 0x316 : first_font_name);
        field<void*>(original, 0x1ee + i * 8) = font;
        auto* color = parse_layout_color_005fa970(const_cast<std::uint32_t*>(incoming), record + 0x1cc + i * 0x21);
        field<std::uint32_t>(original, 0x1f2 + i * 8) = field<std::uint32_t>(color, 0);
    }
    for (unsigned offset = 0x1da; offset != 0x1ea; offset += 4) field<void*>(original, offset) = nullptr;
    if (load_tiled_button_surfaces_0060c930(original, nullptr, record)) {
        void* child = nullptr;
        if (mem_allocate_005cfce4(reinterpret_cast<void**>(const_cast<std::uint32_t*>(incoming)), 0x63) && incoming[0]) {
            child = initialize_tiled_sprite_0060aa60(reinterpret_cast<void*>(incoming[0]), nullptr,
                field<std::uint32_t>(record, 0x104), field<std::uint32_t>(record, 0x108),
                field<std::uint32_t>(record, 0x435), field<std::uint32_t>(record, 0x439),
                field<std::uint32_t>(record, 0x327), first_font_name, field<void*>(original, 0x1da));
        }
        field<void*>(original, 0x12) = child;
        if (child) {
            field<void*>(original, 0x20e) = child;
            field<std::uint8_t>(original, 0x16) = 1;
            return original;
        }
        release_tiled_button_surfaces_0060cd00(original, nullptr);
    }
    return original;
}
__declspec(noinline) std::uint32_t __fastcall load_tiled_button_surfaces_0060c930(void* button, void*, void* input) {
    if (!field<void*>(button, 0x1ee)) return 0;
    auto* record = static_cast<char*>(input);
    // Native path bytes overlap the translated text after sixteen characters.
    struct Scratch { volatile std::uint32_t width; void* volatile button; char path[16]; std::uint16_t text[4096]; } scratch;
    static_assert(offsetof(Scratch, text) - offsetof(Scratch, path) == 16);
    scratch.button = button; scratch.width = 0;
    if (translate_layout_text_005f9730(layout_text_catalog_00f72794, nullptr,
            field<std::uint32_t>(record, 0x327), scratch.text, 0xfff))
        scratch.width = layout_text_length_005fa9d0(scratch.text);
    auto* first_output = &field<void*>(button, 0x1da);
    const auto first_byte = field<std::uint8_t>(record, 0x250);
    *first_output = nullptr;
    if (!first_byte) return 0;
    for (unsigned state = 0; state != 4; ++state) {
        const unsigned record_offsets[] = {0x250, 0x292, 0x271, 0x2b3};
        const unsigned field_offsets[] = {0x1da, 0x1e2, 0x1de, 0x1e6};
        auto* output = state ? &field<void*>(scratch.button, field_offsets[state]) : first_output;
        auto* name = record + record_offsets[state];
        const auto present = state ? field<std::uint8_t>(name, 0) : first_byte;
        if (state) *output = nullptr;
        if (!present) continue;
        append_path(scratch.path, name, state);
        auto* resource = load_bitmap(scratch.path);
        if (resource) {
            auto* bitmap = field<void*>(resource, 0xc);
            const auto height = bitmap_height_0061a8d0(bitmap);
            if (allocate_tiled_surface_0061a9f0(const_cast<void**>(output), 3, scratch.width, height, 0)) {
                tile_button_surface_0060cc60(*output, bitmap);
                if (!state) release_resource(resource);
            }
            if (state) release_resource(resource);
        }
    }
    return 1;
}
void __fastcall release_tiled_button_surfaces_0060cd00(void* button, void*) {
    for (unsigned offset : {0x1e2u, 0x1dau, 0x1deu, 0x1e6u}) {
        auto* surface = field<void*>(button, offset);
        if (surface) free_tiled_surface_0061a9e0(surface);
    }
}
void __fastcall dispose_tiled_button_0060c870(void* button, void*) {
    auto* original = button;
    auto* first = field<void*>(original, 0x1ee);
    field<void* const*>(original, 0) = layout_tiled_button_table_006f9f20;
    if (first) release_resource(first);
    for (unsigned offset : {0x1f6u, 0x1feu, 0x206u}) {
        auto* font = field<void*>(original, offset);
        if (font) release_resource(font);
    }
    if (field<std::uint8_t>(original, 0x16)) {
        auto* child = field<void*>(original, 0x12);
        if (child) reinterpret_cast<void*(__thiscall*)(void*, std::uint32_t)>(field<void**>(child, 0)[1])(child, 1);
        field<void*>(original, 0x12) = nullptr;
        field<void*>(original, 0x20e) = nullptr;
        release_tiled_button_surfaces_0060cd00(original, nullptr);
    }
    field<void* const*>(original, 0) = layout_button_list_table_006f9cf8;
    auto* array = field<void*>(original, 0x1d6);
    if (array) {
        mem_free_005cfccc(array);
        field<void*>(original, 0x1d6) = nullptr;
        field<std::uint32_t>(original, 0x1ca) = 0;
        field<std::uint32_t>(original, 0x1ce) = 0;
    }
    dispose_layout_button_base_0061ac20(original, nullptr);
}
__declspec(noinline) void* __fastcall destroy_tiled_button_0060d410(void* button, void*, std::uint32_t) {
    auto* original = button;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    dispose_tiled_button_0060c870(original, nullptr);
    if ((*reinterpret_cast<volatile std::uint8_t*>(incoming) & 1) && original) mem_free_005cfccc(original);
    return original;
}
}
