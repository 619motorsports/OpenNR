#include "../platform/msvc_alias.h"
#include "pixels.h"

#include <cstring>

#pragma STDC FENV_ACCESS ON

NR_ASSERT_X87_80();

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
long double opacity_samples[256];
Byte gamma_ready_100b5868;

void ensure_gamma_tables() {
    if (!gamma_ready_100b5868) {
        for (Int i = 0; i < 256; ++i) {
            gamma_samples_100b5460[i] = static_cast<float>(dxg_crt_power_10085d10(i, gamma));
            opacity_samples[i] = static_cast<long double>(static_cast<Word>(i)) * alpha_scale;
        }
        gamma_ready_100b5868 = 1;
    }
}

Int advance_edge(Int edge, Int step) {
    return __builtin_bit_cast(Int, static_cast<Word>(edge) + static_cast<Word>(step));
}

Byte truncate_channel(long double value) {
    return static_cast<Byte>(truncate_10085ce4(value));
}

inline Word read_pixel_from_row(Word format, const Byte* row, Word x) {
    switch (format) {
    case 3: {
        std::uint16_t p;
        std::memcpy(&p, row + x * 2u, sizeof(p));
        const Word b = p & 31u;
        const Word g = (p >> 5) & 63u;
        const Word r = p >> 11;
        return ((b << 3) | (b >> 2)) | (((g << 2) | (g >> 4)) << 8) | (((r << 3) | (r >> 2)) << 16) | 0xff000000u;
    }
    case 4: {
        std::uint16_t p;
        std::memcpy(&p, row + x * 2u, sizeof(p));
        const Word b = p & 31u;
        const Word g = (p >> 5) & 31u;
        const Word r = (p >> 10) & 31u;
        const Word a = (p & 0x8000u) ? 0xff000000u : 0u;
        return ((b << 3) | (b >> 2)) | (((g << 3) | (g >> 2)) << 8) | (((r << 3) | (r >> 2)) << 16) | a;
    }
    case 5: {
        std::uint16_t p;
        std::memcpy(&p, row + x * 2u, sizeof(p));
        return ((p & 15u) * 17u) | ((((p >> 4) & 15u) * 17u) << 8) |
               ((((p >> 8) & 15u) * 17u) << 16) | (((p >> 12) * 17u) << 24);
    }
    case 6: {
        const Byte* p = row + x * 3u;
        return static_cast<Word>(p[2]) | (static_cast<Word>(p[1]) << 8) |
               (static_cast<Word>(p[0]) << 16) | 0xff000000u;
    }
    case 7: {
        Word p;
        std::memcpy(&p, row + x * 4u, sizeof(p));
        return p;
    }
    case 8: {
        const Word v = row[x];
        return v | (v << 8) | (v << 16) | 0xff000000u;
    }
    case 9:
        return 0x00ffffffu | (static_cast<Word>(row[x]) << 24);
    default:
        return opaque_black;
    }
}

inline void write_pixel_to_row(Word format, Byte* row, Word x, Word color) {
    switch (format) {
    case 3: {
        const auto p = static_cast<std::uint16_t>(
            ((color >> 8) & 0xf800u) | ((color >> 5) & 0x07e0u) | ((color >> 3) & 0x001fu));
        std::memcpy(row + x * 2u, &p, sizeof(p));
        return;
    }
    case 4: {
        const auto p = static_cast<std::uint16_t>(
            ((color >> 16) & 0x8000u) | ((color >> 9) & 0x7c00u) |
            ((color >> 6) & 0x03e0u) | ((color >> 3) & 0x001fu));
        std::memcpy(row + x * 2u, &p, sizeof(p));
        return;
    }
    case 5: {
        const auto p = static_cast<std::uint16_t>(
            ((color >> 16) & 0xf000u) | ((color >> 12) & 0x0f00u) |
            ((color >> 8) & 0x00f0u) | ((color >> 4) & 0x000fu));
        std::memcpy(row + x * 2u, &p, sizeof(p));
        return;
    }
    case 6: {
        Byte* p = row + x * 3u;
        p[0] = static_cast<Byte>(color >> 16);
        p[1] = static_cast<Byte>(color >> 8);
        p[2] = static_cast<Byte>(color);
        return;
    }
    case 7:
        std::memcpy(row + x * 4u, &color, sizeof(color));
        return;
    case 8:
        row[x] = static_cast<Byte>(color >> 16);
        return;
    case 9:
        row[x] = static_cast<Byte>(color >> 24);
        return;
    default:
        return;
    }
}

