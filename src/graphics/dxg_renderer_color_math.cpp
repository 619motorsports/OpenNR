#include "dxg_renderer_dispatch.h"
#include <cstdint>
#include <cstring>
#include "core/x87_integer.h"
#include <atomic>
#include <utility>
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>

#pragma STDC FENV_ACCESS ON

static_assert(__LDBL_MANT_DIG__ == 64);

namespace nr::graphics {

long double __cdecl dxg_crt_power_10085d10(long double base, long double exponent);
long double __cdecl normal_dxg_random_10061b30(std::uint32_t);

// 10085CE4. Change only the rounding mode for the x87 integer store.
std::int64_t __cdecl truncate_10085ce4(long double value) {
    return nr2003::core::binding_truncate_integer(value);
}

// 1000CB35..1000CC3B. Keep the float stores before power and before clamping.
void fill_dxg_gamma_channels_1000cb35(float divisor, const void* bias, std::uint16_t (*ramp)[256]) {
    const float exponent = static_cast<float>(1.0L / divisor);
    for (int i = 0; i < 256; ++i) {
        const long double base = static_cast<long double>(i) / 255.0L;
        [[maybe_unused]] volatile float stored_base = static_cast<float>(base);
        const auto power = dxg_crt_power_10085d10(base, exponent);
        float addend;
        std::memcpy(&addend, bias, sizeof(addend));
        const auto scaled = static_cast<float>((power + addend) * 65535.0L);
        const auto bounded = scaled < 0.0f ? 0.0f : (scaled > 65535.0f ? 65535.0f : scaled);
        const auto word = static_cast<std::uint16_t>(truncate_10085ce4(bounded));
        ramp[0][i] = ramp[1][i] = ramp[2][i] = word;
    }
}

// 1000B522..1000B568. The extended multiply does not spill to binary64.
void fill_dxg_noise_bitmap_1000b522(std::uint8_t* pixels) {
    for (unsigned i = 0; i < 0x4000; ++i) {
        const auto sample = normal_dxg_random_10061b30(0);
        pixels[i] = static_cast<std::uint8_t>(truncate_10085ce4(sample * 0x1.fffae2p+7L));
    }
}

// 1001ED40..1001FDEC. Keep the extended products and the two binary32 homes.
float dxg_benchmark_slope(std::uint32_t high, std::uint32_t low, std::uint32_t span, std::uint32_t base) {
    const volatile float slope = (static_cast<long double>(high) - static_cast<std::int32_t>(low)) * 1048576.0f /
                                 (static_cast<long double>(span) * static_cast<std::int32_t>(base));
    return slope;
}

std::uint32_t dxg_benchmark_time_limit(std::uint32_t time, float& rounded) {
    const auto extended = static_cast<long double>(time);
    const volatile float stored = static_cast<float>(extended);
    rounded = stored;
    return static_cast<std::uint32_t>(truncate_10085ce4(extended * 1.1f));
}

float dxg_initial_benchmark_slope(std::uint32_t high, std::uint32_t span, float roundedBase) {
    const volatile float slope = (static_cast<long double>(high) - roundedBase) * 1048576.0f /
                                 (static_cast<long double>(span) * roundedBase);
    return slope;
}

DxgBenchmarkSlopes dxg_refine_benchmark_slopes(std::uint32_t low, std::uint32_t middle, std::uint32_t high,
                                              std::uint32_t left, std::uint32_t right, std::uint32_t base) {
    const volatile float roundedMiddle = static_cast<float>(static_cast<long double>(middle));
    const volatile float roundedBase = static_cast<float>(static_cast<long double>(base));
    const auto before = (roundedMiddle - static_cast<long double>(low)) * 1048576.0f /
                        (static_cast<long double>(left) * roundedBase);
    const volatile float after = (static_cast<long double>(high) - roundedMiddle) * 1048576.0f /
                                 (static_cast<long double>(right) * roundedBase);
    const auto order = before <= dxg_benchmark_slope_limit ? DxgSlopeOrder::AtMostLimit :
                       before > dxg_benchmark_slope_limit ? DxgSlopeOrder::AboveLimit : DxgSlopeOrder::Unordered;
    const volatile float roundedBefore = static_cast<float>(before);
    return {roundedBefore, after, order};
}

float dxg_benchmark_rate(std::uint32_t iterations, std::uint32_t time) {
    const auto draws = static_cast<std::int32_t>(iterations * 100u);
    const volatile float rate = (static_cast<long double>(draws) * 15625.0f) / static_cast<std::int32_t>(time);
    return rate;
}

namespace {

// 1006272A: the digits are the product order; a mask bit makes that product load right first.
constexpr unsigned dot_order[16] = {
    0x3021, 0x1320, 0x3021, 0x3201, 0x3012, 0x2310, 0x1302, 0x1320,
    0x3012, 0x3210, 0x1032, 0x3210, 0x3012, 0x3210, 0x1032, 0x3210,
};
constexpr unsigned right_first[16] = {
    8, 8, 10, 10, 4, 12, 5, 1, 4, 12, 3, 4, 4, 12, 3, 4,
};

template<unsigned cell, unsigned product>
[[clang::always_inline]] long double x87_product(const float* left, const float* right) {
    constexpr unsigned k = (dot_order[cell] >> (12 - 4 * product)) & 3;
    const auto& lhs = left[4 * (cell / 4) + k];
    const auto& rhs = right[4 * k + cell % 4];
    if constexpr ((right_first[cell] >> product) & 1)
        return static_cast<long double>(rhs) * lhs;
    else
        return static_cast<long double>(lhs) * rhs;
}

template<unsigned cell>
[[clang::always_inline]] void store_x87_dot(float* target, const float* left, const float* right) {
    auto sum = x87_product<cell, 0>(left, right);
    sum += x87_product<cell, 1>(left, right);
    sum += x87_product<cell, 2>(left, right);
    sum += x87_product<cell, 3>(left, right);
    target[cell] = static_cast<float>(sum);
}

template<std::size_t... cells>
void store_x87_product(float* target, const float* left, const float* right, std::index_sequence<cells...>) {
    (store_x87_dot<cells>(target, left, right), ...);
}

void __stdcall multiply_x87(float* output, const float* left, const float* right) {
    float scratch[16];
    auto* target = output == left || output == right ? scratch : output;
    store_x87_product(target, left, right, std::make_index_sequence<16>{});
    if (target != output)
        std::memcpy(output, scratch, sizeof(scratch));
}

// 10074D66: keep a left row resident, or a right column for output == right.
template<bool by_column>
void multiply_psgp_axis(float* output, const float* left, const float* right) {
    for (unsigned outer = 0; outer != 4; ++outer) {
        const auto* resident = by_column ? right + outer : left + 4 * outer;
        const auto stride = by_column ? 4 : 1;
        const long double a = resident[0], b = resident[stride];
        const long double c = resident[2 * stride], d = resident[3 * stride];
        for (unsigned inner = 0; inner != 4; ++inner) {
            const auto* other = by_column ? left + 4 * inner : right + inner;
            const auto step = by_column ? 1 : 4;
            const auto x = a * other[0], y = b * other[step];
            const auto z = c * other[2 * step], w = d * other[3 * step];
            output[by_column ? 4 * inner + outer : 4 * outer + inner] =
                static_cast<float>((z + x) + (y + w));
        }
    }
}

void __stdcall multiply_psgp_x87(float* output, const float* left, const float* right) {
    if (output != right) {
        multiply_psgp_axis<false>(output, left, right);
    } else if (output != left) {
        multiply_psgp_axis<true>(output, left, right);
    } else {
        float right_snapshot[16];
        std::memcpy(right_snapshot, right, sizeof(right_snapshot));
        multiply_psgp_axis<false>(output, left, right_snapshot);
    }
}

[[clang::always_inline]] __attribute__((target("sse")))
__m128 multiply_sse_row(__m128 lhs, __m128 r0, __m128 r1, __m128 r2, __m128 r3) {
    const auto x = _mm_mul_ps(_mm_shuffle_ps(lhs, lhs, 0x00), r0);
    const auto y = _mm_mul_ps(_mm_shuffle_ps(lhs, lhs, 0x55), r1);
    const auto z = _mm_mul_ps(_mm_shuffle_ps(lhs, lhs, 0xaa), r2);
    const auto w = _mm_mul_ps(_mm_shuffle_ps(lhs, lhs, 0xff), r3);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(x, y), z), w);
}

