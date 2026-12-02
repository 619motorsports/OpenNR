#include "layout_composite_button.h"
#include "layout_control_lifetime.h"
#include <initializer_list>

namespace nr2003::menus {
using pump_detail::field;
namespace {
void* load_bitmap(const char* name) {
    return load_bitmap_name_00611f50(resource_manager_00611db0(), nullptr, name);
}
void release_bitmap(void* resource) {
    resource_manager_00611db0()->release_00612950(resource);
}
}

// Main 0060BFD0.
void* __fastcall initialize_layout_control_0060bfd0(void* button, void*, LayoutCursor* cursor) {
    initialize_layout_button_list_0060ac10(button, nullptr, cursor);
    auto* record = field<char*>(cursor, 4);
    field<void*>(button, 0x20e) = nullptr;
    field<void* const*>(button, 0) = layout_composite_button_table_006f9e90;
    auto* first = load_bitmap(record + 0x250);
    field<void*>(button, 0x1da) = first;
    auto* second = load_bitmap(record + 0x271);
    field<void*>(button, 0x1de) = second;
    auto* third = load_bitmap(record + 0x292);
    field<void*>(button, 0x1e2) = third;
    auto* fourth = load_bitmap(record + 0x2b3);
    field<void*>(button, 0x1e6) = fourth;
    auto* fifth = load_bitmap(record + 0x3b0);
    field<void*>(button, 0x1ea) = fifth;
    if (!first) {
        if (second) release_bitmap(second);
        if (third) release_bitmap(third);
        if (fourth) release_bitmap(fourth);
        if (fifth) release_bitmap(fifth);
        return button;
    }
    build_composite_button_0060c190(button, nullptr, field<std::uint32_t>(record, 0x104),
        field<std::uint32_t>(record, 0x108), field<std::uint32_t>(record, 0x435),
        field<std::uint32_t>(record, 0x439), field<std::uint32_t>(record, 0x327),
        record + 0x305, record + 0x316, reinterpret_cast<std::int32_t*>(record + 0x449),
        reinterpret_cast<std::int32_t*>(record + 0x451), record + 0x1cc, record + 0x1ed,
        record + 0x20e, record + 0x22f, record + 0x2d4, field<std::uint32_t>(record, 0x431));
    if (field<void*>(button, 0x12)) {
        auto* sprite = field<void*>(button, 0x20e);
        field<std::uint8_t>(button, 0x16) = 1;
        merge_composite_bounds_0060a920(sprite, nullptr);
        apply_composite_button_state_0060c4e0(button, nullptr, 1);
        auto* current = field<void*>(button, 0x20e);
        auto* table = field<const volatile std::uintptr_t*>(current, 0);
        reinterpret_cast<void(__thiscall*)(void*)>(table[2])(current);
    }
    return button;
}

// Main 0060C190.
void __fastcall build_composite_button_0060c190(void* button, void*,
    std::uint32_t x, std::uint32_t y, std::uint32_t offset_x, std::uint32_t offset_y, std::uint32_t identifier,
    const char* font1, const char* font2, std::int32_t* x_pair, std::int32_t* y_pair,
    const char* color1, const char* color2, const char* color3, const char* color4,
    const char* optional_color, std::uint32_t mode) {
    void* allocation = nullptr;
    void* sprite = nullptr;
    if (mem_allocate_005cfce4(&allocation, 0x1c2) && allocation) {
        auto* bitmap = field<void*>(field<void*>(button, 0x1da), 12);
        sprite = initialize_bitmap_text_sprite_0060a760(allocation, nullptr, x, y,
            offset_x, offset_y, mode, identifier, bitmap);
    }
    field<void*>(button, 0x12) = sprite;
    if (!sprite) return;
    const auto last_x = static_cast<std::uint32_t>(x_pair[1]);
    if (x_pair[0] > x_pair[1]) x_pair[0] = x_pair[1];
    const auto last_y = static_cast<std::uint32_t>(y_pair[1]);
    if (y_pair[0] > y_pair[1]) y_pair[0] = y_pair[1];
    field<void*>(button, 0x20e) = sprite;

    std::uint32_t parsed_color = 0;
    parse_layout_color_005fa970(&parsed_color, color1);
    set_composite_text_layer_0060a8a0(sprite, nullptr, 5, 0, 0, font2, parsed_color);
    set_composite_text_layer_0060a8a0(sprite, nullptr, 4, 0, 0, font2, 0);
    if (optional_color && *optional_color) {
        parse_layout_color_005fa970(&parsed_color, optional_color);
        set_composite_text_layer_0060a8a0(sprite, nullptr, 3, last_x, last_y, font2, parsed_color);
    } else {
        set_composite_text_layer_0060a8a0(sprite, nullptr, 3, 0, 0, nullptr, 0);
    }
    const auto layer_y = static_cast<std::uint32_t>(y_pair[0]);
    const auto layer_x = static_cast<std::uint32_t>(x_pair[0]);
    parse_layout_color_005fa970(&parsed_color, color1);
    set_composite_text_layer_0060a8a0(sprite, nullptr, 2, layer_x, layer_y, font2, parsed_color);
    set_composite_text_layer_0060a8a0(sprite, nullptr, 1, layer_x, layer_y, font1, 0);
    if (optional_color && *optional_color) {
        parse_layout_color_005fa970(&parsed_color, optional_color);
        set_composite_text_layer_0060a8a0(sprite, nullptr, 0, last_x + layer_x, last_y + layer_y, font2, parsed_color);
    } else {
        set_composite_text_layer_0060a8a0(sprite, nullptr, 0, 0, 0, nullptr, 0);
    }

    const auto* c1 = static_cast<const std::uint32_t*>(parse_layout_color_005fa970(&parsed_color, color1));
    field<std::uint32_t>(button, 0x1f2) = *c1;
    const auto* c2 = static_cast<const std::uint32_t*>(parse_layout_color_005fa970(&parsed_color, color2));
    field<std::uint32_t>(button, 0x1fa) = *c2;
    const auto* c3 = static_cast<const std::uint32_t*>(parse_layout_color_005fa970(&parsed_color, color3));
    field<std::uint32_t>(button, 0x202) = *c3;
    const auto* c4 = static_cast<const std::uint32_t*>(parse_layout_color_005fa970(&parsed_color, color4));
    field<std::uint32_t>(button, 0x20a) = *c4;
}

// Main 0060C3B0.
void __fastcall dispose_composite_button_0060c3b0(void* button, void*) {
    auto* first = field<void*>(button, 0x1ee);
    field<void* const*>(button, 0) = layout_composite_button_table_006f9e90;
    if (first) release_bitmap(first);
    for (const auto offset : {0x1f6u, 0x1feu, 0x206u}) {
        auto* resource = field<void*>(button, offset);
        if (resource) release_bitmap(resource);
    }
    if (field<std::uint8_t>(button, 0x16)) {
        auto* child = field<void*>(button, 0x12);
        if (child) {
            auto* table = field<const volatile std::uintptr_t*>(child, 0);
            reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(table[1])(child, 1);
        }
        auto* resource = field<void*>(button, 0x1e6);
        field<void*>(button, 0x12) = nullptr;
        field<void*>(button, 0x20e) = nullptr;
        if (resource) release_bitmap(resource);
        for (const auto offset : {0x1deu, 0x1e2u, 0x1dau, 0x1eau}) {
            resource = field<void*>(button, offset);
            if (resource) release_bitmap(resource);
        }
    }
    field<void* const*>(button, 0) = layout_button_list_table_006f9cf8;
    auto* values = field<void*>(button, 0x1d6);
    if (values) {
        mem_free_005cfccc(values);
        field<void*>(button, 0x1d6) = nullptr;
        field<std::uint32_t>(button, 0x1ca) = 0;
        field<std::uint32_t>(button, 0x1ce) = 0;
    }
    dispose_layout_button_base_0061ac20(button, nullptr);
}

// Main 0060D3E0.
void* __fastcall destroy_composite_button_0060d3e0(void* button, void*, std::uint32_t flags) {
    dispose_composite_button_0060c3b0(button, nullptr);
    if ((flags & 1u) && button) mem_free_005cfccc(button);
    return button;
}
}
