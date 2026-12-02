#include "ogl_texture_dimensions.h"
#include "ogl_texture_budget.h"
#include "ogl_framebuffer.h"
#include <GL/gl.h>
#include "ogl_texture_create.h"
#include "ogl_texture_upload.h"
#include "ogl_texture_convert.h"
#include "ogl_texture_pressure.h"
#include "ogl_texture_refresh.h"
#include "ogl_texture_residency.h"
#include "ogl_named_resource_destroy.h"
#include "ogl_startup_fallback.h"
#include <intrin.h>
#include "ogl_texture_interface.h"
#include "ogl_texture_runtime.h"
#include <Windows.h>

namespace nr::graphics {
namespace {
inline void write_block_color(PixelSurface* image, const std::uint8_t* color, std::uint32_t x, std::uint32_t y) {
    const auto format = ogl_frame_field<std::uint32_t>(image, 0);
    if (format < 3 || format > 9) return;
    std::uint8_t scratch[4];
    copy_ogl_upload_color_10003ba0(scratch, nullptr, color);
    const auto stride = ogl_frame_field<std::uint32_t>(image, 0x0C);
    const auto pixels = ogl_frame_field<std::uintptr_t>(image, 0x10);
    const auto row = pixels + stride * y;
    if (format == 3 || format == 4 || format == 5) {
        const auto blue = scratch[0], green = scratch[1], red = scratch[2], alpha = scratch[3];
        std::uint16_t packed;
        if (format == 3) packed = static_cast<std::uint16_t>(((red & 0xF8u) << 8) | ((green & 0xFCu) << 3) | (blue >> 3));
        else if (format == 4) packed = static_cast<std::uint16_t>(((alpha & 0x80u) << 8) | ((red & 0xF8u) << 7) | ((green & 0xF8u) << 2) | (blue >> 3));
        else packed = static_cast<std::uint16_t>(((alpha & 0xF0u) << 8) | ((red & 0xF0u) << 4) | (green & 0xF0u) | (blue >> 4));
        *reinterpret_cast<volatile std::uint16_t*>(row + x * 2u) = packed;
    } else if (format == 6) {
        *reinterpret_cast<volatile std::uint8_t*>(row + x * 3u) = scratch[2];
        *reinterpret_cast<volatile std::uint8_t*>(row + x * 3u + 1u) = scratch[1];
        *reinterpret_cast<volatile std::uint8_t*>(row + x * 3u + 2u) = scratch[0];
    } else if (format == 7) {
        *reinterpret_cast<volatile std::uint8_t*>(row + x * 4u) = scratch[0];
        *reinterpret_cast<volatile std::uint8_t*>(row + x * 4u + 1u) = scratch[1];
        *reinterpret_cast<volatile std::uint8_t*>(row + x * 4u + 2u) = scratch[2];
        *reinterpret_cast<volatile std::uint8_t*>(row + x * 4u + 3u) = scratch[3];
    } else *reinterpret_cast<volatile std::uint8_t*>(row + x) = scratch[format == 8 ? 2 : 3];
}
}

// rend_ogl.dll 10008EA0, 1,151 bytes.
void __cdecl decode_ogl_upload_block_10008ea0(const void* encoded, PixelSurface* image, std::int32_t x, std::int32_t y) {
    auto input = const_cast<void*>(encoded);
    const auto first = ogl_frame_field<std::uint16_t>(input, 0);
    const auto second = ogl_frame_field<std::uint16_t>(input, 2);
    const auto high = ogl_frame_field<std::uint16_t>(input, 6);
    const auto low = ogl_frame_field<std::uint16_t>(input, 4);
    std::uint32_t selectors = static_cast<std::uint32_t>(high) << 16 | low;
    std::uint8_t palette[4][4];
    palette[0][0] = static_cast<std::uint8_t>(first << 3);
    palette[0][1] = static_cast<std::uint8_t>((first >> 5) << 2);
    palette[0][2] = static_cast<std::uint8_t>((first >> 11) << 3);
    palette[0][3] = 255;
    palette[1][0] = static_cast<std::uint8_t>(second << 3);
    palette[1][1] = static_cast<std::uint8_t>((second >> 5) << 2);
    palette[1][2] = static_cast<std::uint8_t>((second >> 11) << 3);
    palette[1][3] = 255;
    if (first > second) {
        for (std::uint32_t channel = 0; channel != 3; ++channel) {
            palette[2][channel] = static_cast<std::uint8_t>((2u * palette[0][channel] + palette[1][channel]) * 0x5556u >> 16);
            palette[3][channel] = static_cast<std::uint8_t>((palette[0][channel] + 2u * palette[1][channel]) * 0x5556u >> 16);
        }
        palette[2][3] = palette[3][3] = 255;
    } else {
        for (std::uint32_t channel = 0; channel != 3; ++channel) {
            palette[2][channel] = static_cast<std::uint8_t>((palette[0][channel] + palette[1][channel]) >> 1);
            palette[3][channel] = 0;
        }
        palette[2][3] = 255;
        palette[3][3] = 0;
    }
    auto row = static_cast<std::uint32_t>(y);
    for (std::uint32_t remaining_rows = 4; remaining_rows; --remaining_rows, ++row) {
        if (static_cast<std::int32_t>(row) >= ogl_frame_field<std::int32_t>(image, 8)) {
            selectors >>= 8;
            continue;
        }
        auto column = static_cast<std::uint32_t>(x);
        for (std::uint32_t remaining_columns = 4; remaining_columns; --remaining_columns, ++column) {
            const auto index = selectors & 3u;
            selectors >>= 2;
            if (static_cast<std::int32_t>(column) < ogl_frame_field<std::int32_t>(image, 4)) {
                std::uint8_t color[4];
                copy_ogl_upload_color_10003ba0(color, nullptr, palette[index]);
                write_block_color(image, color, column, row);
            }
        }
    }
}

// rend_ogl.dll 10009340, 1,169 bytes. Alpha nibbles shift left without bit replication.
void __cdecl decode_ogl_upload_alpha_block_10009340(const void* encoded, PixelSurface* image, std::int32_t x, std::int32_t y) {
    auto input = const_cast<void*>(encoded);
    const auto first = ogl_frame_field<std::uint16_t>(input, 8);
    const auto second = ogl_frame_field<std::uint16_t>(input, 10);
    const auto high = ogl_frame_field<std::uint16_t>(input, 14);
    const auto low = ogl_frame_field<std::uint16_t>(input, 12);
    std::uint32_t selectors = static_cast<std::uint32_t>(high) << 16 | low;
    std::uint8_t palette[4][4];
    palette[0][0] = static_cast<std::uint8_t>(first << 3);
    palette[0][1] = static_cast<std::uint8_t>((first >> 5) << 2);
    palette[0][2] = static_cast<std::uint8_t>((first >> 11) << 3);
    palette[0][3] = 255;
    palette[1][0] = static_cast<std::uint8_t>(second << 3);
    palette[1][1] = static_cast<std::uint8_t>((second >> 5) << 2);
    palette[1][2] = static_cast<std::uint8_t>((second >> 11) << 3);
    palette[1][3] = 255;
    for (std::uint32_t channel = 0; channel != 3; ++channel) {
        palette[2][channel] = static_cast<std::uint8_t>((2u * palette[0][channel] + palette[1][channel]) * 0x5556u >> 16);
        palette[3][channel] = static_cast<std::uint8_t>((palette[0][channel] + 2u * palette[1][channel]) * 0x5556u >> 16);
    }
    palette[2][3] = palette[3][3] = 255;
    auto row = static_cast<std::uint32_t>(y);
    for (std::uint32_t block_row = 0; block_row != 4; ++block_row, ++row) {
        auto alpha = ogl_frame_field<std::uint16_t>(input, block_row * 2u);
        if (static_cast<std::int32_t>(row) >= ogl_frame_field<std::int32_t>(image, 8)) return;
        auto column = static_cast<std::uint32_t>(x);
        for (std::uint32_t remaining_columns = 4; remaining_columns; --remaining_columns, ++column) {
            const auto opacity = static_cast<std::uint8_t>(alpha << 4);
            alpha >>= 4;
            const auto index = selectors & 3u;
            selectors >>= 2;
            if (static_cast<std::int32_t>(column) < ogl_frame_field<std::int32_t>(image, 4)) {
                std::uint8_t selected[4];
                selected[0] = palette[index][0];
                selected[1] = palette[index][1];
                selected[2] = palette[index][2];
                selected[3] = opacity;
                std::uint8_t color[4];
                copy_ogl_upload_color_10003ba0(color, nullptr, selected);
                write_block_color(image, color, column, row);
            }
        }
    }
}
}