// 1007A7D0: all input loads precede the first output store.
__attribute__((target("sse")))
void __stdcall multiply_sse(float* output, const float* left, const float* right) {
    const auto r0 = _mm_loadu_ps(right), r1 = _mm_loadu_ps(right + 4);
    const auto r2 = _mm_loadu_ps(right + 8), r3 = _mm_loadu_ps(right + 12);
    const auto row0 = multiply_sse_row(_mm_loadu_ps(left), r0, r1, r2, r3);
    const auto row1 = multiply_sse_row(_mm_loadu_ps(left + 4), r0, r1, r2, r3);
    const auto row2 = multiply_sse_row(_mm_loadu_ps(left + 8), r0, r1, r2, r3);
    const auto last = _mm_loadu_ps(left + 12);
    const auto x = _mm_mul_ps(_mm_shuffle_ps(last, last, 0x00), r0);
    const auto y = _mm_mul_ps(_mm_shuffle_ps(last, last, 0x55), r1);
    const auto xy = _mm_add_ps(x, y);
    const auto z = _mm_mul_ps(_mm_shuffle_ps(last, last, 0xaa), r2);
    _mm_storeu_ps(output, row0);
    _mm_storeu_ps(output + 4, row1);
    _mm_storeu_ps(output + 8, row2);
    const auto xyz = _mm_add_ps(xy, z);
    const auto w = _mm_mul_ps(_mm_shuffle_ps(last, last, 0xff), r3);
    _mm_storeu_ps(output + 12, _mm_add_ps(xyz, w));
}

