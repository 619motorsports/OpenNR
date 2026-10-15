#include "ogl_texture_convert.h"

namespace nr::graphics {
// rend_ogl.dll 100039D0, 32 bytes.
std::uint8_t* __fastcall construct_ogl_upload_color_100039d0(std::uint8_t* output, void*, std::uint8_t red, std::uint8_t green, std::uint8_t blue, std::uint8_t alpha) {
    auto bytes = static_cast<volatile std::uint8_t*>(output);
    bytes[0] = blue;
    bytes[1] = green;
    bytes[2] = red;
    bytes[3] = alpha;
    return output;
}

// rend_ogl.dll 10003BA0, 31 bytes. The final two input bytes precede their stores.
std::uint8_t* __fastcall copy_ogl_upload_color_10003ba0(std::uint8_t* output, void*, const std::uint8_t* input) {
    auto destination = static_cast<volatile std::uint8_t*>(output);
    auto source = static_cast<const volatile std::uint8_t*>(input);
    destination[0] = source[0];
    destination[1] = source[1];
    const auto red = source[2];
    const auto alpha = source[3];
    destination[2] = red;
    destination[3] = alpha;
    return output;
}

// rend_ogl.dll 10003B00, 105 bytes.
std::uint8_t* __fastcall read_ogl_upload_argb4444_10003b00(PixelSurface* image, void*, std::uint8_t* output, std::int32_t x, std::int32_t y) {
    const auto stride = ogl_frame_field<std::uint32_t>(image, 0x0C);
    const auto pixels = ogl_frame_field<std::uintptr_t>(image, 0x10);
    const auto address = pixels + stride * static_cast<std::uint32_t>(y) + static_cast<std::uint32_t>(x) * 2u;
    const auto pixel = *reinterpret_cast<volatile std::uint16_t*>(address);
    auto bytes = static_cast<volatile std::uint8_t*>(output);
    bytes[0] = static_cast<std::uint8_t>((pixel & 15u) * 17u);
    bytes[1] = static_cast<std::uint8_t>(((pixel >> 4) & 15u) * 17u);
    bytes[2] = static_cast<std::uint8_t>(((pixel >> 8) & 15u) * 17u);
    bytes[3] = static_cast<std::uint8_t>((pixel >> 12) * 17u);
    return output;
}
}
