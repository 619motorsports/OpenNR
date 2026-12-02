#include "layout_column_row_remove.h"
#include "bff_tree.h"
#include "view_tables.h"
#include <intrin.h>
#include "layout_column_internal.h"
#include "../core/crt_curve_math.h"
#include "bff_draw.h"
#include "bff_metrics.h"
#include "layout_column_hover.h"
#include "layout_controls.h"
#include "layout_text_methods.h"
#include "view_manager.h"
#include "view_registry_renderer.h"

// === src/menus/layout_column_row_remove.cpp ===
namespace nr2003::menus {
// Main 006074F0..00607577, 136 bytes. Keep the captured cell across both frees.
__declspec(noinline) std::uint32_t __fastcall remove_column_cell_006074f0(void* column, void*, std::int32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(column);
    const Word requested = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress())[1];
    Word cursor = *reinterpret_cast<const volatile Word*>(self + 0x18u);
    if (static_cast<std::int32_t>(requested) > 0) {
        const Word count = *reinterpret_cast<const volatile Word*>(self + 0xCu);
        const Word end = cursor + count * 4u;
        Word remaining = requested;
        do {
            if (cursor != end) cursor += 4u;
        } while (--remaining != 0);
    }
    const Word first_count = *reinterpret_cast<const volatile Word*>(self + 0xCu);
    const Word first_begin = *reinterpret_cast<const volatile Word*>(self + 0x18u);
    if (cursor != first_begin + first_count * 4u) {
        const Word cell = *reinterpret_cast<const volatile Word*>(cursor);
        if (cell) {
            const Word text = *reinterpret_cast<const volatile Word*>(cell);
            if (text) mem_free_005cfccc(reinterpret_cast<void*>(text));
            mem_free_005cfccc(reinterpret_cast<void*>(cell));
        }
    }
    const Word count = *reinterpret_cast<const volatile Word*>(self + 0xCu);
    const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x18u);
    if (cursor == begin + count * 4u || count == 0) return count;
    const Word end = begin + count * 4u;
    Word source = cursor + 4u;
    if (source != end) {
        const Word delta = cursor - source;
        do {
            const Word value = *reinterpret_cast<const volatile Word*>(source);
            *reinterpret_cast<volatile Word*>(delta + source) = value;
            source += 4u;
        } while (source != end);
    }
    *reinterpret_cast<volatile Word*>(self + 0xCu) = count - 1u;
    return source;
}

// Main 00607C30..00607CFC, 205 bytes. Capture the row after the initial tree lookup.
__declspec(noinline) std::uint32_t __fastcall remove_column_row_00607c30(void* column, void*, std::int32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(column);
    const Word root = *reinterpret_cast<const volatile Word*>(self + 0x53u);
    Word node;
    if (root) {
        node = reinterpret_cast<Word>(bff_minimum_0045b2b0(reinterpret_cast<ResourceNodeBase*>(root)));
    } else {
        volatile Word output;
        column_tree_end_00609500(reinterpret_cast<void*>(self + 0x47u), nullptr,
            reinterpret_cast<void**>(const_cast<Word*>(&output)));
        node = output;
    }
    Word remaining = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress())[1];
    const Word sentinel = self + 0x4Bu;
    if (node != sentinel) {
        do {
            const Word payload = *reinterpret_cast<const volatile Word*>(node + 0x14u);
            remove_column_cell_006074f0(reinterpret_cast<void*>(payload), nullptr, static_cast<std::int32_t>(remaining));
            node = reinterpret_cast<Word>(bff_successor_0045b280(reinterpret_cast<ResourceNodeBase*>(node)));
        } while (node != sentinel);
    }
    Word cursor = *reinterpret_cast<const volatile Word*>(self + 0x67u);
    if (static_cast<std::int32_t>(remaining) > 0) {
        const Word count = *reinterpret_cast<const volatile Word*>(self + 0x5Bu);
        const Word end = cursor + count * 8u;
        do {
            if (cursor != end) cursor += 8u;
        } while (--remaining != 0);
    }
    const Word first_count = *reinterpret_cast<const volatile Word*>(self + 0x5Bu);
    const Word first_begin = *reinterpret_cast<const volatile Word*>(self + 0x67u);
    if (cursor != first_begin + first_count * 8u) {
        const Word count = *reinterpret_cast<const volatile Word*>(self + 0x5Bu);
        if (count) {
            const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x67u);
            const Word end = begin + count * 8u;
            Word source = cursor + 8u;
            if (source != end) {
                do {
                    const Word value = *reinterpret_cast<const volatile Word*>(source);
                    const Word destination = source - 8u;
                    *reinterpret_cast<volatile Word*>(destination) = value;
                    Word byte = source - 4u;
                    Word offset = 0;
                    do {
                        const auto value_byte = *reinterpret_cast<const volatile std::uint8_t*>(byte + 8u);
                        *reinterpret_cast<volatile std::uint8_t*>(byte) = value_byte;
                        ++byte;
                    } while (++offset < 4u);
                    source += 8u;
                } while (source != end);
            }
            const Word current_count = *reinterpret_cast<const volatile Word*>(self + 0x5Bu);
            *reinterpret_cast<volatile Word*>(self + 0x5Bu) = current_count - 1u;
        }
    }
    const Word table = *reinterpret_cast<const volatile Word*>(self);
    const Word method = *reinterpret_cast<const volatile Word*>(table + 8u);
    using Invalidate = Word (__fastcall*)(void*, void*);
    return reinterpret_cast<Invalidate>(method)(column, nullptr);
}

