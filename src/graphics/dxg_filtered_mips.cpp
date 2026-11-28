#include "pixels.h"
#include "core/x87_trig.h"
#include "runtime/rts_startup.h"

#pragma STDC FENV_ACCESS ON

static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

namespace nr::graphics {

struct DxgMipKernel {
    float* weights;
    std::int32_t count;
};
static_assert(sizeof(DxgMipKernel) == 8);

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
static_assert(sizeof(MipPlane) == 0x10 && sizeof(MipImage) == 0x1c);

DxgMipKernel* mip_kernels_100b5c4c[12];
Byte mip_kernels_live_100b5c7c;
constexpr double gamma = 2.0;                     // 10097628
constexpr float from_byte = 0x1.010102p-8f;       // 1009523C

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

// 10016BE0..10016C84
void initialize_kernels() {
    if (mip_kernels_live_100b5c7c) return;
    mip_kernels_live_100b5c7c = 1;
    for (Int level = 1; level <= 12; ++level) {
        auto* kernel = static_cast<DxgMipKernel*>(allocate(sizeof(DxgMipKernel)));
        if (kernel) initialize_kernel(kernel, 10 << (level - 1));
        const double scale = static_cast<double>(dxg_crt_power_10085d10(0.5L, level));
        fill_dxg_mip_windowed_sinc_10016c90(kernel, 4.0, scale);
        mip_kernels_100b5c4c[level - 1] = kernel;
    }
}

// 10016DE0..10016E11. The slots are left untouched; the flag governs refill.
void release_kernels() {
    for (auto* kernel : mip_kernels_100b5c4c) {
        if (!kernel) continue;
        release_weights(kernel);
        ::_memFree(kernel);
    }
    mip_kernels_live_100b5c7c = 0;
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
    const Int phase = 1 - count / 2;
    const Int height = source->height;
    const Int width = source->width;
    for (Int y = 0; y < height; ++y) {
        for (Int x = 0; x < width; x += 2) {
            float& out = plane_sample(scratch, x / 2, y);
            long double sum = 0.0L;
            for (Int tap = 0; tap < count; ++tap) {
                auto* extent = source->extent;
                const Int sx = reflect(x + phase + tap, extent->width);
                const Int sy = reflect(y, extent->height);
                sum += static_cast<long double>(source->samples[sample_index(extent->width, sx, sy)]) *
                       kernel->weights[tap];
            }
            out = static_cast<float>(sum);
        }
    }
    const Int half_width = source->width >> 1;
    for (Int x = 0; x < half_width; ++x) {
        for (Int y = 0; y < height; y += 2) {
            float& out = plane_sample(destination, x, y / 2);
            long double sum = 0.0L;
            for (Int tap = 0; tap < count; ++tap) {
                auto* extent = scratch->extent;
                const Int sx = reflect(x, extent->width);
                const Int sy = reflect(y + phase + tap, extent->height);
                sum += static_cast<long double>(scratch->samples[sample_index(extent->width, sx, sy)]) *
                       kernel->weights[tap];
            }
            out = static_cast<float>(sum);
        }
    }
    if (scratch) release_plane(scratch);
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
void import_bitmap(PixelSurface* source, MipImage* destination) {
    for (Int y = 0; y < destination->height; ++y) {
        for (Int x = 0; x < destination->width; ++x) {
            Byte bgra[4];
            source->read_color(bgra, x, y);
            const Word index = sample_index(destination->width, x, y);
            destination->planes[0]->samples[index] = static_cast<float>(static_cast<long double>(bgra[2]) * from_byte);
            if (destination->plane_count > 1)
                destination->planes[1]->samples[index] = static_cast<float>(static_cast<long double>(bgra[1]) * from_byte);
            if (destination->plane_count > 2)
                destination->planes[2]->samples[index] = static_cast<float>(static_cast<long double>(bgra[0]) * from_byte);
            if (destination->plane_count > 3)
                destination->planes[3]->samples[index] = static_cast<float>(static_cast<long double>(bgra[3]) * from_byte);
        }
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
    for (Int y = 0; y < height; ++y) {
        for (Int x = 0; x < width; ++x) {
            const Word index = sample_index(source->width, x, y);
            const float red = source->planes[0]->samples[index];
            const float green = source->plane_count > 1 ? source->planes[1]->samples[index] : 0.0f;
            const float blue = source->plane_count > 2 ? source->planes[2]->samples[index] : 0.0f;
            long double alpha = source->plane_count > 3 ? source->planes[3]->samples[index] : 0.0f;
            if (static_cast<Byte>(flags) != 0) alpha = alpha > 0.5 ? 1.0L : 0.0L;
            const Word b = pack_channel(blue);
            const Word g = pack_channel(green);
            const Word r = pack_channel(red);
            const Word a = pack_channel(alpha);
            destination->write_color(b | (g << 8) | (r << 16) | (a << 24), x, y);
        }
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
        const auto window = static_cast<long double>(numerator) / bessel_zero(beta);
        kernel->weights[i] = static_cast<float>(window * sinc_home);
    }
    normalize_kernel(*kernel);
}

// 10016360..100165A6. Even an empty level range prepares and releases the
// source and the coefficient table. No failed temporary allocation selects
// a different path; null is passed on to the same native processing step.
void __cdecl build_dxg_filtered_mips_10016360(PixelSurface* base, PixelSurface** levels, Int count, Word flags) {
    DxgMipKernel phase_kernel;
    initialize_kernel(&phase_kernel, 2);
    phase_kernel.weights[0] = 0.0f;
    phase_kernel.weights[1] = 1.0f;
    const double inverse_gamma = static_cast<double>(1.0L / gamma);
    initialize_kernels();

    auto* source = static_cast<MipImage*>(allocate(sizeof(MipImage)));
    if (source) {
        const Int height = base->height;
        const Int width = base->width;
        initialize_image(source, width, height);
    }
    import_bitmap(base, source);
    power_image(source, gamma);

    for (Int level = 1; level <= count; ++level) {
        const auto* kernel = mip_kernels_100b5c4c[level - 1];
        const Int width = halve(base->width);
        const Int height = halve(base->height);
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

    if (source) release_image(source);
    release_kernels();
    release_weights(&phase_kernel);
}

} // namespace nr::graphics
