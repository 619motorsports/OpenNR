#include "layout_layered_text.h"
#include "layout_text_methods.h"
#include "view_object_initialize.h"
#include "bff_metrics.h"
#include "layout_layered_methods.h"

// === src/menus/layout_layered_text.cpp ===
namespace nr2003::menus {
using pump_detail::field;

// Main 00616830..00616A56 retains one allocator output word and the public count reads.
__declspec(noinline) void* __fastcall initialize_layered_text_00616830(void* sprite, void*,
    std::int32_t x, std::int32_t y, std::uint32_t count, std::uint32_t mode, std::uint32_t identifier) {
    const auto initial_x = static_cast<volatile std::int32_t&>(x);
    const auto initial_y = static_cast<volatile std::int32_t&>(y);
    initialize_view_resource_base_00614fd0(sprite, nullptr, initial_x, initial_y, 0, 0, 0, 0);
    const auto text_mode = static_cast<volatile std::uint32_t&>(mode);
    field<std::int32_t>(sprite, 0x73) = initial_y;
    const auto text_identifier = static_cast<volatile std::uint32_t&>(identifier);
    field<std::int32_t>(sprite, 0x6F) = initial_x;
    field<std::uint32_t>(sprite, 0x77) = text_mode;
    field<void* const*>(sprite, 0) = layout_layered_text_sprite_table_006fa700;
    field<void*>(sprite, 0x7B) = nullptr;
    field<std::uint32_t>(sprite, 0x7F) = 0;
    std::uint16_t text[4096];
    void* output;
    if (translate_layout_text_005f9730(layout_text_catalog_00f72794, nullptr, text_identifier, text, 0xFFF) == 1) {
        const auto size = layout_text_length_005fa9d0(text) * 2u + 2u;
        auto* allocated = mem_allocate_005cfce4(&output, size) ? output : nullptr;
        field<void*>(sprite, 0x7B) = allocated;
        if (allocated) {
            copy_layout_text_005fa9f0(static_cast<std::uint16_t*>(allocated), text);
            field<std::uint32_t>(sprite, 0x7F) = text_identifier;
        }
    }
    const auto initial_count = static_cast<volatile std::uint32_t&>(count);
    field<std::uint32_t>(sprite, 0x47) = initial_count;
    auto* flags = mem_allocate_005cfce4(&output, initial_count) ? static_cast<std::uint8_t*>(output) : nullptr;
    const auto initial_bytes = initial_count * 4u;
    field<void*>(sprite, 0x4B) = flags;
    auto* xs = mem_allocate_005cfce4(&output, initial_bytes) ? static_cast<std::uint32_t*>(output) : nullptr;
    field<void*>(sprite, 0x4F) = xs;
    auto* ys = mem_allocate_005cfce4(&output, initial_bytes) ? static_cast<std::uint32_t*>(output) : nullptr;
    auto bytes = static_cast<volatile std::uint32_t&>(count) * 4u;
    field<void*>(sprite, 0x53) = ys;
    auto* widths = mem_allocate_005cfce4(&output, bytes) ? static_cast<std::uint32_t*>(output) : nullptr;
    bytes = static_cast<volatile std::uint32_t&>(count) * 4u;
    field<void*>(sprite, 0x57) = widths;
    auto* heights = mem_allocate_005cfce4(&output, bytes) ? static_cast<std::uint32_t*>(output) : nullptr;
    field<void*>(sprite, 0x5B) = heights;
    bytes = static_cast<volatile std::uint32_t&>(count) * 4u;
    auto* fonts = mem_allocate_005cfce4(&output, bytes) ? static_cast<std::uint32_t*>(output) : nullptr;
    bytes = static_cast<volatile std::uint32_t&>(count) * 4u;
    field<void*>(sprite, 0x5F) = fonts;
    auto* colors = mem_allocate_005cfce4(&output, bytes) ? output : nullptr;
    field<void*>(sprite, 0x63) = colors;
    std::uint32_t index = 0;
    if (static_cast<volatile std::uint32_t&>(count)) {
        std::uint32_t limit;
        do {
            *reinterpret_cast<volatile std::uint8_t*>(flags + index) = 0;
            *reinterpret_cast<volatile std::uint32_t*>(xs + index) = 0;
            *reinterpret_cast<volatile std::uint32_t*>(ys + index) = 0;
            *reinterpret_cast<volatile std::uint32_t*>(widths + index) = 0;
            ++index;
            *reinterpret_cast<volatile std::uint32_t*>(heights + index - 1) = 0;
            limit = static_cast<volatile std::uint32_t&>(count);
            *reinterpret_cast<volatile std::uint32_t*>(fonts + index - 1) = 0;
        } while (index < limit);
    }
    field<std::uint32_t>(sprite, 0x6B) = 0;
    field<std::uint32_t>(sprite, 0x67) = 0;
    return sprite;
}

// Main 00616B20..00616BA5 keeps the font argument pending across the manager getter.
__declspec(noinline) void __fastcall set_text_layer_00616b20(void* sprite, void*, std::uint32_t index,
    std::uint32_t x, std::uint32_t y, const char* font_name, std::uint32_t color) {
    const auto layer_x = static_cast<volatile std::uint32_t&>(x);
    const auto layer = static_cast<volatile std::uint32_t&>(index);
    auto* xs = field<std::uint32_t*>(sprite, 0x4F);
    auto* ys = field<std::uint32_t*>(sprite, 0x53);
    *reinterpret_cast<volatile std::uint32_t*>(xs + layer) = layer_x;
    const auto name = static_cast<const char* volatile&>(font_name);
    const auto layer_y = static_cast<volatile std::uint32_t&>(y);
    *reinterpret_cast<volatile std::uint32_t*>(ys + layer) = layer_y;
    void* font = load_layout_font_00612040(resource_manager_00611db0(), nullptr, name);
    auto* fonts = field<void**>(sprite, 0x5F);
    *reinterpret_cast<void* volatile*>(fonts + layer) = font;
    if (font) {
        const auto raw_mode = field<std::uint32_t>(sprite, 0x77);
        auto* text = field<const std::uint16_t*>(sprite, 0x7B);
        const auto metrics_mode = (raw_mode & 0xFFFFFF00u) | static_cast<std::uint32_t>(raw_mode == 0);
        const auto width = text_width_005fa4d0(static_cast<BffResource*>(font), nullptr, text, 0, metrics_mode);
        auto* widths = field<std::uint32_t*>(sprite, 0x57);
        const auto ascent = field<std::uint32_t>(font, 0xC);
        *reinterpret_cast<volatile std::uint32_t*>(widths + layer) = static_cast<std::uint32_t>(width);
        const auto descent = field<std::uint32_t>(font, 0x10);
        auto* heights = field<std::uint32_t*>(sprite, 0x5B);
        auto* colors = field<std::uint32_t*>(sprite, 0x63);
        *reinterpret_cast<volatile std::uint32_t*>(heights + layer) = ascent + descent + 1u;
        *reinterpret_cast<volatile std::uint32_t*>(colors + layer) = static_cast<volatile std::uint32_t&>(color);
    } else {
        auto* colors = field<std::uint32_t*>(sprite, 0x63);
        *reinterpret_cast<volatile std::uint32_t*>(colors + layer) = static_cast<volatile std::uint32_t&>(color);
    }
}
}