// Clang no longer provides 3DNow intrinsics. Keep the packed arithmetic in a row primitive.
[[clang::always_inline]] __attribute__((target("mmx")))
void multiply_3dnow_row(float* output, const float* row, const std::uint32_t (&columns)[4][4]) {
    __asm__ volatile(
        "movq (%[l]), %%mm0; movq 8(%[l]), %%mm1\n\t"
        "movq %%mm0, %%mm2; movq %%mm1, %%mm3\n\t"
        "movq %%mm0, %%mm4; movq %%mm1, %%mm5\n\t"
        "movq %%mm0, %%mm6; movq %%mm1, %%mm7\n\t"
        "pfmul 0(%[r]), %%mm0; pfmul 8(%[r]), %%mm1\n\t"
        "pfmul 16(%[r]), %%mm2; pfmul 24(%[r]), %%mm3\n\t"
        "pfmul 32(%[r]), %%mm4; pfmul 40(%[r]), %%mm5\n\t"
        "pfmul 48(%[r]), %%mm6; pfmul 56(%[r]), %%mm7\n\t"
        "pfacc %%mm2, %%mm0; pfacc %%mm3, %%mm1; pfadd %%mm1, %%mm0\n\t"
        "pfacc %%mm6, %%mm4; pfacc %%mm7, %%mm5; pfadd %%mm5, %%mm4\n\t"
        "movq %%mm0, (%[out]); movq %%mm4, 8(%[out])"
        : : [l] "r"(row), [r] "r"(columns), [out] "r"(output)
        : "memory", "mm0", "mm1", "mm2", "mm3", "mm4", "mm5", "mm6", "mm7");
}

// 1007CA0A: transpose the right operand, then write one left row at a time.
__attribute__((target("mmx")))
void __stdcall multiply_3dnow(float* output, const float* left, const float* right) {
    std::uint32_t columns[4][4];
    __asm__ volatile("femms" ::: "memory");
    for (unsigned col = 0; col != 4; ++col)
        for (unsigned row = 0; row != 4; ++row)
            std::memcpy(&columns[col][row], right + 4 * row + col, sizeof(float));
    for (unsigned row = 0; row != 4; ++row)
        multiply_3dnow_row(output + 4 * row, left + 4 * row, columns);
    __asm__ volatile("femms" ::: "memory");
}

