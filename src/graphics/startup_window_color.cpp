#include "startup_window.h"

namespace nr2003::graphics {

// Main 00465B80: store the low bytes in B, G, R, A order.
std::uint8_t* __fastcall construct_startup_color_00465b80(
    std::uint8_t* output, void*, std::uint32_t red, std::uint32_t green, std::uint32_t blue, std::uint32_t alpha) {
    output[0] = static_cast<std::uint8_t>(blue);
    output[1] = static_cast<std::uint8_t>(green);
    output[2] = static_cast<std::uint8_t>(red);
    output[3] = static_cast<std::uint8_t>(alpha);
    return output;
}

// Main 004E8D70: duplicate each packed nibble.
std::uint8_t* __fastcall read_startup_argb4444_004e8d70(
    const nr::graphics::PixelSurface* surface, void*, std::uint8_t* output, std::int32_t x, std::int32_t y) {
    const auto offset = surface->stride * static_cast<std::uint32_t>(y) + static_cast<std::uint32_t>(x) * 2;
    const auto* pixel = surface->pixels + static_cast<std::int32_t>(offset);
    const auto packed = static_cast<unsigned>(pixel[0]) | (static_cast<unsigned>(pixel[1]) << 8);
    output[0] = static_cast<std::uint8_t>((packed & 15) * 17);
    output[1] = static_cast<std::uint8_t>(((packed >> 4) & 15) * 17);
    output[2] = static_cast<std::uint8_t>(((packed >> 8) & 15) * 17);
    output[3] = static_cast<std::uint8_t>((packed >> 12) * 17);
    return output;
}

}
