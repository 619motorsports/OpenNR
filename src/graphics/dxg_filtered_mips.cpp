#include "../platform/msvc_alias.h"
#include "pixels.h"
#include "core/x87_trig.h"
#include "runtime/rts_startup.h"

#include <cstring>

#pragma STDC FENV_ACCESS ON

NR_ASSERT_X87_80();

namespace nr::graphics {

struct DxgMipKernel {
    float* weights;
    std::int32_t count;
};
NR_ASSERT_LAYOUT_32((sizeof(DxgMipKernel) == 8), "");

void __cdecl fill_dxg_mip_windowed_sinc_10016c90(DxgMipKernel*, double beta, double scale);
long double __cdecl dxg_crt_power_10085d10(long double base, long double exponent);
std::int64_t __cdecl truncate_10085ce4(long double value);

namespace {
using Byte = std::uint8_t;
using Int = std::int32_t;
using Word = std::uint32_t;

struct MipImage;
struct MipPlane {
    float* samples;
    Int width;
    Int height;
    MipImage* extent;
};
struct MipImage {
    Int width;
    Int height;
    Int plane_count;
    MipPlane* planes[4]; // R, G, B, A
};
NR_ASSERT_LAYOUT_32((sizeof(MipPlane) == 0x10 && sizeof(MipImage) == 0x1c), "");

constexpr double gamma = 2.0;                     // 10097628
constexpr float from_byte = 0x1.010102p-8f;       // 1009523C

// Persistent static cache for windowed-sinc kernels (total 10*(2^12 - 1) = 40950 floats)
// and import gamma LUT, keyed by x87 control word for bit-exactness with zero _memAlloc leaks.
constexpr Int kTotalCachedKernelWeights = 10 * ((1 << 12) - 1);
float cached_kernel_weights[kTotalCachedKernelWeights];
DxgMipKernel cached_kernels[12];
std::uint16_t cached_kernel_cw[12];
Byte cached_kernel_valid[12];

float import_gamma_lut[256];
std::uint16_t import_gamma_lut_cw = 0;
Byte import_gamma_lut_valid = 0;

std::uint16_t read_x87_cw() {
    std::uint16_t cw = 0;
#if defined(__i386__) || defined(__x86_64__)
    __asm__ volatile("fnstcw %0" : "=m"(cw));
#endif
    return cw;
}

const float* get_import_gamma_lut() {
    const std::uint16_t cw = read_x87_cw();
    if (!import_gamma_lut_valid || import_gamma_lut_cw != cw) {
        for (Int i = 0; i < 256; ++i) {
            const float linear = static_cast<float>(static_cast<long double>(i) * from_byte);
            import_gamma_lut[i] = static_cast<float>(dxg_crt_power_10085d10(linear, gamma));
        }
        import_gamma_lut_cw = cw;
        import_gamma_lut_valid = 1;
    }
    return import_gamma_lut;
}

const DxgMipKernel* get_cached_mip_kernel(Int level) {
    const Int idx = level - 1;
    const std::uint16_t cw = read_x87_cw();
    if (!cached_kernel_valid[idx] || cached_kernel_cw[idx] != cw) {
        const Int count = 10 << idx;
        const Int offset = 10 * ((1 << idx) - 1);
        cached_kernels[idx].weights = cached_kernel_weights + offset;
        cached_kernels[idx].count = count;
        std::memset(cached_kernels[idx].weights, 0, static_cast<std::size_t>(count) * sizeof(float));
        const double scale = static_cast<double>(dxg_crt_power_10085d10(0.5L, level));
        fill_dxg_mip_windowed_sinc_10016c90(&cached_kernels[idx], 4.0, scale);
        cached_kernel_cw[idx] = cw;
        cached_kernel_valid[idx] = 1;
    }
    return &cached_kernels[idx];
}

inline void read_bgra_from_row(Word format, const Byte* row, Word x, Byte out[4]) {
    switch (format) {
    case 3: {
        std::uint16_t p;
        std::memcpy(&p, row + x * 2u, sizeof(p));
        const Word b = p & 31u;
        const Word g = (p >> 5) & 63u;
        const Word r = p >> 11;
        out[0] = static_cast<Byte>((b << 3) | (b >> 2));
        out[1] = static_cast<Byte>((g << 2) | (g >> 4));
        out[2] = static_cast<Byte>((r << 3) | (r >> 2));
        out[3] = 255;
        return;
    }
    case 4: {
        std::uint16_t p;
        std::memcpy(&p, row + x * 2u, sizeof(p));
        const Word b = p & 31u;
        const Word g = (p >> 5) & 31u;
        const Word r = (p >> 10) & 31u;
        out[0] = static_cast<Byte>((b << 3) | (b >> 2));
        out[1] = static_cast<Byte>((g << 3) | (g >> 2));
        out[2] = static_cast<Byte>((r << 3) | (r >> 2));
        out[3] = (p & 0x8000u) ? 255 : 0;
        return;
    }
    case 5: {
        std::uint16_t p;
        std::memcpy(&p, row + x * 2u, sizeof(p));
        out[0] = static_cast<Byte>((p & 15u) * 17u);
        out[1] = static_cast<Byte>(((p >> 4) & 15u) * 17u);
        out[2] = static_cast<Byte>(((p >> 8) & 15u) * 17u);
        out[3] = static_cast<Byte>((p >> 12) * 17u);
        return;
    }
    case 6: {
        const Byte* p = row + x * 3u;
        out[0] = p[2];
        out[1] = p[1];
        out[2] = p[0];
        out[3] = 255;
        return;
    }
    case 7: {
        const Byte* p = row + x * 4u;
        out[0] = p[0];
        out[1] = p[1];
        out[2] = p[2];
        out[3] = p[3];
        return;
    }
    case 8: {
        const Byte v = row[x];
        out[0] = v;
        out[1] = v;
        out[2] = v;
        out[3] = 255;
        return;
    }
    case 9:
        out[0] = 255;
        out[1] = 255;
        out[2] = 255;
        out[3] = row[x];
        return;
    default:
        out[0] = 0;
        out[1] = 0;
        out[2] = 0;
        out[3] = 255;
        return;
    }
}

inline void write_bgra_to_row(Word format, Byte* row, Word x, Word color) {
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

void* allocate(Word bytes) {
    void* out;
    return ::_memAlloc(&out, bytes) != 0 ? out : nullptr;
}

// 100162C0..100162FB. A missing weights block is still zero-filled by the
// native constructor; it is not handled as an empty kernel or a fallback.
void initialize_kernel(DxgMipKernel* kernel, Int count) {
    kernel->count = count;
    kernel->weights = static_cast<float*>(allocate(static_cast<Word>(count) * sizeof(float)));
    for (Int i = 0; i < count; ++i) kernel->weights[i] = 0.0f;
}

// 10016300..1001630D
void release_weights(DxgMipKernel* kernel) {
    if (kernel->weights) ::_memFree(kernel->weights);
}

// 10015510..10015551 and 10015570..10015656. Plane records and their
// uninitialized sample buffers are separate allocations, in channel order.
void initialize_plane(MipPlane* plane, MipImage* extent, Int width, Int height) {
    plane->extent = extent;
    plane->width = width;
    plane->height = height;
    const auto bytes = static_cast<Word>(width) * static_cast<Word>(height) * sizeof(float);
    plane->samples = static_cast<float*>(allocate(bytes));
}

void initialize_image(MipImage* image, Int width, Int height) {
    image->width = width;
    image->height = height;
    for (auto& slot : image->planes) {
        auto* plane = static_cast<MipPlane*>(allocate(sizeof(MipPlane)));
        if (plane) initialize_plane(plane, image, image->width, image->height);
        slot = plane;
    }
    image->plane_count = 4;
}

MipImage* allocate_image(Int width, Int height) {
    auto* image = static_cast<MipImage*>(allocate(sizeof(MipImage)));
    if (image) initialize_image(image, width, height);
    return image;
}

// 10015560..1001556D and 10015660..10015697
void release_plane(MipPlane* plane) {
    if (plane->samples) ::_memFree(plane->samples);
    ::_memFree(plane);
}

void release_image(MipImage* image) {
    for (Int c = 0; c < image->plane_count; ++c) {
        auto* plane = image->planes[c];
        if (plane) release_plane(plane);
    }
    ::_memFree(image);
}

Word sample_index(Int width, Int x, Int y) {
    return static_cast<Word>(width) * static_cast<Word>(y) + static_cast<Word>(x);
}

float& plane_sample(MipPlane* plane, Int x, Int y) {
    return plane->samples[sample_index(plane->extent->width, x, y)];
}

Int reflect(Int index, Int extent) {
    while (index < 0 || index >= extent) {
        if (index < 0) index = -index;
        if (index >= extent) index = 2 * extent - index - 1;
    }
    return index;
}

// 10015D70..1001602C. Full-size scratch per plane, horizontal rows first;
// the vertical pass walks columns, and its width is floor(source width / 2).
// In particular, a one-wide source does not write any destination samples.
void decimate_plane(MipPlane* source, MipPlane* destination, const DxgMipKernel* kernel) {
    auto* scratch = static_cast<MipPlane*>(allocate(sizeof(MipPlane)));
    if (scratch) {
        const Int height = source->height;
        const Int width = source->width;
        initialize_plane(scratch, source->extent, width, height);
    }
    const Int count = kernel->count;
    const float* const weights = kernel->weights;
    const Int phase = 1 - count / 2;
    const Int height = source->height;
    const Int width = source->width;
    const Int src_extent_w = source->extent->width;
    const Int src_extent_h = source->extent->height;
    const Int scratch_extent_w = scratch->extent->width;
    const Int scratch_extent_h = scratch->extent->height;
    const Int dst_extent_w = destination->extent->width;
    const float* const src_samples = source->samples;
    float* const scratch_samples = scratch->samples;
    float* const dst_samples = destination->samples;

    for (Int y = 0; y < height; ++y) {
        const Int sy = reflect(y, src_extent_h);
        const float* const src_row = src_samples + static_cast<Word>(src_extent_w) * static_cast<Word>(sy);
        float* const scratch_row = scratch_samples + static_cast<Word>(scratch_extent_w) * static_cast<Word>(y);
        for (Int x = 0; x < width; x += 2) {
            const Int start = x + phase;
            long double sum = 0.0L;
            if (start >= 0 && start + count <= src_extent_w) {
                for (Int tap = 0; tap < count; ++tap) {
                    sum += static_cast<long double>(src_row[start + tap]) * weights[tap];
                }
            } else {
                for (Int tap = 0; tap < count; ++tap) {
                    const Int sx = reflect(start + tap, src_extent_w);
                    sum += static_cast<long double>(src_row[sx]) * weights[tap];
                }
            }
            scratch_row[x >> 1] = static_cast<float>(sum);
        }
    }
    const Int half_width = source->width >> 1;
    for (Int y = 0; y < height; y += 2) {
        const Int start = y + phase;
        float* const dst_row = dst_samples + static_cast<Word>(dst_extent_w) * static_cast<Word>(y >> 1);
        const bool y_interior = (start >= 0 && start + count <= scratch_extent_h);
        for (Int x = 0; x < half_width; ++x) {
            const Int sx = reflect(x, scratch_extent_w);
            long double sum = 0.0L;
            if (y_interior) {
                const float* col = scratch_samples + static_cast<Word>(scratch_extent_w) * static_cast<Word>(start) + sx;
                for (Int tap = 0; tap < count; ++tap) {
                    sum += static_cast<long double>(*col) * weights[tap];
                    col += scratch_extent_w;
                }
            } else {
                for (Int tap = 0; tap < count; ++tap) {
                    const Int sy = reflect(start + tap, scratch_extent_h);
                    sum += static_cast<long double>(scratch_samples[sample_index(scratch_extent_w, sx, sy)]) *
                           weights[tap];
                }
            }
            dst_row[x] = static_cast<float>(sum);
        }
    }
    if (scratch) release_plane(scratch);
}

// Bit-exact fused decimation + clamp + inverse-gamma + phase_kernel subsampling
// for power-of-two divisible levels, avoiding computing discarded intermediate pixels.
void decimate_plane_direct(const float* src_samples, Int src_w, Int src_h,
                           float* scratch_buf, float* dst_samples,
                           Int out_w, Int out_h, Int step, Int offset,
                           const DxgMipKernel* kernel, double inverse_gamma) {
    const Int count = kernel->count;
    const float* const weights = kernel->weights;
    const Int phase = 1 - count / 2;

    for (Int y = 0; y < src_h; ++y) {
        const float* const src_row = src_samples + static_cast<Word>(src_w) * static_cast<Word>(y);
        float* const h_row = scratch_buf + static_cast<Word>(out_w) * static_cast<Word>(y);
        for (Int ox = 0; ox < out_w; ++ox) {
            const Int x = (ox * step + offset) * 2;
            const Int start = x + phase;
            long double sum = 0.0L;
            if (start >= 0 && start + count <= src_w) {
                for (Int tap = 0; tap < count; ++tap) {
                    sum += static_cast<long double>(src_row[start + tap]) * weights[tap];
                }
            } else {
                for (Int tap = 0; tap < count; ++tap) {
                    const Int sx = reflect(start + tap, src_w);
                    sum += static_cast<long double>(src_row[sx]) * weights[tap];
                }
            }
            h_row[ox] = static_cast<float>(sum);
        }
    }

    for (Int oy = 0; oy < out_h; ++oy) {
        const Int y = (oy * step + offset) * 2;
        const Int start = y + phase;
        float* const dst_row = dst_samples + static_cast<Word>(out_w) * static_cast<Word>(oy);
        const bool y_interior = (start >= 0 && start + count <= src_h);
        for (Int ox = 0; ox < out_w; ++ox) {
            long double sum = 0.0L;
            if (y_interior) {
                const float* col = scratch_buf + static_cast<Word>(out_w) * static_cast<Word>(start) + ox;
                for (Int tap = 0; tap < count; ++tap) {
                    sum += static_cast<long double>(*col) * weights[tap];
                    col += out_w;
                }
            } else {
                for (Int tap = 0; tap < count; ++tap) {
                    const Int sy = reflect(start + tap, src_h);
                    sum += static_cast<long double>(scratch_buf[static_cast<Word>(out_w) * static_cast<Word>(sy) + ox]) *
                           weights[tap];
                }
            }
            float value = static_cast<float>(sum);
            if (value < 0.0f) value = 0.0f;
            if (value > 1.0f) value = 1.0f;
            dst_row[ox] = static_cast<float>(dxg_crt_power_10085d10(value, inverse_gamma));
        }
    }
}

// 10016130..10016169
void decimate_image(MipImage* source, MipImage* destination, const DxgMipKernel* kernel) {
    for (Int c = 0; c < source->plane_count; ++c) decimate_plane(source->planes[c], destination->planes[c], kernel);
}

// 10016030..100160A4 and 100161B0..100161E4
void clamp_image(MipImage* image) {
    for (Int c = 0; c < image->plane_count; ++c) {
        auto* plane = image->planes[c];
        for (Int y = 0; y < plane->height; ++y) {
            for (Int x = 0; x < plane->width; ++x) {
                auto& sample = plane_sample(plane, x, y);
                long double value = sample;
                if (value < 0.0f) value = 0.0f;
                if (value > 1.0f) value = 1.0f;
                sample = static_cast<float>(value);
            }
        }
    }
}

// 100160B0..10016124 and 100161F0..10016222
void power_image(MipImage* image, double exponent) {
    for (Int c = 0; c < image->plane_count; ++c) {
        auto* plane = image->planes[c];
        for (Int y = 0; y < plane->height; ++y) {
            for (Int x = 0; x < plane->width; ++x) {
                auto& sample = plane_sample(plane, x, y);
                sample = static_cast<float>(dxg_crt_power_10085d10(sample, exponent));
            }
        }
    }
}

// 100165B0..100168A8; format table 100168AC..100168CF. Format 6
// reads RGB bytes, while 7 reads BGRA. Both feed R, G, B, A planes.
void import_bitmap_gamma(PixelSurface* source, MipImage* destination) {
    const float* const lut = get_import_gamma_lut();
    const Word format = source->format;
    const Word stride = source->stride;
    const Int width = destination->width;
    const Int height = destination->height;
    float* const r_plane = destination->planes[0]->samples;
    float* const g_plane = destination->plane_count > 1 ? destination->planes[1]->samples : nullptr;
    float* const b_plane = destination->plane_count > 2 ? destination->planes[2]->samples : nullptr;
    float* const a_plane = destination->plane_count > 3 ? destination->planes[3]->samples : nullptr;
    const Byte* src_row = source->pixels;
    Word index = 0;
    for (Int y = 0; y < height; ++y) {
        for (Int x = 0; x < width; ++x, ++index) {
            Byte bgra[4];
            read_bgra_from_row(format, src_row, static_cast<Word>(x), bgra);
            r_plane[index] = lut[bgra[2]];
            if (g_plane) g_plane[index] = lut[bgra[1]];
            if (b_plane) b_plane[index] = lut[bgra[0]];
            if (a_plane) a_plane[index] = lut[bgra[3]];
        }
        src_row += stride;
    }
}

Byte pack_channel(long double sample) {
    return static_cast<Byte>(truncate_10085ce4(sample * 255.0f));
}

// 100168D0..10016BBB; format table 10016BBC..10016BD7. Destination dimensions
// do not drive the loops, and only the low byte of the priority word is tested.
void export_bitmap(MipImage* source, PixelSurface* destination, Word flags) {
    const Int width = source->width;
    const Int height = source->height;
    const Word dst_format = destination->format;
    const Word dst_stride = destination->stride;
    const Byte alpha_cutout = static_cast<Byte>(flags);
    const float* const r_plane = source->planes[0]->samples;
    const float* const g_plane = source->plane_count > 1 ? source->planes[1]->samples : nullptr;
    const float* const b_plane = source->plane_count > 2 ? source->planes[2]->samples : nullptr;
    const float* const a_plane = source->plane_count > 3 ? source->planes[3]->samples : nullptr;
    Byte* dst_row = destination->pixels;
    Word index = 0;
    for (Int y = 0; y < height; ++y) {
        for (Int x = 0; x < width; ++x, ++index) {
            const float red = r_plane[index];
            const float green = g_plane ? g_plane[index] : 0.0f;
            const float blue = b_plane ? b_plane[index] : 0.0f;
            long double alpha = a_plane ? a_plane[index] : 0.0f;
            if (alpha_cutout != 0) alpha = alpha > 0.5 ? 1.0L : 0.0L;
            const Word b = pack_channel(blue);
            const Word g = pack_channel(green);
            const Word r = pack_channel(red);
            const Word a = pack_channel(alpha);
            write_bgra_to_row(dst_format, dst_row, static_cast<Word>(x), b | (g << 8) | (r << 16) | (a << 24));
        }
        dst_row += dst_stride;
    }
}

Int halve(Int extent) {
    const Int half = extent / 2;
    return half > 1 ? half : 1;
}
} // namespace

namespace {

// 10016D80. Stop when the new term is at most 1e-16 of the sum.
long double bessel_zero(double position) {
    const volatile double half = static_cast<double>(static_cast<long double>(position) * 0.5L);
    constexpr double tolerance = __builtin_bit_cast(double, 0x3c9cd2b297d889bcull);
    long double term = 1.0L;
    long double sum = 1.0L;
    for (Int index = 1; ; ++index) {
        term *= static_cast<long double>(half) / index;
        const auto square = term * term;
        sum += square;
        if (!(square > sum * tolerance)) return sum;
    }
}

// 10016310. Sum in extended precision before storing each normalized tap.
void normalize_kernel(DxgMipKernel& kernel) {
    long double sum = 0.0L;
    for (Int i = 0; i < kernel.count; ++i) sum += kernel.weights[i];
    if (sum == 0.0L) return;
    const auto inverse = 1.0L / sum;
    for (Int i = 0; i < kernel.count; ++i) {
        kernel.weights[i] = static_cast<float>(inverse * kernel.weights[i]);
    }
}

}

// 10016C90. The sine uses the current x87 control word.
void __cdecl fill_dxg_mip_windowed_sinc_10016c90(DxgMipKernel* kernel, double beta, double scale) {
    constexpr double pi = __builtin_bit_cast(double, 0x400921fb54441c5full);
    const float half_count = static_cast<float>(kernel->count / 2);
    const float first = -half_count;
    const volatile float scale_home = static_cast<float>(scale);
    const long double denom = bessel_zero(beta);
    for (Int i = 0; i < kernel->count; ++i) {
        const long double position = (static_cast<long double>(i) + first + 0.5L) * scale_home;
        double sinc = 1.0;
        if (position != 0.0L) {
            const auto angle = position * pi;
            sinc = static_cast<double>(nr2003::core::binding_sin(angle) / angle);
        }
        const volatile double sinc_home = sinc;
        const auto radius = position / half_count;
        const volatile double argument = static_cast<double>(__builtin_sqrtl(1.0L - radius * radius) * beta);
        const volatile double numerator = static_cast<double>(bessel_zero(argument));
        const auto window = static_cast<long double>(numerator) / denom;
        kernel->weights[i] = static_cast<float>(window * sinc_home);
    }
    normalize_kernel(*kernel);
}

// 10016360..100165A6. Even an empty level range prepares and releases the
// source and the coefficient table. No failed temporary allocation selects
// a different path; null is passed on to the same native processing step.
void __cdecl build_dxg_filtered_mips_10016360(PixelSurface* base, PixelSurface** levels, Int count, Word flags) {
    const double inverse_gamma = static_cast<double>(1.0L / gamma);
    if (count <= 0) return;

    const Int base_w = base->width;
    const Int base_h = base->height;
    auto* source = static_cast<MipImage*>(allocate(sizeof(MipImage)));
    if (source) initialize_image(source, base_w, base_h);
    import_bitmap_gamma(base, source);

    // Reusable scratch buffer sized for level 1 horizontal decimation ((base_w/2) * base_h floats).
    const Int max_out_w = halve(base_w);
    auto* const direct_scratch = static_cast<float*>(
        allocate(static_cast<Word>(max_out_w) * static_cast<Word>(base_h) * sizeof(float)));

    DxgMipKernel phase_kernel{nullptr, 0};
    for (Int level = 1; level <= count; ++level) {
        const auto* kernel = get_cached_mip_kernel(level);
        const bool can_direct = direct_scratch != nullptr && level <= 12 &&
                                base_w >= (1 << level) && base_h >= (1 << level) &&
                                (base_w & ((1 << level) - 1)) == 0 &&
                                (base_h & ((1 << level) - 1)) == 0;
        if (can_direct) {
            const Int out_w = base_w >> level;
            const Int out_h = base_h >> level;
            const Int step = 1 << (level - 1);
            const Int offset = step - 1;
            auto* image = allocate_image(out_w, out_h);
            for (Int c = 0; c < source->plane_count; ++c) {
                decimate_plane_direct(source->planes[c]->samples, base_w, base_h,
                                      direct_scratch, image->planes[c]->samples,
                                      out_w, out_h, step, offset, kernel, inverse_gamma);
            }
            export_bitmap(image, levels[level], flags);
            if (image) release_image(image);
            continue;
        }

        if (!phase_kernel.weights) {
            initialize_kernel(&phase_kernel, 2);
            phase_kernel.weights[0] = 0.0f;
            phase_kernel.weights[1] = 1.0f;
        }
        const Int width = halve(base_w);
        const Int height = halve(base_h);
        auto* image = allocate_image(width, height);
        decimate_image(source, image, kernel);
        clamp_image(image);
        power_image(image, inverse_gamma);

        // Start every level from the full-size source. Only the first pass
        // uses the level's sinc kernel; the remaining passes use taps {0,1}.
        for (Int passes = level - 1; passes > 0; --passes) {
            const Int next_width = halve(image->width);
            const Int next_height = halve(image->height);
            auto* next = allocate_image(next_width, next_height);
            decimate_image(image, next, &phase_kernel);
            release_image(image);
            image = next;
        }
        export_bitmap(image, levels[level], flags);
        if (image) release_image(image);
    }

    if (direct_scratch) ::_memFree(direct_scratch);
    if (source) release_image(source);
    if (phase_kernel.weights) release_weights(&phase_kernel);
}

} // namespace nr::graphics