void __stdcall roll_x87(float* output, float angle) {
    float cosine, sine;
    // Keep the two hardware stores even when FSINCOS sets C2 without pushing cosine.
    __asm__ volatile("flds %2; fsincos; fstps %0; fstps %1"
                     : "=m"(cosine), "=m"(sine) : "m"(angle) : "st", "st(1)");
    const auto c = static_cast<long double>(cosine);
    output[0] = static_cast<float>(c);
    std::memcpy(output + 1, &sine, sizeof(sine));
    output[2] = 0.0f;
    output[3] = 0.0f;
    __asm__ volatile("flds %1; fchs; fstps %0"
                     : "=m"(output[4]) : "m"(sine) : "st", "memory");
    output[5] = static_cast<float>(c);
    for (unsigned i = 6; i != 16; ++i)
        output[i] = (i == 10 || i == 15) ? 1.0f : 0.0f;
}

struct OctantReduction {
    std::uint32_t octant;
    std::uint32_t reduced_angle;
};

[[clang::always_inline]] __attribute__((target("mmx")))
OctantReduction reduce_3dnow(std::uint32_t magnitude) {
    constexpr std::uint32_t four_over_pi = 0x3fa2f983;
    constexpr std::uint64_t reduction = 0xb97daa22bf490000;
    constexpr std::uint64_t pi_over_four = 0x3f490fdb3f490fdb;
    OctantReduction result;
    __asm__ volatile(
        "movd %[angle], %%mm0; movq %%mm0, %%mm1\n\t"
        "movd %[scale], %%mm2; pfmul %%mm2, %%mm0; pf2id %%mm0, %%mm0\n\t"
        "movd %%mm0, %[octant]; pi2fd %%mm0, %%mm0; punpckldq %%mm0, %%mm0\n\t"
        "pfmul %[reduction], %%mm0; pfadd %%mm0, %%mm1\n\t"
        "punpckhdq %%mm0, %%mm0; pfadd %%mm0, %%mm1; punpckldq %%mm1, %%mm1\n\t"
        "testl $1, %[octant]; jz 1f; pfsubr %[pi4], %%mm1\n\t"
        "1: movd %%mm1, %[reduced_angle]"
        : [octant] "=&r"(result.octant), [reduced_angle] "=m"(result.reduced_angle)
        : [angle] "m"(magnitude), [scale] "m"(four_over_pi), [reduction] "m"(reduction),
          [pi4] "m"(pi_over_four)
        : "cc", "mm0", "mm1", "mm2");
    return result;
}

[[clang::always_inline]] __attribute__((target("mmx")))
std::uint64_t polynomial_3dnow(std::uint32_t reduced_angle) {
    constexpr std::uint64_t one = 0x3f8000003f800000;
    constexpr std::uint64_t c0 = 0xbcc30c31bc924925;
    constexpr std::uint64_t c1 = 0xbd4ccccdbd088889;
    constexpr std::uint64_t c2 = 0xbe2aaaabbdaaaaab;
    constexpr std::uint64_t half_negative = 0xbf000000bf000000;
    std::uint64_t pair;
    __asm__ volatile(
        "movd %[angle], %%mm1; punpckldq %%mm1, %%mm1\n\t"
        "movq %[one], %%mm5; movq %%mm5, %%mm2; punpckldq %%mm1, %%mm2\n\t"
        "pfmul %%mm1, %%mm1\n\t"
        "movq %[c0], %%mm7; pfmul %%mm1, %%mm7; pfadd %%mm5, %%mm7\n\t"
        "movq %[c1], %%mm6; pfmul %%mm1, %%mm6; pfmul %%mm6, %%mm7; pfadd %%mm5, %%mm7\n\t"
        "movq %[c2], %%mm4; pfmul %%mm1, %%mm4; pfmul %%mm7, %%mm4; pfadd %%mm5, %%mm4\n\t"
        "movq %[negative_half], %%mm6; pfmul %%mm1, %%mm6; punpckldq %%mm5, %%mm6\n\t"
        "psrlq $32, %%mm5; pfmul %%mm6, %%mm4; pfadd %%mm5, %%mm4; pfmul %%mm2, %%mm4\n\t"
        "movq %%mm4, %[pair]"
        : [pair] "=m"(pair)
        : [angle] "m"(reduced_angle), [one] "m"(one), [c0] "m"(c0), [c1] "m"(c1), [c2] "m"(c2),
          [negative_half] "m"(half_negative)
        : "mm1", "mm2", "mm4", "mm5", "mm6", "mm7");
    return pair;
}

