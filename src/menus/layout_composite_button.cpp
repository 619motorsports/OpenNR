#include "layout_composite_button.h"
#include "layout_control_lifetime.h"
#include <intrin.h>
#include <initializer_list>

namespace nr2003::menus {
using pump_detail::field;
namespace {
__declspec(naked) void* __cdecl load_bitmap(const char*) {
    __asm {
        push dword ptr [esp+4]
        call resource_manager_00611db0
        mov ecx, eax
        call load_bitmap_name_00611f50
        ret
    }
}
__declspec(naked) void __cdecl release_bitmap(void*) {
    __asm {
        push dword ptr [esp+4]
        call resource_manager_00611db0
        mov ecx, eax
        call ResourceManager::release_00612950
        ret
    }
}
}
__declspec(noinline) void* __fastcall initialize_layout_control_0060bfd0(void* button, void*, LayoutCursor*) {
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* original = button;
    auto* cursor = reinterpret_cast<LayoutCursor*>(incoming[0]);
    initialize_layout_button_list_0060ac10(original, nullptr, cursor);
    auto* record = field<char*>(cursor, 4);
    field<void*>(original, 0x20e) = nullptr;
    field<void* const*>(original, 0) = layout_composite_button_table_006f9e90;
    auto* first = load_bitmap(record + 0x250);
    field<void*>(original, 0x1da) = first;
    auto* second = load_bitmap(record + 0x271);
    field<void*>(original, 0x1de) = second;
    auto* third = load_bitmap(record + 0x292);
    incoming[0] = reinterpret_cast<std::uint32_t>(third);
    field<void*>(original, 0x1e2) = third;
    auto* fourth = load_bitmap(record + 0x2b3);
    field<void*>(original, 0x1e6) = fourth;
    auto* fifth = load_bitmap(record + 0x3b0);
    field<void*>(original, 0x1ea) = fifth;
    if (!first) {
        if (second) release_bitmap(second);
        auto* current_third = reinterpret_cast<void*>(incoming[0]);
        if (current_third) release_bitmap(current_third);
        if (fourth) release_bitmap(fourth);
        if (fifth) release_bitmap(fifth);
        return original;
    }
    build_composite_button_0060c190(original, nullptr, field<std::uint32_t>(record, 0x104),
        field<std::uint32_t>(record, 0x108), field<std::uint32_t>(record, 0x435),
        field<std::uint32_t>(record, 0x439), field<std::uint32_t>(record, 0x327),
        record + 0x305, record + 0x316, reinterpret_cast<std::int32_t*>(record + 0x449),
        reinterpret_cast<std::int32_t*>(record + 0x451), record + 0x1cc, record + 0x1ed,
        record + 0x20e, record + 0x22f, record + 0x2d4, field<std::uint32_t>(record, 0x431));
    if (field<void*>(original, 0x12)) {
        auto* sprite = field<void*>(original, 0x20e);
        field<std::uint8_t>(original, 0x16) = 1;
        merge_composite_bounds_0060a920(sprite, nullptr);
        apply_composite_button_state_0060c4e0(original, nullptr, 1);
        auto* current = field<void*>(original, 0x20e);
        auto* table = field<const volatile std::uintptr_t*>(current, 0);
        reinterpret_cast<void(__thiscall*)(void*)>(table[2])(current);
    }
    return original;
}

__declspec(noinline) void __fastcall build_composite_button_0060c190(void* button, void*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    const char*, const char*, std::int32_t*, std::int32_t*, const char*, const char*,
    const char*, const char*, const char*, std::uint32_t) {
    auto* words = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* original = button;
    void* allocation;
    void* sprite = nullptr;
    if (mem_allocate_005cfce4(&allocation, 0x1c2) && allocation) {
        auto* bitmap = field<void*>(field<void*>(original, 0x1da), 12);
        sprite = initialize_bitmap_text_sprite_0060a760(allocation, nullptr, words[0], words[1],
            words[2], words[3], words[14], words[4], bitmap);
    }
    field<void*>(original, 0x12) = sprite;
    if (!sprite) return;
    auto* xs = reinterpret_cast<volatile std::int32_t*>(words[7]);
    const auto last_x = xs[1];
    const auto initial_x = xs[0];
    words[14] = static_cast<std::uint32_t>(last_x);
    if (initial_x > last_x) xs[0] = last_x;
    auto* ys = reinterpret_cast<volatile std::int32_t*>(words[8]);
    const auto last_y = ys[1];
    const auto initial_y = ys[0];
    words[4] = static_cast<std::uint32_t>(last_y);
    if (initial_y > last_y) ys[0] = last_y;
    field<void*>(original, 0x20e) = sprite;
    const char* font2;
    __asm {
        push ecx
        mov eax, esp
        mov edx, words
        push dword ptr [edx+24h]
        push eax
        call parse_layout_color_005fa970
        mov edx, words
        mov edi, [edx+18h]
        mov font2, edi
        add esp, 8
        push edi
        push 0
        push 0
        push 5
        mov ecx, sprite
        call set_composite_text_layer_0060a8a0
    }
    set_composite_text_layer_0060a8a0(sprite, nullptr, 4, 0, 0, font2, 0);
    auto* optional = reinterpret_cast<const volatile char*>(words[13]);
    if (*optional) {
        __asm {
            push ecx
            mov eax, esp
            push optional
            push eax
            call parse_layout_color_005fa970
            mov edx, words
            mov ecx, [edx+10h]
            mov edx, [edx+38h]
            add esp, 8
            push font2
            push ecx
            push edx
            push 3
            mov ecx, sprite
            call set_composite_text_layer_0060a8a0
        }
    } else set_composite_text_layer_0060a8a0(sprite, nullptr, 3, 0, 0, nullptr, 0);
    auto* current_xs = reinterpret_cast<volatile std::int32_t*>(words[7]);
    const auto layer_y = static_cast<std::uint32_t>(ys[0]);
    const auto layer_x = static_cast<std::uint32_t>(current_xs[0]);
    __asm {
        push ecx
        mov eax, esp
        mov edx, words
        push dword ptr [edx+24h]
        push eax
        call parse_layout_color_005fa970
        mov edx, words
        mov eax, [edx+18h]
        add esp, 8
        push eax
        push layer_y
        push layer_x
        push 2
        mov ecx, sprite
        call set_composite_text_layer_0060a8a0
    }
    set_composite_text_layer_0060a8a0(sprite, nullptr, 1, layer_x, layer_y,
        reinterpret_cast<const char*>(words[5]), 0);
    if (*optional) {
        __asm {
            push ecx
            mov eax, esp
            push optional
            push eax
            call parse_layout_color_005fa970
            mov edx, words
            mov ecx, [edx+10h]
            mov eax, [edx+18h]
            mov edx, [edx+38h]
            add esp, 8
            add ecx, layer_y
            add edx, layer_x
            push eax
            push ecx
            push edx
            push 0
            mov ecx, sprite
            call set_composite_text_layer_0060a8a0
        }
    } else set_composite_text_layer_0060a8a0(sprite, nullptr, 0, 0, 0, nullptr, 0);
    // Four parsers share the real color1 word; their eight cdecl words remain pending.
    __asm {
        mov edi, original
        mov ebx, words
        mov eax, [ebx+24h]
        lea ecx, [ebx+24h]
        push eax
        push ecx
        call parse_layout_color_005fa970
        mov edx, [eax]
        mov eax, [ebx+28h]
        lea ecx, [ebx+24h]
        push eax
        push ecx
        mov [edi+1f2h], edx
        call parse_layout_color_005fa970
        mov edx, [eax]
        mov eax, [ebx+2ch]
        lea ecx, [ebx+24h]
        push eax
        push ecx
        mov [edi+1fah], edx
        call parse_layout_color_005fa970
        mov edx, [eax]
        mov eax, [ebx+30h]
        lea ecx, [ebx+24h]
        push eax
        push ecx
        mov [edi+202h], edx
        call parse_layout_color_005fa970
        mov edx, [eax]
        add esp, 20h
        mov [edi+20ah], edx
    }
}

void __fastcall dispose_composite_button_0060c3b0(void* button, void*) {
    auto* original = button;
    auto* first = field<void*>(original, 0x1ee);
    field<void* const*>(original, 0) = layout_composite_button_table_006f9e90;
    if (first) release_bitmap(first);
    for (const auto offset : {0x1f6u, 0x1feu, 0x206u}) {
        auto* resource = field<void*>(original, offset);
        if (resource) release_bitmap(resource);
    }
    if (field<std::uint8_t>(original, 0x16)) {
        auto* child = field<void*>(original, 0x12);
        if (child) {
            auto* table = field<const volatile std::uintptr_t*>(child, 0);
            reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(table[1])(child, 1);
        }
        auto* resource = field<void*>(original, 0x1e6);
        field<void*>(original, 0x12) = nullptr;
        field<void*>(original, 0x20e) = nullptr;
        if (resource) release_bitmap(resource);
        for (const auto offset : {0x1deu, 0x1e2u, 0x1dau, 0x1eau}) {
            resource = field<void*>(original, offset);
            if (resource) release_bitmap(resource);
        }
    }
    field<void* const*>(original, 0) = layout_button_list_table_006f9cf8;
    auto* values = field<void*>(original, 0x1d6);
    if (values) {
        mem_free_005cfccc(values);
        field<void*>(original, 0x1d6) = nullptr;
        field<std::uint32_t>(original, 0x1ca) = 0;
        field<std::uint32_t>(original, 0x1ce) = 0;
    }
    dispose_layout_button_base_0061ac20(original, nullptr);
}
__declspec(noinline) void* __fastcall destroy_composite_button_0060d3e0(void* button, void*, std::uint32_t) {
    auto* original = button;
    auto* flags = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    dispose_composite_button_0060c3b0(original, nullptr);
    if ((*reinterpret_cast<volatile std::uint8_t*>(flags) & 1u) && original) mem_free_005cfccc(original);
    return original;
}
}
