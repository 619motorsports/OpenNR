#include "ogl_texture_convert.h"

#include "ogl_first_context.h"
#include "ogl_gamma_control.h"
#include "ogl_texture_pressure.h"

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)
#pragma clang fp exceptions(strict)

namespace nr::graphics {
// rend_ogl.dll 10075C10 is zero until the startup ratio callback runs.
volatile float ogl_color_gamma_ratio_10075c10;
extern const volatile float ogl_color_gamma_exponent_100653c0 = 0x1.19999ap+1f;

namespace {
float linear_color_10075810[256];
volatile std::uint8_t linear_color_ready_10075c18;
const float inverse_byte_100653dc = 0x1.010102p-8f;

std::uintptr_t pixel_address(PixelSurface* image, std::uint32_t offset, std::int32_t y) {
    const auto stride = ogl_frame_field<std::uint32_t>(image, 0x0c);
    const auto pixels = ogl_frame_field<std::uintptr_t>(image, 0x10);
    return pixels + stride * static_cast<std::uint32_t>(y) + offset;
}

std::uint8_t expand_five(std::uint32_t value) {
    const auto high = static_cast<std::uint8_t>((value & 31u) << 3);
    return static_cast<std::uint8_t>(high | (high >> 5));
}

long double gamma_power(long double base, long double exponent) {
    long double result;
    __asm__ volatile("call *%3" : "=t"(result) : "0"(exponent), "u"(base),
                     "r"(&ogl_x87_power_10059640) : "eax", "ecx", "edx", "cc", "memory",
                     "st(1)", "st(2)", "st(3)", "st(4)", "st(5)", "st(6)", "st(7)");
    return result;
}

long double clamp_channel(long double value) {
    const float limit = __builtin_bit_cast(float, ogl_gamma_divisor_100653d4);
    return value > limit ? limit : value;
}

std::uint8_t channel_byte(long double value) {
    std::uint32_t low, high;
    __asm__ volatile("call *%2" : "=&a"(low), "=&d"(high)
                     : "r"(&truncate_ogl_x87_10059614), "t"(value) : "ecx", "cc", "memory", "st");
    return static_cast<std::uint8_t>(low);
}
}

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

// rend_ogl.dll 100039F0. Each input byte pair is read before the corresponding stores.
std::uint8_t* __fastcall read_ogl_upload_bgra_100039f0(PixelSurface* image, void*, std::uint8_t* output,
    std::int32_t x, std::int32_t y) {
    const auto source = reinterpret_cast<const volatile std::uint8_t*>(
        pixel_address(image, static_cast<std::uint32_t>(x) * 4u, y));
    auto destination = static_cast<volatile std::uint8_t*>(output);
    const auto blue = source[0];
    const auto green = source[1];
    destination[0] = blue;
    destination[1] = green;
    const auto red = source[2];
    const auto alpha = source[3];
    destination[2] = red;
    destination[3] = alpha;
    return output;
}

// rend_ogl.dll 10003A30.
std::uint8_t* __fastcall read_ogl_upload_rgb565_10003a30(PixelSurface* image, void*, std::uint8_t* output,
    std::int32_t x, std::int32_t y) {
    const auto pixel = *reinterpret_cast<const volatile std::uint16_t*>(
        pixel_address(image, static_cast<std::uint32_t>(x) * 2u, y));
    auto destination = static_cast<volatile std::uint8_t*>(output);
    const auto green = (pixel >> 3) & 0xfcu;
    destination[0] = expand_five(pixel);
    destination[1] = static_cast<std::uint8_t>(green | (green >> 6));
    destination[2] = expand_five(pixel >> 11);
    destination[3] = 255;
    return output;
}

// rend_ogl.dll 10003A90.
std::uint8_t* __fastcall read_ogl_upload_argb1555_10003a90(PixelSurface* image, void*, std::uint8_t* output,
    std::int32_t x, std::int32_t y) {
    const auto pixel = *reinterpret_cast<const volatile std::uint16_t*>(
        pixel_address(image, static_cast<std::uint32_t>(x) * 2u, y));
    auto destination = static_cast<volatile std::uint8_t*>(output);
    destination[0] = expand_five(pixel);
    destination[1] = expand_five(pixel >> 5);
    destination[2] = expand_five(pixel >> 10);
    destination[3] = (pixel & 0x8000u) != 0 ? 255 : 0;
    return output;
}

// rend_ogl.dll 10003B70. An alpha-only sample has white RGB.
std::uint8_t* __fastcall read_ogl_upload_alpha_10003b70(PixelSurface* image, void*, std::uint8_t* output,
    std::int32_t x, std::int32_t y) {
    const auto alpha = *reinterpret_cast<const volatile std::uint8_t*>(
        pixel_address(image, static_cast<std::uint32_t>(x), y));
    auto destination = static_cast<volatile std::uint8_t*>(output);
    destination[0] = 255;
    destination[1] = 255;
    destination[2] = 255;
    destination[3] = alpha;
    return output;
}

namespace {
void read_sample(PixelSurface* image, std::uint8_t* color, std::int32_t x, std::int32_t y) {
    switch (ogl_frame_field<std::uint32_t>(image, 0)) {
    case 3: read_ogl_upload_rgb565_10003a30(image, nullptr, color, x, y); return;
    case 4: read_ogl_upload_argb1555_10003a90(image, nullptr, color, x, y); return;
    case 5: read_ogl_upload_argb4444_10003b00(image, nullptr, color, x, y); return;
    case 6: {
        const auto source = reinterpret_cast<const volatile std::uint8_t*>(
            pixel_address(image, static_cast<std::uint32_t>(x) * 3u, y));
        const auto red = source[0];
        const auto blue = source[2];
        const auto green = source[1];
        construct_ogl_upload_color_100039d0(color, nullptr, red, green, blue, 255);
        return;
    }
    case 7: read_ogl_upload_bgra_100039f0(image, nullptr, color, x, y); return;
    case 8: {
        const auto gray = *reinterpret_cast<const volatile std::uint8_t*>(
            pixel_address(image, static_cast<std::uint32_t>(x), y));
        construct_ogl_upload_color_100039d0(color, nullptr, gray, gray, gray, 255);
        return;
    }
    case 9: read_ogl_upload_alpha_10003b70(image, nullptr, color, x, y); return;
    default: construct_ogl_upload_color_100039d0(color, nullptr, 0, 0, 0, 255); return;
    }
}
}

// rend_ogl.dll 10001830..10001B80. 10001AB0 is the first of three gamma reads.
// ECX is the surface, EDX is unused, and RET 18h pops the six stack arguments.
std::uint8_t* __fastcall average_ogl_surface_color_10001830(PixelSurface* image, void*, std::uint8_t* output,
    std::int32_t left, std::int32_t top, std::int32_t right, std::int32_t bottom, std::uint8_t binary_alpha) {
    if (linear_color_ready_10075c18 == 0) {
        for (std::int32_t index = 0; index < 256; ++index)
            linear_color_10075810[index] = static_cast<float>(gamma_power(index, ogl_color_gamma_exponent_100653c0));
        linear_color_ready_10075c18 = 1;
    }

    std::uint32_t count = 0;
    std::uint32_t alpha_sum = 0;
    float red = 0.0f, green = 0.0f, blue = 0.0f, weight = 0.0f;
    for (auto y = top; y < bottom; ++y) {
        if (left >= right) continue;
        count += static_cast<std::uint32_t>(right) - static_cast<std::uint32_t>(left);
        for (auto x = left; x < right; ++x) {
            std::uint8_t color[4];
            read_sample(image, color, x, y);
            const std::int32_t alpha = color[3];
            alpha_sum += static_cast<std::uint32_t>(alpha);
            const long double coverage = static_cast<long double>(alpha) * inverse_byte_100653dc;
            red = static_cast<float>(coverage * linear_color_10075810[color[2]] + red);
            green = static_cast<float>(coverage * linear_color_10075810[color[1]] + green);
            blue = static_cast<float>(coverage * linear_color_10075810[color[0]] + blue);
            weight = static_cast<float>(coverage + weight);
        }
    }

    if (count == 0) return construct_ogl_upload_color_100039d0(output, nullptr, 0, 0, 0, 255);
    if (weight < ogl_texture_priority_step_100653d8)
        return construct_ogl_upload_color_100039d0(output, nullptr, 0, 0, 0, 0);

    const auto half = static_cast<std::int32_t>(count) / 2;
    const auto average_alpha = (alpha_sum + static_cast<std::uint32_t>(half)) / count;
    const auto result_alpha = static_cast<std::uint8_t>(
        binary_alpha != 0 ? (average_alpha > 127u ? 255u : 0u) : average_alpha);
    const long double inverse = static_cast<long double>(ogl_upload_one_100653d0) / weight;
    const float scale = static_cast<float>(inverse);
    // The first channel uses the reciprocal before it is rounded to float.
    red = static_cast<float>(gamma_power(inverse * red, ogl_color_gamma_ratio_10075c10));
    green = static_cast<float>(gamma_power(static_cast<long double>(scale) * green, ogl_color_gamma_ratio_10075c10));
    const auto blue_result = gamma_power(static_cast<long double>(scale) * blue, ogl_color_gamma_ratio_10075c10);
    red = static_cast<float>(clamp_channel(red));
    green = static_cast<float>(clamp_channel(green));
    const auto blue_clamped = clamp_channel(blue_result);
    output[0] = channel_byte(blue_clamped);
    output[1] = channel_byte(green);
    output[2] = channel_byte(red);
    output[3] = result_alpha;
    return output;
}
}
