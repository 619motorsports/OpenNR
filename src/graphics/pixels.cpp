#include "pixels.h"

#include <cstring>

namespace nr::graphics {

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
