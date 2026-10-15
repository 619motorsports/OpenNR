#include "ogl_texture_convert.h"

namespace nr::graphics {
namespace {
inline void read_tile_color(PixelSurface* image, std::uint32_t format, std::uint8_t* color, std::uint32_t x, std::uint32_t y, std::uint32_t rgb_offset) {
    if (format == 5) {
        read_ogl_upload_argb4444_10003b00(image, nullptr, color, static_cast<std::int32_t>(x), static_cast<std::int32_t>(y));
        return;
    }
    std::uint8_t blue = 0, green = 0, red = 0, alpha = 255;
    if (format >= 3 && format <= 9) {
        const auto stride = ogl_frame_field<std::uint32_t>(image, 0x0C);
        const auto pixels = ogl_frame_field<std::uintptr_t>(image, 0x10);
        const auto row = pixels + stride * y;
        if (format == 3 || format == 4) {
            const auto pixel = *reinterpret_cast<volatile std::uint16_t*>(row + x * 2u);
            const auto b = static_cast<std::uint8_t>(pixel << 3);
            blue = b | (b >> 5);
            if (format == 3) {
                const auto g = static_cast<std::uint8_t>((pixel >> 3) & 0xFCu);
                const auto r = static_cast<std::uint8_t>((pixel >> 8) & 0xF8u);
                green = g | (g >> 6);
                red = r | (r >> 5);
            } else {
                const auto g = static_cast<std::uint8_t>((pixel >> 2) & 0xF8u);
                const auto r = static_cast<std::uint8_t>((pixel >> 7) & 0xF8u);
                green = g | (g >> 5);
                red = r | (r >> 5);
                alpha = (pixel & 0x8000u) ? 255 : 0;
            }
        } else if (format == 6) {
            red = *reinterpret_cast<volatile std::uint8_t*>(row + rgb_offset);
            green = *reinterpret_cast<volatile std::uint8_t*>(row + rgb_offset + 1u);
            blue = *reinterpret_cast<volatile std::uint8_t*>(row + rgb_offset + 2u);
            auto output = static_cast<volatile std::uint8_t*>(color);
            output[0] = blue;
            output[1] = green;
            output[2] = red;
            output[3] = 255;
            return;
        } else if (format == 7) {
            blue = *reinterpret_cast<volatile std::uint8_t*>(row + x * 4u);
            green = *reinterpret_cast<volatile std::uint8_t*>(row + x * 4u + 1u);
            red = *reinterpret_cast<volatile std::uint8_t*>(row + x * 4u + 2u);
            alpha = *reinterpret_cast<volatile std::uint8_t*>(row + x * 4u + 3u);
        } else if (format == 8) {
            blue = *reinterpret_cast<volatile std::uint8_t*>(row + x);
            green = red = blue;
        } else {
            alpha = *reinterpret_cast<volatile std::uint8_t*>(row + x);
            blue = green = red = 255;
        }
    }
    construct_ogl_upload_color_100039d0(color, nullptr, red, green, blue, alpha);
}
}

// rend_ogl.dll 10035610, 706 bytes. The format reload occurs for every pixel.
void __stdcall tile_ogl_upload_rgba_10035610(PixelSurface* image, void* destination, std::uint32_t columns, std::int32_t rows, std::uint32_t stride) {
    std::uint32_t y = 0;
    if (ogl_frame_field<std::int32_t>(image, 8) < 1) return;
    const auto repeats = static_cast<std::uint32_t>(rows) - 1u;
    auto output = reinterpret_cast<std::uintptr_t>(destination);
    do {
        std::uint32_t x = 0, rgb_offset = 0;
        auto width = ogl_frame_field<std::int32_t>(image, 4);
        if (width > 0) {
            do {
                std::uint8_t color[4];
                const auto format = ogl_frame_field<std::uint32_t>(image, 0);
                read_tile_color(image, format, color, x, y, rgb_offset);
                if (columns) {
                    const auto alpha = static_cast<volatile std::uint8_t*>(color)[3];
                    auto count = columns;
                    do {
                        const auto red = static_cast<volatile std::uint8_t*>(color)[2];
                        *reinterpret_cast<volatile std::uint8_t*>(output++) = red;
                        const auto green = static_cast<volatile std::uint8_t*>(color)[1];
                        *reinterpret_cast<volatile std::uint8_t*>(output++) = green;
                        const auto blue = static_cast<volatile std::uint8_t*>(color)[0];
                        *reinterpret_cast<volatile std::uint8_t*>(output++) = blue;
                        *reinterpret_cast<volatile std::uint8_t*>(output++) = alpha;
                    } while (--count);
                }
                width = ogl_frame_field<std::int32_t>(image, 4);
                ++x;
                rgb_offset += 3u;
            } while (static_cast<std::int32_t>(x) < width);
        }
        if (repeats) {
            auto source = output - stride;
            auto count = repeats;
            do {
                copy_ogl_tile_row(output, source, stride);
                output += stride;
                source += stride;
            } while (--count);
        }
        const auto height = ogl_frame_field<std::int32_t>(image, 8);
        ++y;
        if (static_cast<std::int32_t>(y) >= height) return;
    } while (true);
}

// rend_ogl.dll 10035900, 702 bytes. The format remains captured for one row.
void __stdcall tile_ogl_upload_rgb_10035900(PixelSurface* image, void* destination, std::uint32_t columns, std::int32_t rows, std::uint32_t stride) {
    std::uint32_t y = 0;
    if (ogl_frame_field<std::int32_t>(image, 8) < 1) return;
    const auto repeats = static_cast<std::uint32_t>(rows) - 1u;
    auto output = reinterpret_cast<std::uintptr_t>(destination);
    do {
        std::uint32_t x = 0, rgb_offset = 0;
        auto width = ogl_frame_field<std::int32_t>(image, 4);
        if (width > 0) {
            const auto format = ogl_frame_field<std::uint32_t>(image, 0);
            do {
                std::uint8_t color[4];
                read_tile_color(image, format, color, x, y, rgb_offset);
                if (columns) {
                    const auto green = static_cast<volatile std::uint8_t*>(color)[1];
                    auto count = columns;
                    do {
                        const auto red = static_cast<volatile std::uint8_t*>(color)[2];
                        *reinterpret_cast<volatile std::uint8_t*>(output++) = red;
                        *reinterpret_cast<volatile std::uint8_t*>(output++) = green;
                        const auto blue = static_cast<volatile std::uint8_t*>(color)[0];
                        *reinterpret_cast<volatile std::uint8_t*>(output++) = blue;
                    } while (--count);
                }
                width = ogl_frame_field<std::int32_t>(image, 4);
                ++x;
                rgb_offset += 3u;
            } while (static_cast<std::int32_t>(x) < width);
        }
        if (repeats) {
            auto source = output - stride;
            auto count = repeats;
            do {
                copy_ogl_tile_row(output, source, stride);
                output += stride;
                source += stride;
            } while (--count);
        }
        const auto height = ogl_frame_field<std::int32_t>(image, 8);
        ++y;
        if (static_cast<std::int32_t>(y) >= height) return;
    } while (true);
}

// rend_ogl.dll 10035BF0, 243 bytes. Width and height remain captured throughout this call.
void __stdcall tile_ogl_upload_alpha_10035bf0(PixelSurface* image, void* destination, std::uint32_t columns, std::int32_t rows, std::uint32_t stride) {
    std::uint32_t y = 0;
    const auto height = ogl_frame_field<std::int32_t>(image, 8);
    if (height < 1) return;
    const auto width = ogl_frame_field<std::int32_t>(image, 4);
    const auto repeats = static_cast<std::uint32_t>(rows) - 1u;
    auto output = reinterpret_cast<std::uintptr_t>(destination);
    do {
        if (width > 0) {
            const auto row_stride = ogl_frame_field<std::uint32_t>(image, 0x0C);
            const auto pixels = ogl_frame_field<std::uintptr_t>(image, 0x10);
            const auto source = pixels + row_stride * y;
            std::uint32_t x = 0;
            do {
                const auto value = *reinterpret_cast<volatile std::uint8_t*>(source + x);
                if (columns) {
                    const std::uint32_t repeated = value * 0x01010101u;
                    __asm {
                        MOV EDI, output
                        MOV EAX, repeated
                        MOV ECX, columns
                        SHR ECX, 2
                        REP STOSD
                        MOV ECX, columns
                        AND ECX, 3
                        REP STOSB
                    }
                    output += columns;
                }
                ++x;
            } while (static_cast<std::int32_t>(x) < width);
        }
        if (repeats) {
            auto source = output - stride;
            auto count = repeats;
            do {
                copy_ogl_tile_row(output, source, stride);
                output += stride;
                source += stride;
            } while (--count);
        }
        ++y;
    } while (static_cast<std::int32_t>(y) < height);
}
}
