#include "layout_multiline_interaction.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FD600..005FD67C.
std::uint32_t* __fastcall multiline_content_rectangle_005fd600(
    void* control,
    void*,
    std::uint32_t* output) {
    using GetRectFn = void (__fastcall*)(void*, void*, std::uint32_t*);

    std::uint32_t scratch[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
    auto* const vtable = *static_cast<void* const* const*>(control);
    reinterpret_cast<GetRectFn>(vtable[0x64 / 4])(control, nullptr, scratch);

    void* const child = field<void*>(field<void*>(control, 0x1B2), 0);
    if (child != nullptr) {
        const std::uint32_t* const measured =
            measure_multiline_text_005fd6c0(child, nullptr, scratch + 4);
        output[0] = measured[0];
        output[1] = measured[1];
        output[2] = measured[2];
        output[3] = measured[3];
    } else {
        output[0] = scratch[0];
        output[1] = scratch[1];
        output[2] = scratch[2];
        output[3] = scratch[3];
    }
    return output;
}

// NR2003.exe 005FD6A0..005FD6BD. Established draw callers ignore residual EAX.
void __fastcall draw_multiline_child_005fd6a0(
    void* control,
    void*,
    std::uint32_t x,
    std::uint32_t y) {
    using DrawFn = void (__fastcall*)(void*, void*, std::uint32_t, std::uint32_t);

    void* const child = field<void*>(field<void*>(control, 0x1B2), 0);
    if (child != nullptr) {
        auto* const vtable = *static_cast<void* const* const*>(child);
        reinterpret_cast<DrawFn>(vtable[0x54 / 4])(child, nullptr, x, y);
    }
}

// NR2003.exe 005FD6C0..005FD80D.
std::uint32_t* __fastcall measure_multiline_text_005fd6c0(
    void* sprite,
    void*,
    std::uint32_t* output) {
    auto* const font = field<BffResource*>(sprite, 0x6F);
    std::uint32_t left = field<std::uint32_t>(sprite, 8);
    std::uint32_t top = field<std::uint32_t>(sprite, 12);
    std::uint32_t right = field<std::uint32_t>(sprite, 16);
    std::uint32_t bottom = field<std::uint32_t>(sprite, 20);

    if (font != nullptr) {
        bottom = field<std::uint32_t>(font, 12);
        const std::uint32_t pitch =
            field<std::uint32_t>(font, 16) + bottom + field<std::uint32_t>(sprite, 0x7B) + 1u;
        auto** rows = field<void**>(sprite, 0x53);
        const std::uint32_t first = field<std::uint32_t>(sprite, 0x5F);
        if (static_cast<std::int32_t>(first) > 0) {
            rows += first;
        }
        std::uint32_t remaining = field<std::uint32_t>(sprite, 0x63);
        std::uint32_t maximum = 0;
        if (first != remaining) {
            remaining -= first;
            bottom += remaining * pitch;
            do {
                void* const node = *rows;
                const auto* const text = field<const std::uint16_t*>(node, 0);
                const auto width = static_cast<std::uint32_t>(
                    text_width_005fa4d0(font, nullptr, text, 0, 0));
                if (static_cast<std::int32_t>(width) > static_cast<std::int32_t>(maximum)) {
                    maximum = width;
                }
                ++rows;
                remaining -= 1u;
            } while (remaining != 0);
        }

        if (static_cast<std::int32_t>(bottom) > static_cast<std::int32_t>(pitch)) {
            bottom -= pitch;
        } else {
            bottom = 0;
        }

        const std::uint32_t mode = field<std::uint32_t>(sprite, 0x77);
        if (mode == 0) {
            left = field<std::uint32_t>(sprite, 8);
            right = left + maximum;
        } else if (mode == 1) {
            left = field<std::uint32_t>(sprite, 8);
            const std::uint32_t sprite_right = field<std::uint32_t>(sprite, 16);
            const std::uint32_t width = sprite_right - left - maximum;
            right = sprite_right + 1u;
            left = width + left + 1u;
        } else if (mode == 2) {
            const std::uint32_t sprite_left = field<std::uint32_t>(sprite, 8);
            const std::uint32_t sprite_right = field<std::uint32_t>(sprite, 16);
            const auto half = static_cast<std::uint32_t>(static_cast<std::int32_t>(maximum) / 2);
            const std::uint32_t width = sprite_right - sprite_left + 1u;
            const auto half_width =
                static_cast<std::uint32_t>(static_cast<std::int32_t>(width) / 2);
            left = half_width - half + sprite_left;
            right = half_width + half + sprite_left;
        } else {
            left = field<std::uint32_t>(sprite, 8);
            top = field<std::uint32_t>(sprite, 12);
            right = field<std::uint32_t>(sprite, 16);
            bottom = field<std::uint32_t>(sprite, 20);
        }

        if (mode <= 2u) {
            top = field<std::uint32_t>(sprite, 12);
            bottom += top;
        }
    }

    output[0] = left;
    output[1] = top;
    output[2] = right;
    output[3] = bottom;
    return output;
}

// NR2003.exe 005FDA40..005FDAA2.
std::uint32_t __fastcall offset_multiline_control_005fda40(
    void* control,
    void*,
    std::uint32_t dx,
    std::uint32_t dy) {
    using GetRectFn = void (__fastcall*)(void*, void*, std::uint32_t*);

    std::uint32_t scratch[6] = { 0, 0, 0, 0, 0, 0 };
    auto* const vtable = *static_cast<void* const* const*>(control);
    reinterpret_cast<GetRectFn>(vtable[0x64 / 4])(control, nullptr, scratch + 2);

    scratch[0] = dx + scratch[2];
    scratch[1] = dy + scratch[3];
    return move_layout_resource_00609fb0(control, nullptr, scratch);
}

// NR2003.exe 00609EB0..00609F26.
std::uint32_t* __fastcall layout_control_rectangle_00609eb0(
    void* control,
    void*,
    std::uint32_t* output) {
    void* const identity = field<void*>(control, 0x12);
    if (identity != nullptr) {
        output[0] = field<std::uint32_t>(identity, 8);
        output[1] = field<std::uint32_t>(identity, 12);
        output[2] = field<std::uint32_t>(identity, 16);
        output[3] = field<std::uint32_t>(identity, 20);
    } else {
        const std::uint32_t left = field<std::uint32_t>(control, 0x1A1);
        const std::uint32_t top = field<std::uint32_t>(control, 0x1A5);
        void* const record = field<void*>(control, 0xE);
        const std::uint32_t width = field<std::uint32_t>(record, 0x10C);
        const std::uint32_t height = field<std::uint32_t>(record, 0x110);
        output[0] = left;
        output[1] = top;
        output[2] = left + width - 1u;
        output[3] = top + height - 1u;
    }
    return output;
}
}
