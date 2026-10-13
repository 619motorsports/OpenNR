#include "pixels.h"

#include <cstring>

namespace nr::graphics {

// rend_ogl.dll 0x10011990. See docs/graphics.md.
std::uint8_t* PixelSurface::read_color(std::uint8_t* output, std::int32_t x, std::int32_t y) const {
    const auto row = reinterpret_cast<std::uintptr_t>(pixels) + stride * static_cast<std::uint32_t>(y);
    const auto column = static_cast<std::uint32_t>(x);
    switch (format) {
    case 3:
        return read_rgb565(output, x, y);
    case 4:
    case 5: {
        std::uint16_t pixel;
        std::memcpy(&pixel, reinterpret_cast<const void*>(row + column * 2), sizeof(pixel));
        if (format == 4) {
            const auto blue = pixel & 31;
            const auto green = (pixel >> 5) & 31;
            const auto red = (pixel >> 10) & 31;
            output[0] = static_cast<std::uint8_t>((blue << 3) | (blue >> 2));
            output[1] = static_cast<std::uint8_t>((green << 3) | (green >> 2));
            output[2] = static_cast<std::uint8_t>((red << 3) | (red >> 2));
            output[3] = (pixel & 0x8000) ? 255 : 0;
        } else {
            output[0] = static_cast<std::uint8_t>((pixel & 15) * 17);
            output[1] = static_cast<std::uint8_t>(((pixel >> 4) & 15) * 17);
            output[2] = static_cast<std::uint8_t>(((pixel >> 8) & 15) * 17);
            output[3] = static_cast<std::uint8_t>((pixel >> 12) * 17);
        }
        return output;
    }
    case 6: {
        const auto pixel = reinterpret_cast<const std::uint8_t*>(row + column * 3);
        output[3] = 255;
        const auto red = pixel[0];
        output[0] = pixel[2];
        output[2] = red;
        output[1] = pixel[1];
        return output;
    }
    case 7: {
        const auto pixel = reinterpret_cast<const std::uint8_t*>(row + column * 4);
        const auto green = pixel[1];
        const auto red = pixel[2];
        const auto alpha = pixel[3];
        output[0] = pixel[0];
        output[1] = green;
        output[2] = red;
        output[3] = alpha;
        return output;
    }
    case 8: {
        const auto intensity = *reinterpret_cast<const std::uint8_t*>(row + column);
        output[0] = intensity;
        output[1] = intensity;
        output[2] = intensity;
        output[3] = 255;
        return output;
    }
    case 9: {
        const auto alpha = *reinterpret_cast<const std::uint8_t*>(row + column);
        output[0] = 255;
        output[1] = 255;
        output[2] = 255;
        output[3] = alpha;
        return output;
    }
    default:
        output[0] = 0;
        output[1] = 0;
        output[2] = 0;
        output[3] = 255;
        return output;
    }
}

// rend_ogl.dll 0x10003bc0. See docs/graphics.md.
void PixelSurface::write_color(std::uint32_t color, std::int32_t x, std::int32_t y) {
    const auto row = reinterpret_cast<std::uintptr_t>(pixels) + stride * static_cast<std::uint32_t>(y);
    const auto column = static_cast<std::uint32_t>(x);
    switch (format) {
    case 3:
        write_rgb565(color, x, y);
        return;
    case 4:
    case 5: {
        const auto packed = format == 4
            ? ((color >> 16) & 0x8000) | ((color >> 9) & 0x7c00) | ((color >> 6) & 0x03e0) | ((color >> 3) & 0x001f)
            : ((color >> 16) & 0xf000) | ((color >> 12) & 0x0f00) | ((color >> 8) & 0x00f0) | ((color >> 4) & 0x000f);
        const auto pixel = static_cast<std::uint16_t>(packed);
        std::memcpy(reinterpret_cast<void*>(row + column * 2), &pixel, sizeof(pixel));
        return;
    }
    case 6: {
        const auto pixel = reinterpret_cast<std::uint8_t*>(row + column * 3);
        pixel[0] = static_cast<std::uint8_t>(color >> 16);
        pixel[1] = static_cast<std::uint8_t>(color >> 8);
        pixel[2] = static_cast<std::uint8_t>(color);
        return;
    }
    case 7: {
        const auto pixel = reinterpret_cast<std::uint8_t*>(row + column * 4);
        pixel[0] = static_cast<std::uint8_t>(color);
        pixel[1] = static_cast<std::uint8_t>(color >> 8);
        pixel[2] = static_cast<std::uint8_t>(color >> 16);
        pixel[3] = static_cast<std::uint8_t>(color >> 24);
        return;
    }
    case 8:
        *reinterpret_cast<std::uint8_t*>(row + column) = static_cast<std::uint8_t>(color >> 16);
        return;
    case 9:
        *reinterpret_cast<std::uint8_t*>(row + column) = static_cast<std::uint8_t>(color >> 24);
        return;
    default:
        return;
    }
}

// rend_ogl.dll 0x10003a30. See docs/graphics.md.
std::uint8_t* PixelSurface::read_rgb565(std::uint8_t* output, std::int32_t x, std::int32_t y) const {
    const auto offset = stride * static_cast<std::uint32_t>(y) + static_cast<std::uint32_t>(x) * 2;
    const auto address = reinterpret_cast<std::uintptr_t>(pixels) + offset;
    std::uint16_t pixel;
    std::memcpy(&pixel, reinterpret_cast<const void*>(address), sizeof(pixel));
    const auto blue = pixel & 31;
    const auto green = (pixel >> 5) & 63;
    const auto red = pixel >> 11;
    output[0] = static_cast<std::uint8_t>((blue << 3) | (blue >> 2));
    output[1] = static_cast<std::uint8_t>((green << 2) | (green >> 4));
    output[2] = static_cast<std::uint8_t>((red << 3) | (red >> 2));
    output[3] = 255;
    return output;
}

// rend_ogl.dll 0x10003e10. See docs/graphics.md.
void PixelSurface::write_rgb565(std::uint32_t color, std::int32_t x, std::int32_t y) {
    const auto pixel = static_cast<std::uint16_t>(((color >> 8) & 0xf800) | ((color >> 5) & 0x07e0) | ((color >> 3) & 0x001f));
    const auto offset = stride * static_cast<std::uint32_t>(y) + static_cast<std::uint32_t>(x) * 2;
    const auto address = reinterpret_cast<std::uintptr_t>(pixels) + offset;
    std::memcpy(reinterpret_cast<void*>(address), &pixel, sizeof(pixel));
}

}
