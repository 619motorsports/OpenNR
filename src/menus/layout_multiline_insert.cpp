#include "layout_multiline.h"
#include "bff_metrics.h"
#include "../graphics/main_bitmap.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FD1F0..005FD212.
std::uint32_t __fastcall append_multiline_text_005fd1f0(
    void* sprite,
    void*,
    std::uint16_t* text) {
    std::uint32_t color_word = 0;
    reinterpret_cast<BitmapColorView*>(&color_word)->copy_bitmap_color_00446e70(
        static_cast<std::uint8_t*>(sprite) + 0x73);
    return insert_multiline_text_005fd220(
        sprite, nullptr, text, color_word, field<std::uint32_t>(sprite, 0x77));
}

// NR2003.exe 005FD220..005FD46B.
std::uint32_t __fastcall insert_multiline_text_005fd220(
    void* sprite,
    void*,
    std::uint16_t* text,
    std::uint32_t color,
    std::uint32_t mode) {
    auto* font = field<BffResource*>(sprite, 0x6F);
    if (font == nullptr) {
        return 0;
    }

    std::uint16_t fallback[2] = { 0x20, 0 };
    if (text == nullptr) {
        std::uint32_t color_word = 0;
        reinterpret_cast<BitmapColorView*>(&color_word)->copy_bitmap_color_00446e70(&color);
        return insert_multiline_text_005fd220(sprite, nullptr, fallback, color_word, mode);
    }

    const std::uint32_t initial_current = field<std::uint32_t>(sprite, 0x57);
    const std::uint32_t initial_last = field<std::uint32_t>(sprite, 0x63);
    const bool not_pinned = (initial_last != initial_current);
    bool done = false;
    if (!not_pinned) {
        field<std::uint32_t>(sprite, 0x5F) = initial_current;
    }

    for (;;) {
        std::uint32_t delimiter = 0x20;
        std::uint16_t* cut = nullptr;
        font = field<BffResource*>(sprite, 0x6F);
        const std::int32_t width = text_width_005fa4d0(font, nullptr, text, 0, 0);
        const std::uint32_t right = field<std::uint32_t>(sprite, 0x10);
        const std::uint32_t left = field<std::uint32_t>(sprite, 8);
        if (width > static_cast<std::int32_t>(right - left + 1u)) {
            cut = split_multiline_text_005fcde0(
                sprite,
                nullptr,
                text,
                reinterpret_cast<std::uint16_t*>(&delimiter),
                static_cast<std::int32_t>(field<std::uint32_t>(sprite, 0x10) - left + 1u));
        } else {
            done = true;
        }

        const std::uint32_t length = layout_text_length_005fa9d0(text);
        void* text_buffer = nullptr;
        if (!mem_allocate_005cfce4(&text_buffer, length * 2u + 2u) || text_buffer == nullptr) {
            break;
        }

        copy_layout_text_005fa9f0(static_cast<std::uint16_t*>(text_buffer), text);

        void* node = nullptr;
        if (!mem_allocate_005cfce4(&node, 0x0Cu) || node == nullptr) {
            mem_free_005cfccc(text_buffer);
            break;
        }

        std::uint32_t copied_color = 0;
        reinterpret_cast<BitmapColorView*>(&copied_color)->copy_bitmap_color_00446e70(&color);
        const auto* const color_bytes = reinterpret_cast<const std::uint8_t*>(&copied_color);

        field<void*>(node, 0) = text_buffer;
        field<std::uint8_t>(node, 4) = color_bytes[0];
        field<std::uint8_t>(node, 5) = color_bytes[1];
        field<std::uint8_t>(node, 6) = color_bytes[2];
        field<std::uint8_t>(node, 7) = color_bytes[3];
        field<std::uint32_t>(node, 8) = mode;

        const std::uint32_t count = field<std::uint32_t>(sprite, 0x47);
        const std::uint32_t capacity = field<std::uint32_t>(sprite, 0x4B);
        std::uint32_t has_space = 1;
        if (static_cast<std::int32_t>(count) >= static_cast<std::int32_t>(capacity)) {
            void* grown = nullptr;
            const std::uint32_t new_capacity = field<std::uint32_t>(sprite, 0x4F) + capacity;
            has_space = mem_allocate_005cfce4(&grown, new_capacity * 4u);
            if (has_space != 0) {
                field<std::uint32_t>(sprite, 0x4B) = new_capacity;
                auto* const old_rows = field<std::uint32_t*>(sprite, 0x53);
                auto* const new_rows = static_cast<std::uint32_t*>(grown);
                for (std::uint32_t index = 0;
                     static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count);
                     ++index) {
                    if (new_rows + index != nullptr) {
                        new_rows[index] = old_rows[index];
                    }
                }
                if (old_rows != nullptr) {
                    mem_free_005cfccc(old_rows);
                }
                field<void*>(sprite, 0x53) = grown;
            }
        }

        if (has_space != 0) {
            auto** const rows = field<void**>(sprite, 0x53);
            if (rows + count != nullptr) {
                rows[count] = node;
            }
            field<std::uint32_t>(sprite, 0x47) = count + 1u;
        }

        // A failed growth still advances the native logical row counters.
        const std::uint32_t next_current = field<std::uint32_t>(sprite, 0x57) + 1u;
        const std::uint32_t last = field<std::uint32_t>(sprite, 0x5B);
        field<std::uint32_t>(sprite, 0x57) = next_current;
        if (next_current == last) {
            if (not_pinned && field<std::uint32_t>(sprite, 0x5F) == last) {
                field<std::uint32_t>(sprite, 0x5B) = last + 1u;
                field<std::uint32_t>(sprite, 0x63) = field<std::uint32_t>(sprite, 0x63) + 1u;
            } else {
                field<std::uint32_t>(sprite, 0x5B) = last + 1u;
            }
        }

        if (cut != nullptr) {
            text = restore_multiline_break_005fce60(sprite, nullptr, cut, delimiter);
            if (*text == 0) {
                done = true;
            }
        }

        field<std::uint32_t>(sprite, 0x67) = field<std::uint32_t>(sprite, 0x67) + 1u;
        if (done) {
            break;
        }
    }

    if (!not_pinned) {
        field<std::uint32_t>(sprite, 0x63) = field<std::uint32_t>(sprite, 0x57);
    }
    return normalize_multiline_scroll_005fcca0(sprite, nullptr);
}
}
