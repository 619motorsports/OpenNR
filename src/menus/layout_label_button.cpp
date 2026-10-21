#include "layout_layered_text.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 0060BB60..0060BBDF retains the cursor across base construction.
__declspec(noinline) void* __fastcall initialize_layout_control_0060bb60(void* button, void*, LayoutCursor* cursor) {
    auto* current = static_cast<LayoutCursor* volatile&>(cursor);
    initialize_layout_button_list_0060ac10(button, nullptr, current);
    auto* record = field<void*>(current, 4);
    auto* bytes = static_cast<char*>(record);
    field<void* const*>(button, 0) = layout_label_button_table_006f9e08;
    const auto mode = field<std::uint32_t>(record, 0x431);
    const auto identifier = field<std::uint32_t>(record, 0x327);
    const auto y = field<std::int32_t>(record, 0x108);
    const auto x = field<std::int32_t>(record, 0x104);
    build_label_button_0060bbe0(button, nullptr, x, y, identifier, bytes + 0x305, bytes + 0x316,
        reinterpret_cast<std::int32_t*>(bytes + 0x449), reinterpret_cast<std::int32_t*>(bytes + 0x451),
        bytes + 0x1CC, bytes + 0x1ED, bytes + 0x20E, bytes + 0x22F, bytes + 0x2D4, mode);
    return button;
}

// Main 0060BBE0..0060BDBB keeps parsed colors in the actual pending layer arguments.
__declspec(noinline) void __fastcall build_label_button_0060bbe0(void* button, void*, std::int32_t x,
    std::int32_t y, std::uint32_t identifier, const char* font1, const char* font2,
    std::int32_t* x_pair, std::int32_t* y_pair, const char* color1, const char* color2,
    const char* color3, const char* color4, const char* optional_color, std::uint32_t mode) {
    void* allocation = button;
    void* sprite = nullptr;
    if (mem_allocate_005cfce4(&allocation, 0x83) && allocation) {
        const auto text_identifier = static_cast<volatile std::uint32_t&>(identifier);
        const auto text_mode = static_cast<volatile std::uint32_t&>(mode);
        const auto initial_y = static_cast<volatile std::int32_t&>(y);
        const auto initial_x = static_cast<volatile std::int32_t&>(x);
        sprite = initialize_layered_text_00616830(allocation, nullptr, initial_x, initial_y, 5, text_mode, text_identifier);
    }
    field<void*>(button, 0x12) = sprite;
    if (!sprite) return;
    auto* xs = static_cast<std::int32_t* volatile&>(x_pair);
    const auto last_x = *reinterpret_cast<volatile std::int32_t*>(xs + 1);
    const auto first_x = *reinterpret_cast<volatile std::int32_t*>(xs);
    static_cast<volatile std::uint32_t&>(mode) = static_cast<std::uint32_t>(last_x);
    if (first_x > last_x) *reinterpret_cast<volatile std::int32_t*>(xs) = last_x;
    auto* ys = static_cast<std::int32_t* volatile&>(y_pair);
    const auto last_y = *reinterpret_cast<volatile std::int32_t*>(ys + 1);
    const auto first_y = *reinterpret_cast<volatile std::int32_t*>(ys);
    static_cast<volatile std::uint32_t&>(identifier) = static_cast<std::uint32_t>(last_y);
    if (first_y > last_y) *reinterpret_cast<volatile std::int32_t*>(ys) = last_y;
    field<void*>(button, 0x1FA) = sprite;
    __asm {
        push ecx
        mov eax, esp
        push color1
        push eax
        call parse_layout_color_005fa970
        add esp, 8
        push font2
        push 0
        push 0
        push 4
        mov ecx, sprite
        call set_text_layer_00616b20
    }
    set_text_layer_00616b20(sprite, nullptr, 3, 0, 0, static_cast<const char* volatile&>(font1), 0xFFFFFFFF);
    const auto layer_y = *reinterpret_cast<volatile std::int32_t*>(ys);
    const auto layer_x = *reinterpret_cast<volatile std::int32_t*>(xs);
    __asm {
        push ecx
        mov eax, esp
        push color1
        push eax
        call parse_layout_color_005fa970
        add esp, 8
        push font2
        push layer_y
        push layer_x
        push 2
        mov ecx, sprite
        call set_text_layer_00616b20
    }
    set_text_layer_00616b20(sprite, nullptr, 1, static_cast<std::uint32_t>(layer_x),
        static_cast<std::uint32_t>(layer_y), static_cast<const char* volatile&>(font1), 0);
    auto* optional = static_cast<const char* volatile&>(optional_color);
    if (*reinterpret_cast<const volatile char*>(optional)) {
        __asm {
            push ecx
            mov eax, esp
            push optional
            push eax
            call parse_layout_color_005fa970
            add esp, 8
            push font2
            push identifier
            push mode
            push 0
            mov ecx, sprite
            call set_text_layer_00616b20
        }
    } else set_text_layer_00616b20(sprite, nullptr, 0, 0, 0, nullptr, 0);
    // All four parsers reuse the public font2 word and retain their pending arguments.
    __asm {
        mov edi, button
        mov edx, color1
        lea eax, font2
        push edx
        push eax
        call parse_layout_color_005fa970
        mov ecx, dword ptr [eax]
        mov edx, color2
        lea eax, font2
        push edx
        push eax
        mov dword ptr [edi+1DEh], ecx
        call parse_layout_color_005fa970
        mov ecx, dword ptr [eax]
        mov edx, color3
        lea eax, font2
        push edx
        push eax
        mov dword ptr [edi+1E6h], ecx
        call parse_layout_color_005fa970
        mov ecx, dword ptr [eax]
        mov edx, color4
        lea eax, font2
        push edx
        push eax
        mov dword ptr [edi+1EEh], ecx
        call parse_layout_color_005fa970
        mov ecx, dword ptr [eax]
        add esp, 20h
        mov dword ptr [edi+1F6h], ecx
        mov ecx, dword ptr [edi+1FAh]
        mov edx, dword ptr [ecx]
        call dword ptr [edx+68h]
        mov eax, dword ptr [edi]
        push 1
        mov ecx, edi
        call dword ptr [eax+80h]
        mov ecx, dword ptr [edi+1FAh]
        mov edx, dword ptr [ecx]
        call dword ptr [edx+8]
    }
}
}
