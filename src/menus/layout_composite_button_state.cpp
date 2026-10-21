#include "layout_composite_button.h"
#include "layout_controls.h"
#include "window_dialog_events.h"

namespace nr2003::menus {
using pump_detail::field;
namespace {
std::uint32_t __fastcall apply_state(void* button, volatile std::uint32_t* mode_home, std::uint32_t incoming) {
    if (!field<std::uint8_t>(button, 0x16)) return incoming & 0xffffff00u;
    auto* sprite = field<void*>(button, 0x20e);
    const auto enabled = field<std::uint8_t>(button, 0x8f);
    auto* text = static_cast<char*>(sprite) + 0x137;
    const auto flags = *reinterpret_cast<volatile std::uint8_t*>(mode_home);
    const bool pressed = (flags & 4u) != 0;
    if (pressed) {
        for (std::uint32_t index = 5; index != 2; --index) clear_text_layer_flag_00616bd0(text, nullptr, index);
        for (std::uint32_t index = 3; index != 0; --index) set_text_layer_flag_00616bb0(text, nullptr, index - 1);
    } else {
        for (std::uint32_t index = 5; index != 2; --index) set_text_layer_flag_00616bb0(text, nullptr, index);
        for (std::uint32_t index = 3; index != 0; --index) clear_text_layer_flag_00616bd0(text, nullptr, index - 1);
    }
    std::uint32_t color_address;
    void* image;
    const auto base = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(button));
    if (!enabled) {
        image = pressed ? field<void*>(button, 0x1ea) : field<void*>(button, 0x1e6);
        if (pressed && (!image || !field<std::uint32_t>(button, 0x1c2))) image = field<void*>(button, 0x1e6);
        color_address = base + 0x20au;
    } else {
        image = field<void*>(button, pressed ? 0x1e2 : 0x1da);
        color_address = base + (pressed ? 0x202u : 0x1f2u);
        if (flags & 2u) {
            auto* hovered = field<void*>(button, 0x1de);
            color_address = base + 0x1fau;
            if (hovered) image = hovered;
        }
    }
    if (!color_address) color_address = base + 0x1f2u;
    if (!image) image = field<void*>(button, 0x1da);
    if (color_address) {
        auto* bytes = reinterpret_cast<const volatile std::uint8_t*>(color_address);
        const auto second = bytes[1];
        const auto first = bytes[0];
        const auto third = bytes[2];
        const auto fourth = bytes[3];
        const std::uint32_t color = first | (second << 8) | (third << 16) | (fourth << 24);
        set_composite_layer_color_0060a8f0(sprite, nullptr, 5, color);
        set_composite_layer_color_0060a8f0(sprite, nullptr, 2, color);
    }
    if (image) replace_composite_bitmap_0060a840(sprite, nullptr, field<void*>(image, 12));
    std::uint32_t result;
    __asm {
        mov esi, button
        mov ecx, mode_home
        mov eax, [ecx]
        mov edx, [esi]
        mov ecx, esi
        mov [esi+1b2h], eax
        call dword ptr [edx+70h]
        mov result, eax
    }
    return result;
}
}

// This entry retains incoming EAX and the actual public mode word for the complete C++ body.
__declspec(naked) std::uint32_t __fastcall apply_composite_button_state_0060c4e0(void*, void*, std::uint32_t) {
    __asm {
        push eax
        lea edx, [esp+8]
        call apply_state
        ret 4
    }
}
__declspec(naked) std::uint32_t __fastcall set_composite_button_checked_0060d390(void*, void*, std::uint32_t) {
    __asm {
        mov eax, [ecx+1aeh]
        mov edx, [esp+4]
        and eax, 2
        neg edx
        sbb edx, edx
        and edx, 3
        inc edx
        or eax, edx
        mov [esp+4], eax
        jmp set_layout_child_state_0060b1d0
    }
}
std::uint32_t __fastcall composite_button_payload_0060d3b0(void* button, void*, std::uint32_t* output) {
    const auto state = field<std::uint32_t>(button, 0x1ae);
    const auto value = (state >> 2u) & 1u;
    *static_cast<volatile std::uint32_t*>(output) = value;
    return value;
}
std::uint32_t __fastcall composite_button_checked_0060d3d0(void* button, void*) {
    return (field<std::uint32_t>(button, 0x1ae) >> 2u) & 1u;
}
__declspec(naked) std::uint32_t __fastcall set_composite_button_text_0060ce90(void*, void*, std::uint32_t) {
    __asm {
        mov ecx, [ecx+20eh]
        add ecx, 137h
        mov eax, [ecx]
        jmp dword ptr [eax+74h]
    }
}
}
