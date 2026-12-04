#include "layout_layered_text.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 0060BB60..0060BBDF retains the cursor across base construction.
void* __fastcall initialize_layout_control_0060bb60(void* button, void*, LayoutCursor* cursor) {
    initialize_layout_button_list_0060ac10(button, nullptr, cursor);
    auto* record = field<void*>(cursor, 4);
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

// Main 0060BBE0..0060BDBB.
void __fastcall build_label_button_0060bbe0(void* button, void*, std::int32_t x,
    std::int32_t y, std::uint32_t identifier, const char* font1, const char* font2,
    std::int32_t* x_pair, std::int32_t* y_pair, const char* color1, const char* color2,
    const char* color3, const char* color4, const char* optional_color, std::uint32_t mode) {
    void* allocation = button;
    void* sprite = nullptr;
    if (mem_allocate_005cfce4(&allocation, 0x83) && allocation) {
        sprite = initialize_layered_text_00616830(allocation, nullptr, x, y, 5, mode, identifier);
    }
    field<void*>(button, 0x12) = sprite;
    if (!sprite) return;
    const auto last_x = x_pair[1];
    if (x_pair[0] > last_x) x_pair[0] = last_x;
    const auto last_y = y_pair[1];
    if (y_pair[0] > last_y) y_pair[0] = last_y;
    field<void*>(button, 0x1FA) = sprite;

    std::uint32_t parsed_color = 0;
    parse_layout_color_005fa970(&parsed_color, color1);
    set_text_layer_00616b20(sprite, nullptr, 4, 0, 0, font2, parsed_color);
    set_text_layer_00616b20(sprite, nullptr, 3, 0, 0, font1, 0xFFFFFFFFu);

    const auto layer_y = y_pair[0];
    const auto layer_x = x_pair[0];
    parse_layout_color_005fa970(&parsed_color, color1);
    set_text_layer_00616b20(sprite, nullptr, 2, static_cast<std::uint32_t>(layer_x),
        static_cast<std::uint32_t>(layer_y), font2, parsed_color);
    set_text_layer_00616b20(sprite, nullptr, 1, static_cast<std::uint32_t>(layer_x),
        static_cast<std::uint32_t>(layer_y), font1, 0);

    if (optional_color && *optional_color) {
        parse_layout_color_005fa970(&parsed_color, optional_color);
        set_text_layer_00616b20(sprite, nullptr, 0, static_cast<std::uint32_t>(last_x),
            static_cast<std::uint32_t>(last_y), font2, parsed_color);
    } else {
        set_text_layer_00616b20(sprite, nullptr, 0, 0, 0, nullptr, 0);
    }

    const auto* c1 = static_cast<const std::uint32_t*>(parse_layout_color_005fa970(&parsed_color, color1));
    field<std::uint32_t>(button, 0x1DE) = *c1;
    const auto* c2 = static_cast<const std::uint32_t*>(parse_layout_color_005fa970(&parsed_color, color2));
    field<std::uint32_t>(button, 0x1E6) = *c2;
    const auto* c3 = static_cast<const std::uint32_t*>(parse_layout_color_005fa970(&parsed_color, color3));
    field<std::uint32_t>(button, 0x1EE) = *c3;
    const auto* c4 = static_cast<const std::uint32_t*>(parse_layout_color_005fa970(&parsed_color, color4));
    field<std::uint32_t>(button, 0x1F6) = *c4;

    auto* text_sprite = field<void*>(button, 0x1FA);
    auto* sprite_table = field<const volatile std::uintptr_t*>(text_sprite, 0);
    reinterpret_cast<void(__thiscall*)(void*)>(sprite_table[0x68 / 4])(text_sprite);

    auto* button_table = field<const volatile std::uintptr_t*>(button, 0);
    reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(button_table[0x80 / 4])(button, 1);

    text_sprite = field<void*>(button, 0x1FA);
    sprite_table = field<const volatile std::uintptr_t*>(text_sprite, 0);
    reinterpret_cast<void(__thiscall*)(void*)>(sprite_table[2])(text_sprite);
}
}