// 10001870..10001BC0; format table 10001BC4..10001BE7.
Word sample_rectangle(const PixelSurface& source, Int left, Int top, Int right, Int bottom, Byte alpha_cutout) {
    ensure_gamma_tables();
    if (left >= right || top >= bottom) return opaque_black;

    const Word format = source.format;
    const Word stride = source.stride;
    const Byte* row = source.pixels + stride * static_cast<Word>(top);
    const Word row_width = static_cast<Word>(right) - static_cast<Word>(left);

    float red = 0.0f;
    float green = 0.0f;
    float blue = 0.0f;
    float weight = 0.0f;
    Word sample_count = 0;
    Word alpha_sum = 0;
    for (Int y = top; y < bottom; ++y) {
        sample_count += row_width;
        for (Int x = left; x < right; ++x) {
            // 1000190B: same channels and source extents as 10018CF0 (3/4/5 word,
            // 6 RGB bytes, 7 BGRA bytes, 8/9 one byte, 10/11 and default black).
            const Word pixel = read_pixel_from_row(format, row, static_cast<Word>(x));
            const Word alpha = pixel >> 24;
            alpha_sum += alpha;
            const long double opacity = opacity_samples[alpha];
            red = static_cast<float>(opacity * gamma_samples_100b5460[(pixel >> 16) & 0xffu] + red);
            green = static_cast<float>(opacity * gamma_samples_100b5460[(pixel >> 8) & 0xffu] + green);
            blue = static_cast<float>(opacity * gamma_samples_100b5460[pixel & 0xffu] + blue);
            weight = static_cast<float>(weight + opacity);
        }
        row += stride;
    }
    if (sample_count == 0) return opaque_black;
    if (weight < min_weight) return 0;

    const long double reciprocal = 1.0L / weight;
    const auto half_count = __builtin_bit_cast(Int, sample_count) / 2;
    Word alpha = (alpha_sum + static_cast<Word>(half_count)) / sample_count;

    // 10001AE8 stores the reciprocal as float, but red uses the still-live x87 value.
    const float reciprocal_home = static_cast<float>(reciprocal);
    const float startup_ratio = dxg_startup_ratio_100b5860;
    red = static_cast<float>(dxg_crt_power_10085d10(reciprocal * red, startup_ratio));
    green = static_cast<float>(dxg_crt_power_10085d10(static_cast<long double>(reciprocal_home) * green,
                                                    startup_ratio));
    long double final_blue = dxg_crt_power_10085d10(static_cast<long double>(reciprocal_home) * blue,
                                                  startup_ratio);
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
    ensure_gamma_tables();

    const Word dst_format = destination->format;
    const Word dst_stride = destination->stride;
    const Byte alpha_cutout = static_cast<Byte>(flags);
    Byte* dst_row = destination->pixels;
    Int top = 0;
    for (Int y = 0; y < destination->height; ++y) {
        const Int bottom = advance_edge(top, rows_per_sample);
        Int left = 0;
        for (Int x = 0; x < destination->width; ++x) {
            const Int right = advance_edge(left, columns_per_sample);
            const Word pixel = sample_rectangle(*source, left, top, right, bottom, alpha_cutout);
            // 10003BE0 only copies four local BGRA bytes. The store matches the
            // generated-texture branches: a word for 3/4/5, byte channels for 6..9.
            write_pixel_to_row(dst_format, dst_row, static_cast<Word>(x), pixel);
            left = right;
        }
        top = bottom;
        dst_row += dst_stride;
    }
}

} // namespace nr::graphics
