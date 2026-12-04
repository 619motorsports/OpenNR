#include "pixels.h"

#pragma STDC FENV_ACCESS ON

static_assert(__LDBL_MANT_DIG__ == 64);

namespace nr::graphics {

extern volatile float dxg_startup_ratio_100b5860;
long double __cdecl dxg_crt_power_10085d10(long double base, long double exponent);
std::int64_t __cdecl truncate_10085ce4(long double value);

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Int = std::int32_t;

constexpr Word opaque_black = 0xff000000u;
constexpr float gamma = 0x1.19999ap+1f;         // 10095220
constexpr float min_weight = 0x1.a36e2ep-14f;   // 10095238
constexpr float alpha_scale = 0x1.010102p-8f;   // 1009523C

float gamma_samples_100b5460[256];
Byte gamma_ready_100b5868;

Int advance_edge(Int edge, Int step) {
    return __builtin_bit_cast(Int, static_cast<Word>(edge) + static_cast<Word>(step));
}

Byte truncate_channel(long double value) {
    return static_cast<Byte>(truncate_10085ce4(value));
}

// 10001870..10001BC0; format table 10001BC4..10001BE7.
Word sample_rectangle(const PixelSurface& source, Int left, Int top, Int right, Int bottom, Byte alpha_cutout) {
    if (!gamma_ready_100b5868) {
        for (Int i = 0; i < 256; ++i) {
            gamma_samples_100b5460[i] = static_cast<float>(dxg_crt_power_10085d10(i, gamma));
        }
        gamma_ready_100b5868 = 1;
    }

    float red = 0.0f;
    float green = 0.0f;
    float blue = 0.0f;
    float weight = 0.0f;
    Word sample_count = 0;
    Word alpha_sum = 0;
    for (Int y = top; y < bottom; ++y) {
        if (left >= right) continue;
        sample_count += static_cast<Word>(right) - static_cast<Word>(left);
        for (Int x = left; x < right; ++x) {
            // 1000190B: same channels and source extents as 10018CF0 (3/4/5 word,
            // 6 RGB bytes, 7 BGRA bytes, 8/9 one byte, 10/11 and default black).
            Word pixel;
            source.read_color(reinterpret_cast<Byte*>(&pixel), x, y);
            const Word alpha = pixel >> 24;
            alpha_sum += alpha;
            const long double opacity = static_cast<long double>(alpha) * alpha_scale;
            red = static_cast<float>(opacity * gamma_samples_100b5460[(pixel >> 16) & 0xffu] + red);
            green = static_cast<float>(opacity * gamma_samples_100b5460[(pixel >> 8) & 0xffu] + green);
            blue = static_cast<float>(opacity * gamma_samples_100b5460[pixel & 0xffu] + blue);
            weight = static_cast<float>(weight + opacity);
        }
    }
    if (sample_count == 0) return opaque_black;
    if (weight < min_weight) return 0;

    const long double reciprocal = 1.0L / weight;
    const auto half_count = __builtin_bit_cast(Int, sample_count) / 2;
    Word alpha = (alpha_sum + static_cast<Word>(half_count)) / sample_count;

    // 10001AE8 stores the reciprocal as float, but red uses the still-live x87 value.
    const float reciprocal_home = static_cast<float>(reciprocal);
    red = static_cast<float>(dxg_crt_power_10085d10(reciprocal * red, dxg_startup_ratio_100b5860));
    green = static_cast<float>(dxg_crt_power_10085d10(static_cast<long double>(reciprocal_home) * green,
                                                    dxg_startup_ratio_100b5860));
    long double final_blue = dxg_crt_power_10085d10(static_cast<long double>(reciprocal_home) * blue,
                                                  dxg_startup_ratio_100b5860);
    if (red > 255.0f) red = 255.0f;
    if (green > 255.0f) green = 255.0f;
    if (final_blue > 255.0L) final_blue = 255.0L;
    if (alpha_cutout != 0) alpha = alpha > 127 ? 255u : 0u;

    const Word out_blue = truncate_channel(final_blue);
    const Word out_green = truncate_channel(green);
    const Word out_red = truncate_channel(red);
    return out_blue | (out_green << 8) | (out_red << 16) | (alpha << 24);
}
} // namespace

// 10001BF0..10001E58; format table 10001E5C..10001E77. EDX is unused.
void __fastcall resample_dxg_bitmap_10001bf0(PixelSurface* destination, void*, PixelSurface* source,
                                           std::uint32_t flags) {
    // 10001C06 and 10001C10 divide height then width, even before the loop guards.
    const volatile Int height_quotient = source->height / destination->height;
    const volatile Int width_quotient = source->width / destination->width;
    const Int rows_per_sample = height_quotient;
    const Int columns_per_sample = width_quotient;

    Int top = 0;
    for (Int y = 0; y < destination->height; ++y) {
        const Int bottom = advance_edge(top, rows_per_sample);
        Int left = 0;
        for (Int x = 0; x < destination->width; ++x) {
            const Int right = advance_edge(left, columns_per_sample);
            const Word pixel = sample_rectangle(*source, left, top, right, bottom, static_cast<Byte>(flags));
            // 10003BE0 only copies four local BGRA bytes. The store matches the
            // generated-texture branches: a word for 3/4/5, byte channels for 6..9.
            destination->write_color(pixel, x, y);
            left = right;
        }
        top = bottom;
    }
}

} // namespace nr::graphics
