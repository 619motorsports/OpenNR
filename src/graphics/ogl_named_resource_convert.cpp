#include "ogl_named_resource_pixels.h"

namespace nr::graphics {
namespace {

void read_color(PixelSurface* image, std::uint32_t format, std::uint8_t* color,
    std::uint32_t x, std::uint32_t y, std::uint32_t rgb_offset) {
    if (format == 5) {
        read_ogl_upload_argb4444_10003b00(image, nullptr, color, static_cast<std::int32_t>(x), static_cast<std::int32_t>(y));
        return;
    }
    std::uint8_t red = 0, green = 0, blue = 0, alpha = 255;
    if (format >= 3 && format <= 9) {
        const auto stride = ogl_frame_field<std::uint32_t>(image, 12);
        const auto pixels = ogl_frame_field<std::uintptr_t>(image, 16);
        const auto row = pixels + stride * y;
        if (format == 3 || format == 4) {
            const auto value = *reinterpret_cast<const volatile std::uint16_t*>(row + x * 2u);
            const auto b = static_cast<std::uint8_t>(value << 3);
            blue = b | (b >> 5);
            if (format == 3) {
                const auto r = static_cast<std::uint8_t>((value >> 8) & 0xf8u);
                const auto g = static_cast<std::uint8_t>((value >> 3) & 0xfcu);
                red = r | (r >> 5);
                green = g | (g >> 6);
            } else {
                const auto r = static_cast<std::uint8_t>((value >> 7) & 0xf8u);
                const auto g = static_cast<std::uint8_t>((value >> 2) & 0xf8u);
                red = r | (r >> 5);
                green = g | (g >> 5);
                alpha = (value & 0x8000u) != 0 ? 255 : 0;
            }
        } else if (format == 6) {
            red = *reinterpret_cast<const volatile std::uint8_t*>(row + rgb_offset);
            green = *reinterpret_cast<const volatile std::uint8_t*>(row + rgb_offset + 1u);
            blue = *reinterpret_cast<const volatile std::uint8_t*>(row + rgb_offset + 2u);
            auto* output = reinterpret_cast<volatile std::uint8_t*>(color);
            output[1] = green;
            output[0] = blue;
            output[2] = red;
            output[3] = 255;
            return;
        } else if (format == 7) {
            green = *reinterpret_cast<const volatile std::uint8_t*>(row + x * 4u + 1u);
            blue = *reinterpret_cast<const volatile std::uint8_t*>(row + x * 4u);
            red = *reinterpret_cast<const volatile std::uint8_t*>(row + x * 4u + 2u);
            alpha = *reinterpret_cast<const volatile std::uint8_t*>(row + x * 4u + 3u);
        } else if (format == 8) {
            red = green = blue = *reinterpret_cast<const volatile std::uint8_t*>(row + x);
        } else {
            alpha = *reinterpret_cast<const volatile std::uint8_t*>(row + x);
            red = green = blue = 255;
        }
    }
    construct_ogl_upload_color_100039d0(color, nullptr, red, green, blue, alpha);
}

}

// rend_ogl.dll 1002F380, 882 bytes. The format reload occurs for every pixel.
void __stdcall convert_ogl_named_rgba_1002f380(PixelSurface* image, void* destination,
    std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height,
    std::uint32_t columns, std::int32_t rows, std::uint32_t border) {
    const auto padded = static_cast<std::uint32_t>(static_cast<std::uint8_t>(border) != 0);
    const auto bottom = static_cast<std::int32_t>(static_cast<std::uint32_t>(rows) - padded - static_cast<std::uint32_t>(height));
    const auto left = padded * 4u;
    const auto right = (columns - padded - static_cast<std::uint32_t>(width)) * 4u;
    const auto stride = columns * 4u;
    auto output = reinterpret_cast<std::uintptr_t>(destination);
    if (padded != 0) {
        fill_ogl_named_pixels(output, stride, 0);
        output += stride;
    }
    auto row = static_cast<std::uint32_t>(y);
    const auto end_y = row + static_cast<std::uint32_t>(height);
    if (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(end_y)) {
        const auto end_x = static_cast<std::uint32_t>(x) + static_cast<std::uint32_t>(width);
        auto* source_image = *reinterpret_cast<PixelSurface* volatile*>(&image);
        do {
            if (left != 0) {
                fill_ogl_named_pixels(output, left, 0);
                output += left;
            }
            auto column = static_cast<std::uint32_t>(x);
            if (static_cast<std::int32_t>(column) < static_cast<std::int32_t>(end_x)) {
                auto rgb_offset = column * 3u;
                do {
                    std::uint8_t color[4];
                    const auto format = ogl_frame_field<std::uint32_t>(source_image, 0);
                    read_color(source_image, format, color, column, row, rgb_offset);
                    const auto red = *reinterpret_cast<volatile std::uint8_t*>(color + 2);
                    const auto green = *reinterpret_cast<volatile std::uint8_t*>(color + 1);
                    const auto blue = *reinterpret_cast<volatile std::uint8_t*>(color);
                    *reinterpret_cast<volatile std::uint8_t*>(output) = red;
                    const auto alpha = *reinterpret_cast<volatile std::uint8_t*>(color + 3);
                    *reinterpret_cast<volatile std::uint8_t*>(output + 1u) = green;
                    *reinterpret_cast<volatile std::uint8_t*>(output + 2u) = blue;
                    *reinterpret_cast<volatile std::uint8_t*>(output + 3u) = alpha;
                    output += 4u;
                    ++column;
                    rgb_offset += 3u;
                } while (static_cast<std::int32_t>(column) < static_cast<std::int32_t>(end_x));
            }
            if (right != 0) {
                fill_ogl_named_pixels(output, right, 0);
                output += right;
            }
            ++row;
        } while (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(end_y));
    }
    auto remaining = bottom;
    while (remaining > 0) {
        fill_ogl_named_pixels(output, stride, 0);
        output += stride;
        --remaining;
    }
}

// rend_ogl.dll 1002F720, 912 bytes. The format remains captured for one row.
void __stdcall convert_ogl_named_rgb_1002f720(PixelSurface* image, void* destination,
    std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height,
    std::uint32_t columns, std::int32_t rows, std::uint32_t border) {
    const auto padded = static_cast<std::uint32_t>(static_cast<std::uint8_t>(border) != 0);
    const auto bottom = static_cast<std::int32_t>(static_cast<std::uint32_t>(rows) - padded - static_cast<std::uint32_t>(height));
    const auto left = padded * 3u;
    const auto right = (columns - padded - static_cast<std::uint32_t>(width)) * 3u;
    const auto stride = columns * 3u;
    auto output = reinterpret_cast<std::uintptr_t>(destination);
    if (padded != 0) {
        fill_ogl_named_pixels(output, stride, 0);
        output += stride;
    }
    auto row = static_cast<std::uint32_t>(y);
    const auto end_y = row + static_cast<std::uint32_t>(height);
    if (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(end_y)) {
        const auto end_x = static_cast<std::uint32_t>(x) + static_cast<std::uint32_t>(width);
        auto* source_image = *reinterpret_cast<PixelSurface* volatile*>(&image);
        do {
            if (left != 0) {
                fill_ogl_named_pixels(output, left, 0);
                output += left;
            }
            auto column = static_cast<std::uint32_t>(x);
            if (static_cast<std::int32_t>(column) < static_cast<std::int32_t>(end_x)) {
                const auto format = ogl_frame_field<std::uint32_t>(source_image, 0);
                auto rgb_offset = column * 3u;
                do {
                    std::uint8_t color[4];
                    read_color(source_image, format, color, column, row, rgb_offset);
                    const auto red = *reinterpret_cast<volatile std::uint8_t*>(color + 2);
                    const auto green = *reinterpret_cast<volatile std::uint8_t*>(color + 1);
                    const auto blue = *reinterpret_cast<volatile std::uint8_t*>(color);
                    *reinterpret_cast<volatile std::uint8_t*>(output) = red;
                    rgb_offset += 3u;
                    *reinterpret_cast<volatile std::uint8_t*>(output + 1u) = green;
                    *reinterpret_cast<volatile std::uint8_t*>(output + 2u) = blue;
                    output += 3u;
                    ++column;
                } while (static_cast<std::int32_t>(column) < static_cast<std::int32_t>(end_x));
            }
            if (right != 0) {
                fill_ogl_named_pixels(output, right, 0);
                output += right;
            }
            ++row;
        } while (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(end_y));
    }
    auto remaining = bottom;
    while (remaining > 0) {
        fill_ogl_named_pixels(output, stride, 0);
        output += stride;
        --remaining;
    }
}

// rend_ogl.dll 1002FAE0, 290 bytes. Capture the source row only after the left padding.
void __stdcall convert_ogl_named_alpha_1002fae0(PixelSurface* image, void* destination,
    std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height,
    std::uint32_t columns, std::int32_t rows, std::uint32_t border) {
    const auto padded = static_cast<std::uint32_t>(static_cast<std::uint8_t>(border) != 0);
    const auto bottom = static_cast<std::int32_t>(static_cast<std::uint32_t>(rows) - padded - static_cast<std::uint32_t>(height));
    const auto right = columns - padded - static_cast<std::uint32_t>(width);
    auto output = reinterpret_cast<std::uintptr_t>(destination);
    if (padded != 0) {
        fill_ogl_named_pixels(output, columns, 0);
        output += columns;
    }
    auto row = static_cast<std::uint32_t>(y);
    const auto end_y = row + static_cast<std::uint32_t>(height);
    if (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(end_y)) {
        const auto end_x = static_cast<std::uint32_t>(x) + static_cast<std::uint32_t>(width);
        do {
            if (padded != 0) {
                fill_ogl_named_pixels(output, padded, 0);
                output += padded;
            }
            auto column = static_cast<std::uint32_t>(x);
            if (static_cast<std::int32_t>(column) < static_cast<std::int32_t>(end_x)) {
                auto* source_image = *reinterpret_cast<PixelSurface* volatile*>(&image);
                const auto stride = ogl_frame_field<std::uint32_t>(source_image, 12);
                const auto pixels = ogl_frame_field<std::uintptr_t>(source_image, 16);
                const auto source = pixels + stride * row;
                do {
                    const auto value = *reinterpret_cast<const volatile std::uint8_t*>(source + column);
                    *reinterpret_cast<volatile std::uint8_t*>(output) = value;
                    ++output;
                    ++column;
                } while (static_cast<std::int32_t>(column) < static_cast<std::int32_t>(end_x));
            }
            if (right != 0) {
                fill_ogl_named_pixels(output, right, 0);
                output += right;
            }
            ++row;
        } while (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(end_y));
    }
    auto remaining = bottom;
    while (remaining > 0) {
        fill_ogl_named_pixels(output, columns, 0);
        output += columns;
        --remaining;
    }
}

}
