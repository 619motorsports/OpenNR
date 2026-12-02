#include "layout_layered_state.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 00616BB0..00616BC8 changes only a zero byte.
__declspec(noinline) void __fastcall set_text_layer_flag_00616bb0(void* sprite, void*, std::uint32_t index) {
    const auto flags = field<std::uintptr_t>(sprite, 0x4B);
    const auto layer = static_cast<volatile std::uint32_t&>(index);
    auto* value = reinterpret_cast<volatile std::uint8_t*>(flags + layer);
    if (*value) return;
    *value = 1;
    auto* table = field<const volatile std::uintptr_t*>(sprite, 0);
    reinterpret_cast<void(__thiscall*)(void*)>(table[2])(sprite);
}

// Main 00616BD0..00616BE8 clears any nonzero byte.
__declspec(noinline) void __fastcall clear_text_layer_flag_00616bd0(void* sprite, void*, std::uint32_t index) {
    const auto flags = field<std::uintptr_t>(sprite, 0x4B);
    const auto layer = static_cast<volatile std::uint32_t&>(index);
    auto* value = reinterpret_cast<volatile std::uint8_t*>(flags + layer);
    if (!*value) return;
    *value = 0;
    auto* table = field<const volatile std::uintptr_t*>(sprite, 0);
    reinterpret_cast<void(__thiscall*)(void*)>(table[2])(sprite);
}

// Main 00616BF0..00616C10 reads the public color after the old array word.
__declspec(noinline) void __fastcall set_text_layer_color_00616bf0(void* sprite, void*, std::uint32_t index, std::uint32_t color) {
    const auto colors = field<std::uintptr_t>(sprite, 0x63);
    const auto layer = static_cast<volatile std::uint32_t&>(index);
    auto* value = reinterpret_cast<volatile std::uint32_t*>(colors + layer * 4u);
    const auto old = *value;
    const auto requested = static_cast<volatile std::uint32_t&>(color);
    if (old == requested) return;
    *value = requested;
    auto* table = field<const volatile std::uintptr_t*>(sprite, 0);
    reinterpret_cast<void(__thiscall*)(void*)>(table[2])(sprite);
}

// Main 0060BE20..0060BF93 retains one sprite through each five-call sequence.
__declspec(noinline) void __fastcall apply_label_button_state_0060be20(void* button, void*, std::uint32_t mode) {
    void* sprite = nullptr;
    std::uintptr_t color_address = 0;
    if (!field<std::uint8_t>(button, 0x8F)) {
        sprite = field<void*>(button, 0x1FA);
        set_text_layer_flag_00616bb0(sprite, nullptr, 4);
        set_text_layer_flag_00616bb0(sprite, nullptr, 3);
        clear_text_layer_flag_00616bd0(sprite, nullptr, 2);
        clear_text_layer_flag_00616bd0(sprite, nullptr, 1);
        set_text_layer_flag_00616bb0(sprite, nullptr, 0);
        color_address = reinterpret_cast<std::uintptr_t>(button) + 0x1F6u;
    } else {
        const auto initial_mode = *reinterpret_cast<volatile std::uint8_t*>(&mode);
        if (initial_mode & 4) {
            sprite = field<void*>(button, 0x1FA);
            clear_text_layer_flag_00616bd0(sprite, nullptr, 4);
            clear_text_layer_flag_00616bd0(sprite, nullptr, 3);
            set_text_layer_flag_00616bb0(sprite, nullptr, 2);
            set_text_layer_flag_00616bb0(sprite, nullptr, 1);
            set_text_layer_flag_00616bb0(sprite, nullptr, 0);
            color_address = reinterpret_cast<std::uintptr_t>(button) + 0x1EEu;
        } else if (initial_mode & 2) {
            sprite = field<void*>(button, 0x1FA);
            set_text_layer_flag_00616bb0(sprite, nullptr, 4);
            set_text_layer_flag_00616bb0(sprite, nullptr, 3);
            clear_text_layer_flag_00616bd0(sprite, nullptr, 2);
            clear_text_layer_flag_00616bd0(sprite, nullptr, 1);
            set_text_layer_flag_00616bb0(sprite, nullptr, 0);
            color_address = reinterpret_cast<std::uintptr_t>(button) + 0x1E6u;
        }
    }
    if (!color_address) {
        sprite = field<void*>(button, 0x1FA);
        set_text_layer_flag_00616bb0(sprite, nullptr, 4);
        set_text_layer_flag_00616bb0(sprite, nullptr, 3);
        clear_text_layer_flag_00616bd0(sprite, nullptr, 2);
        clear_text_layer_flag_00616bd0(sprite, nullptr, 1);
        set_text_layer_flag_00616bb0(sprite, nullptr, 0);
        color_address = reinterpret_cast<std::uintptr_t>(button) + 0x1DEu;
    }
    auto* bytes = reinterpret_cast<const volatile std::uint8_t*>(color_address);
    const std::uint32_t second = bytes[1];
    const std::uint32_t first = bytes[0];
    const std::uint32_t third = bytes[2];
    const std::uint32_t fourth = bytes[3];
    const auto color = first | (second << 8) | (third << 16) | (fourth << 24);
    set_text_layer_color_00616bf0(sprite, nullptr, 4, color);
    set_text_layer_color_00616bf0(sprite, nullptr, 2, color);
    // The actual invalidation boundary receives the late public word in EDX.
    const auto final_mode = static_cast<volatile std::uint32_t&>(mode);
    field<std::uint32_t>(button, 0x1B2) = final_mode;
    auto* table = field<const volatile std::uintptr_t*>(button, 0);
    reinterpret_cast<void(__fastcall*)(void*, std::uint32_t)>(table[0x70 / 4])(button, final_mode);
}
}