// 10083FE0: reduce into an octant, evaluate cosine/sine, then restore quadrant and sign.
[[clang::always_inline]] __attribute__((target("mmx")))
std::uint64_t sincos_3dnow(std::uint32_t angle) {
    const auto magnitude = angle & 0x7fffffffu;
    if (magnitude >= 0x46c90fdbu)
        return 0x3f800000u;
    const auto [octant, reduced_angle] = reduce_3dnow(magnitude);
    auto pair = polynomial_3dnow(reduced_angle);
    if ((octant ^ (octant >> 1)) & 1)
        pair = (pair << 32) | (pair >> 32);
    const auto sin_sign = (angle ^ (octant << 29)) & 0x80000000u;
    const auto cos_sign = ((octant << 29) ^ (octant << 30)) & 0x80000000u;
    return pair ^ (static_cast<std::uint64_t>(sin_sign) << 32) ^ cos_sign;
}

__attribute__((target("mmx")))
void __stdcall roll_3dnow(float* output, float angle) {
    __asm__ volatile("femms" ::: "memory");
    std::uint32_t bits;
    std::memcpy(&bits, &angle, sizeof(bits));
    const auto pair = sincos_3dnow(bits);
    const auto off_diagonal = ((pair << 32) | (pair >> 32)) ^ 0x80000000u;
    constexpr std::uint64_t zero = 0, one_zero = 0x3f800000u, zero_one = one_zero << 32;
    std::memcpy(output, &pair, 8);
    std::memcpy(output + 2, &zero, 8);
    std::memcpy(output + 6, &zero, 8);
    std::memcpy(output + 8, &zero, 8);
    std::memcpy(output + 10, &one_zero, 8);
    std::memcpy(output + 12, &zero, 8);
    std::memcpy(output + 14, &zero_one, 8);
    std::memcpy(output + 4, &off_diagonal, 8);
    __asm__ volatile("femms" ::: "memory");
}

bool ps_gp_disabled() {
    HKEY key;
    if (RegOpenKeyA(HKEY_LOCAL_MACHINE, "Software\\Microsoft\\Direct3D", &key) != ERROR_SUCCESS)
        return false;
    DWORD type = 0, value = 1, size = sizeof(value);
    const auto status = RegQueryValueExA(key, "DisableD3DXPSGP", nullptr, &type,
                                         reinterpret_cast<BYTE*>(&value), &size);
    RegCloseKey(key);
    return status == ERROR_SUCCESS && type == REG_DWORD && value == 1;
}

std::uint32_t cpu_features(unsigned base) {
    int registers[4];
    __cpuid(registers, static_cast<int>(base));
    if (static_cast<unsigned>(registers[0]) <= base)
        return 0;
    __cpuid(registers, static_cast<int>(base + 1));
    return static_cast<std::uint32_t>(registers[3]);
}

