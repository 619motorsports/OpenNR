#include "layout_multiline.h"
#include "../graphics/main_bitmap.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FC9B0..005FCA64.
void* __fastcall initialize_multiline_sprite_005fc9b0(
    void* sprite,
    void*,
    const std::uint32_t* rectangle,
    const char* font_name,
    std::uint32_t color,
    std::uint32_t mode,
    std::uint32_t spacing) {
    const std::uint32_t top = rectangle[1];
    const std::uint32_t height = rectangle[3] - top + 1u;
    const std::uint32_t left = rectangle[0];
    const std::uint32_t width = rectangle[2] - left + 1u;

    initialize_view_resource_base_00614fd0(sprite, nullptr, left, top, width, height, 0, 0);

    auto** const rows_out = reinterpret_cast<void**>(static_cast<std::uint8_t*>(sprite) + 0x53);
    field<std::uint32_t>(sprite, 0x47) = 0;
    field<std::uint32_t>(sprite, 0x4B) = 4;
    field<std::uint32_t>(sprite, 0x4F) = 4;
    if (!mem_allocate_005cfce4(rows_out, 16)) {
        *rows_out = nullptr;
    }

    field<std::uint8_t>(sprite, 0x73) = static_cast<std::uint8_t>(color);
    field<std::uint8_t>(sprite, 0x74) = static_cast<std::uint8_t>(color >> 8);
    field<std::uint8_t>(sprite, 0x75) = static_cast<std::uint8_t>(color >> 16);
    field<std::uint8_t>(sprite, 0x76) = static_cast<std::uint8_t>(color >> 24);
    field<std::uint32_t>(sprite, 0x77) = mode;
    field<std::uint32_t>(sprite, 0x7B) = spacing;
    field<void* const*>(sprite, 0) = layout_multiline_sprite_table_006f8f10;

    void* const font = load_layout_font_00612040(resource_manager_00611db0(), nullptr, font_name);
    field<void*>(sprite, 0x6F) = font;
    if (font != nullptr) {
        const std::int32_t divisor = static_cast<std::int32_t>(
            field<std::uint32_t>(font, 0x10) + field<std::uint32_t>(font, 0xC) + spacing + 1u);
        const std::int32_t visible = static_cast<std::int32_t>(height) / divisor;
        field<std::uint32_t>(sprite, 0x6B) = static_cast<std::uint32_t>(visible);
    }

    clear_multiline_rows_005fcee0(sprite, nullptr);
    return sprite;
}

// NR2003.exe 005FCAC0..005FCB4F.
void* __fastcall initialize_layout_control_005fcac0(
    void* control,
    void*,
    std::uint32_t name_word,
    std::uint32_t left,
    std::uint32_t top,
    std::uint32_t right,
    std::uint32_t bottom,
    std::uint32_t font_word,
    std::uint32_t color,
    std::uint32_t mode,
    std::uint32_t spacing,
    std::uint32_t flags) {
    const auto* const name = reinterpret_cast<const char*>(static_cast<std::uintptr_t>(name_word));
    initialize_multiline_base_005fdb60(control, nullptr, name, 8, flags, left, top, 0);

    auto** const child_slot = reinterpret_cast<void**>(static_cast<std::uint8_t*>(control) + 0x12);
    field<void**>(control, 0x1B2) = child_slot;
    field<void* const*>(control, 0) = layout_multiline_control_table_006f8f78;
    field<std::uint8_t>(control, 0x16) = 0;

    void* allocated = nullptr;
    void* sprite = nullptr;
    if (mem_allocate_005cfce4(&allocated, 0x7F) && allocated != nullptr) {
        const std::uint32_t rectangle[4] = { left, top, right, bottom };
        std::uint32_t copied_color = 0;
        reinterpret_cast<BitmapColorView*>(&copied_color)->copy_bitmap_color_00446e70(&color);
        const auto* const font_name =
            reinterpret_cast<const char*>(static_cast<std::uintptr_t>(font_word));
        sprite = initialize_multiline_sprite_005fc9b0(
            allocated, nullptr, rectangle, font_name, copied_color, mode, spacing);
    }

    *child_slot = sprite;
    if (sprite != nullptr) {
        field<std::uint8_t>(control, 0x16) = 1;
    }
    return control;
}
}