// Main 00609500..0060950B reads the output home before publication.
__declspec(noinline) void** __fastcall column_tree_end_00609500(void* tree, void*, void**) {
    using Word = std::uint32_t;
    auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word output = home[0];
    const Word sentinel = reinterpret_cast<Word>(tree) + 4u;
    *reinterpret_cast<volatile Word*>(output) = sentinel;
    return reinterpret_cast<void**>(output);
}
}

// === src/menus/layout_column_render.cpp ===
namespace nr2003::menus {
using core::crt_ceil_006c510e;
using core::crt_ftol_double;

// Main 006092D0..006092E7. Translate both X coordinates, preserving their original difference.
std::uint32_t __fastcall set_column_draw_rectangle_left_006092d0(void* rect, void*, std::uint32_t left) {
    auto* const r = static_cast<volatile std::uint32_t*>(rect);
    const std::uint32_t width = r[2] - r[0] + 1u;
    r[0] = left;
    const std::uint32_t right = width + left - 1u;
    r[2] = right;
    return right;
}

// Main 006029D0..006029E9. Translate both Y coordinates, preserving their original difference.
std::uint32_t __fastcall set_layout_draw_rectangle_top_006029d0(void* rect, void*, std::uint32_t top) {
    auto* const r = static_cast<volatile std::uint32_t*>(rect);
    const std::uint32_t height = r[3] - r[1] + 1u;
    r[1] = top;
    const std::uint32_t bottom = height + top - 1u;
    r[3] = bottom;
    return bottom;
}

// Main 00608110..00608519. Child table +54h.
void __fastcall draw_layout_column_child_00608110(void* child, void*, std::int32_t origin_x, std::int32_t origin_y) {
    auto* const base = static_cast<std::uint8_t*>(child);
    void* const tree = base + 0x47u;
    void* node = nullptr;
    void* end_node = nullptr;
    column_tree_begin_006094d0(tree, nullptr, &node);
    column_tree_end_00609500(tree, nullptr, &end_node);

    const float scale_x = get_view_manager_0060ebc0()->scale_x;
    const float scale_y = get_view_manager_0060ebc0()->scale_y;
    const std::int32_t child_height =
        *reinterpret_cast<const volatile std::int32_t*>(base + 0x14u) -
        *reinterpret_cast<const volatile std::int32_t*>(base + 0x0Cu) + 1;
    if (node == end_node) return;

    const std::int32_t rect_bottom_init = child_height - 1;
    const std::int32_t child_offset_y = *reinterpret_cast<const volatile std::int32_t*>(base + 0x3Au) + origin_y;
    const std::int32_t child_offset_x = *reinterpret_cast<const volatile std::int32_t*>(base + 0x36u) + origin_x;
    const std::int32_t base_text_y = 3 - *reinterpret_cast<const volatile std::int32_t*>(base + 0x7Fu);
    auto* col_style_flags = *reinterpret_cast<std::uint8_t* const volatile*>(base + 0x77u) + 4;
    std::int32_t col_index = 0;

    do {
        std::int32_t text_y = base_text_y;
        auto* const def = *reinterpret_cast<std::uint8_t* const volatile*>(static_cast<std::uint8_t*>(node) + 0x14u);
        const std::int32_t col_width = *reinterpret_cast<const volatile std::int32_t*>(def);
        const std::int32_t col_x_offset = *reinterpret_cast<const volatile std::int32_t*>(def + 4u);
        std::int32_t rect[4] = {0, 0, col_width - 1, rect_bottom_init};
        const std::int32_t align = *reinterpret_cast<const volatile std::int32_t*>(def + 8u);

        if (align == 0) {
            const std::int32_t left = *reinterpret_cast<const volatile std::int32_t*>(base + 0x08u) + col_x_offset;
            set_column_draw_rectangle_left_006092d0(rect, nullptr, static_cast<std::uint32_t>(left));
            set_layout_draw_rectangle_top_006029d0(rect, nullptr, *reinterpret_cast<const volatile std::uint32_t*>(base + 0x0Cu));
        } else if (align == 1) {
            const std::int32_t left = *reinterpret_cast<const volatile std::int32_t*>(base + 0x08u) - col_width + col_x_offset;
            set_column_draw_rectangle_left_006092d0(rect, nullptr, static_cast<std::uint32_t>(left));
            set_layout_draw_rectangle_top_006029d0(rect, nullptr, *reinterpret_cast<const volatile std::uint32_t*>(base + 0x0Cu));
        } else if (align == 2) {
            const std::int32_t left = *reinterpret_cast<const volatile std::int32_t*>(base + 0x08u) - (col_width / 2) + col_x_offset;
            set_column_draw_rectangle_left_006092d0(rect, nullptr, static_cast<std::uint32_t>(left));
            set_layout_draw_rectangle_top_006029d0(rect, nullptr, *reinterpret_cast<const volatile std::uint32_t*>(base + 0x0Cu));
        }

        const std::int32_t abs_top = child_offset_y + rect[1];
        const std::int32_t abs_left = child_offset_x + rect[0];
        set_column_draw_rectangle_left_006092d0(rect, nullptr, static_cast<std::uint32_t>(abs_left));
        set_layout_draw_rectangle_top_006029d0(rect, nullptr, static_cast<std::uint32_t>(abs_top));

        const std::int32_t rect_width = rect[2] - rect[0] + 1;
        const std::int32_t rect_height = rect[3] - rect[1] + 1;
        const std::int32_t vp_height = static_cast<std::int32_t>(crt_ftol_double(crt_ceil_006c510e(static_cast<double>(rect_height) * scale_y)));
        const std::int32_t vp_width = static_cast<std::int32_t>(crt_ftol_double(crt_ceil_006c510e(static_cast<double>(rect_width) * scale_x)));
        const std::int32_t vp_y = static_cast<std::int32_t>(crt_ftol_double(static_cast<double>(rect[1]) * scale_y));
        const std::int32_t vp_x = static_cast<std::int32_t>(crt_ftol_double(static_cast<double>(rect[0]) * scale_x));
        set_registry_renderer_viewport_005d4380(vp_x, vp_y, vp_width, vp_height);

        auto* cell_cursor = *reinterpret_cast<void* volatile* const volatile*>(def + 0x18u);
        const std::int32_t cell_count = *reinterpret_cast<const volatile std::int32_t*>(def + 0x0Cu);
        auto* const cell_end = cell_cursor + cell_count;
        auto* row_style_cursor = *reinterpret_cast<std::uint8_t* const volatile*>(base + 0x67u);
        const std::int32_t first_row = *reinterpret_cast<const volatile std::int32_t*>(base + 0x7Bu);
        std::int32_t row_index = 0;
        std::int32_t text_x_offset = 0;

        if (first_row > 0) {
            row_index = first_row;
            auto* const row_style_end =
                row_style_cursor + *reinterpret_cast<const volatile std::int32_t*>(base + 0x5Bu) * 8;
            for (std::int32_t skip = first_row; skip != 0; --skip) {
                if (cell_cursor != cell_end) ++cell_cursor;
                if (row_style_cursor != row_style_end) row_style_cursor += 8;
            }
        }

        if (cell_cursor != cell_end) {
            const std::int32_t max_visible =
                (*reinterpret_cast<const volatile std::int32_t*>(base + 0x7Fu) != 0 ? 1 : 0) +
                *reinterpret_cast<const volatile std::int32_t*>(base + 0x83u);
            std::int32_t visible_row = row_index - *reinterpret_cast<const volatile std::int32_t*>(base + 0x7Bu);

            while (visible_row < max_visible) {
                auto* const cell = static_cast<const volatile std::uint32_t*>(*cell_cursor);
                const auto* const text = cell ? reinterpret_cast<const std::uint16_t*>(cell[0]) : nullptr;
                const std::int32_t cell_style = cell ? static_cast<std::int32_t>(cell[1]) : 4;
                auto* const font = *reinterpret_cast<BffResource* const volatile*>(base + 0x97u);

                if (align == 0) {
                    text_x_offset = 0;
                } else if (align == 1) {
                    text_x_offset = col_width - text_width_005fa4d0(font, nullptr, text, 0, 0);
                } else if (align == 2) {
                    text_x_offset = (col_width - text_width_005fa4d0(font, nullptr, text, 0, 0)) / 2;
                }

                std::int32_t color_index = -1;
                auto* const row_style_end =
                    *reinterpret_cast<std::uint8_t* const volatile*>(base + 0x67u) +
                    *reinterpret_cast<const volatile std::int32_t*>(base + 0x5Bu) * 8;
                if (row_style_cursor != row_style_end) {
                    for (std::int32_t k = 0; k < 4; ++k) {
                        if (row_style_cursor[4 + k] != 0u && col_style_flags[k] != 0u) {
                            color_index = k;
                            break;
                        }
                    }
                    if (color_index == -1) {
                        color_index = *reinterpret_cast<const volatile std::int32_t*>(row_style_cursor);
                    }
                    row_style_cursor += 8;
                }

                const std::int32_t sel_mode = *reinterpret_cast<const volatile std::int32_t*>(base + 0x8Bu);
                if (sel_mode == 1 && row_index == *reinterpret_cast<const volatile std::int32_t*>(base + 0x8Fu)) {
                    color_index = 1;
                } else if (sel_mode == 2 &&
                           row_index == *reinterpret_cast<const volatile std::int32_t*>(base + 0x8Fu) &&
                           col_index == *reinterpret_cast<const volatile std::int32_t*>(base + 0x93u)) {
                    color_index = 1;
                } else if (color_index == -1) {
                    color_index = (cell_style >= 0 && cell_style < 4) ? cell_style : 0;
                }

                const auto* const color_str =
                    *reinterpret_cast<const char* const volatile*>(base + 0x9Bu + static_cast<std::uint32_t>(color_index) * 4u);
                auto* const draw_font = *reinterpret_cast<BffResource* const volatile*>(base + 0x97u);
                std::uint32_t parsed_color = 0u;
                parse_layout_color_005fa970(&parsed_color, color_str);
                const std::int32_t font_top = static_cast<std::int32_t>(layout_font_top_006029c0(draw_font, nullptr));
                // draw_bff_text_005fa340's 3rd stack slot holds color and 4th holds the UTF-16 text pointer.
                draw_bff_text_005fa340(
                    draw_font,
                    nullptr,
                    text_x_offset + rect[0],
                    font_top + text_y + rect[1],
                    reinterpret_cast<const std::uint16_t*>(static_cast<std::uintptr_t>(parsed_color)),
                    static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(text)));

                text_y += *reinterpret_cast<const volatile std::int32_t*>(base + 0x87u);
                ++cell_cursor;
                ++row_index;
                ++visible_row;
                if (cell_cursor == cell_end) break;
            }
        }

        node = bff_successor_0045b280(static_cast<ResourceNodeBase*>(node));
        ++col_index;
        col_style_flags += 8;
    } while (node != end_node);
}

} // namespace nr2003::menus