// === src/menus/layout_layered_table.cpp ===
namespace nr2003::menus {
void* const layout_layered_text_sprite_table_006fa700[30] = {
    reinterpret_cast<void*>(view_resource_ready_005fc800),
    reinterpret_cast<void*>(destroy_layered_text_006170f0),
    reinterpret_cast<void*>(invalidate_view_resource_006150b0),
    reinterpret_cast<void*>(set_view_resource_order_006151b0),
    reinterpret_cast<void*>(view_resource_order_005fc7d0),
    reinterpret_cast<void*>(hide_view_resource_006151e0),
    reinterpret_cast<void*>(show_view_resource_00615200),
    reinterpret_cast<void*>(move_view_resource_006150d0),
    reinterpret_cast<void*>(move_layered_anchor_006170d0),
    reinterpret_cast<void*>(resize_view_resource_00615140),
    reinterpret_cast<void*>(view_resource_live_005fc7f0),
    reinterpret_cast<void*>(view_resource_entry_11_005fc820),
    reinterpret_cast<void*>(view_resource_entry_12_005fc810),
    reinterpret_cast<void*>(view_resource_entry_13_005fc830),
    reinterpret_cast<void*>(view_resource_entry_14_005fc850),
    reinterpret_cast<void*>(view_resource_entry_15_005fc840),
    reinterpret_cast<void*>(view_resource_entry_16_005fc860),
    reinterpret_cast<void*>(view_resource_entry_17_005fc870),
    reinterpret_cast<void*>(view_resource_entry_18_005fc880),
    reinterpret_cast<void*>(view_resource_entry_19_005fc890),
    reinterpret_cast<void*>(view_resource_entry_20_005fc8a0),
    reinterpret_cast<void*>(draw_layered_text_00616d20),
    reinterpret_cast<void*>(view_resource_contains_005fc8b0),
    reinterpret_cast<void*>(attach_view_resource_registry_00615220),
    reinterpret_cast<void*>(view_resource_entry_24_005fc8f0),
    reinterpret_cast<void*>(view_resource_entry_25_005fc900),
    reinterpret_cast<void*>(size_layered_text_00616c20),
    reinterpret_cast<void*>(set_layered_byte_text_00616ef0),
    reinterpret_cast<void*>(replace_layered_text_00616dd0),
    reinterpret_cast<void*>(set_layered_catalog_text_00616ea0),
};
}