// 10065815 uses OS feature checks on NT, except for SSE2.
bool processor_supports(DWORD feature) {
    OSVERSIONINFOA version{};
    version.dwOSVersionInfoSize = sizeof(version);
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
    if (!GetVersionExA(&version))
        return false;
#pragma clang diagnostic pop
    if (version.dwPlatformId == VER_PLATFORM_WIN32_NT && feature != PF_XMMI64_INSTRUCTIONS_AVAILABLE)
        return IsProcessorFeaturePresent(feature) != 0;
    if (version.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS) {
        if (feature == PF_3DNOW_INSTRUCTIONS_AVAILABLE)
            return (cpu_features(0x80000000u) & 0x80000000u) != 0;
        if (version.dwMajorVersion < 4 || (version.dwMajorVersion == 4 &&
            (version.dwMinorVersion < 10 || (version.dwBuildNumber & 0xffffu) < 0x55du)))
            return false;
    } else if (version.dwPlatformId != VER_PLATFORM_WIN32_NT) {
        return false;
    }
    return (cpu_features(0) & (feature == PF_XMMI64_INSTRUCTIONS_AVAILABLE ? 1u << 26 : 1u << 25)) != 0;
}

using MatrixMultiply = void (__stdcall*)(float*, const float*, const float*);
using MatrixRoll = void (__stdcall*)(float*, float);
struct MatrixLanes {
    MatrixMultiply multiply;
    MatrixRoll roll;
};

constexpr MatrixLanes default_matrix_lanes{multiply_x87, roll_x87};
constexpr MatrixLanes psgp_matrix_lanes{multiply_psgp_x87, roll_x87};
constexpr MatrixLanes sse_matrix_lanes{multiply_sse, roll_x87};
constexpr MatrixLanes amd_matrix_lanes{multiply_3dnow, roll_3dnow};
std::atomic<const MatrixLanes*> matrix_lanes{nullptr};

// 100658C9(1) installs PSGP before checking DisableD3DXPSGP.
const MatrixLanes& initialize_matrix_lanes() {
    const MatrixLanes* starting = nullptr;
    if (!matrix_lanes.compare_exchange_strong(starting, &default_matrix_lanes)) return *starting;
    matrix_lanes.store(&psgp_matrix_lanes, std::memory_order_release);
    if (ps_gp_disabled()) return psgp_matrix_lanes;

    const MatrixLanes* selected = &psgp_matrix_lanes;
    if (processor_supports(PF_3DNOW_INSTRUCTIONS_AVAILABLE)) {
        // 10074855 can decline its overrides without falling through to SSE.
        if ((cpu_features(0) & (1u << 23)) && (cpu_features(0x80000000u) & (1u << 31)))
            selected = &amd_matrix_lanes;
    } else if (processor_supports(PF_XMMI64_INSTRUCTIONS_AVAILABLE) ||
               processor_supports(PF_XMMI_INSTRUCTIONS_AVAILABLE)) {
        selected = &sse_matrix_lanes;
    }
    matrix_lanes.store(selected, std::memory_order_release);
    return *selected;
}

} // namespace

DxgMathFamily dxg_math_family() {
    auto* lanes = matrix_lanes.load(std::memory_order_acquire);
    if (!lanes) lanes = &initialize_matrix_lanes();
    if (lanes == &sse_matrix_lanes) return DxgMathFamily::sse;
    if (lanes == &amd_matrix_lanes) return DxgMathFamily::amd_3dnow;
    return lanes == &psgp_matrix_lanes ? DxgMathFamily::psgp : DxgMathFamily::baseline;
}

void __stdcall dxg_traversal_multiply_matrix_10062724(float* output, const float* left, const float* right) {
    const auto* lanes = matrix_lanes.load(std::memory_order_acquire);
    (lanes ? lanes->multiply : initialize_matrix_lanes().multiply)(output, left, right);
}

void __stdcall dxg_traversal_roll_matrix_10063220(float* output, float angle) {
    if (const auto* lanes = matrix_lanes.load(std::memory_order_acquire)) {
        lanes->roll(output, angle);
    } else {
        const auto roll = initialize_matrix_lanes().roll;
        float forwarded;
        __asm__ volatile("flds %1; fstps %0" : "=m"(forwarded) : "m"(angle) : "st");
        roll(output, forwarded);
    }
}

} // namespace nr::graphics
