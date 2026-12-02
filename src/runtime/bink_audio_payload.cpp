#include "../core/x87_trig.h"

#include <windows.h>
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

#pragma STDC FENV_ACCESS ON

static_assert(__LDBL_MANT_DIG__ == 64);

namespace bink {

// 300173e0. The inverse transform replaces the spectral bins in place.
void __cdecl inverse_audio_transform_300173e0(std::int32_t samples, std::int32_t direction,
    float* bins, std::uint32_t* scratch, float* weights);

namespace {
using Word = std::uint32_t;
using Byte = std::uint8_t;
using Sample = std::int16_t;

struct FloatExceptionOperand {
    double value;
    Word reserved[2];
    Word format;
    Word padding;
};

struct FloatExceptionRecord {
    Word operation;
    Word cause;
    Word enabled;
    Word status;
    FloatExceptionOperand base;
    FloatExceptionOperand exponent;
    FloatExceptionOperand result;
};

static_assert(sizeof(FloatExceptionRecord) == 0x58);
static_assert(offsetof(FloatExceptionRecord, exponent) == 0x28);
static_assert(offsetof(FloatExceptionRecord, result) == 0x40);

std::uint16_t float_control() {
    const unsigned cw = _control87(0u, 0u);
    std::uint16_t word = 0;
    if (cw & _EM_INVALID) word |= 0x0001u;
    if (cw & _EM_DENORMAL) word |= 0x0002u;
    if (cw & _EM_ZERODIVIDE) word |= 0x0004u;
    if (cw & _EM_OVERFLOW) word |= 0x0008u;
    if (cw & _EM_UNDERFLOW) word |= 0x0010u;
    if (cw & _EM_INEXACT) word |= 0x0020u;
    switch (cw & _MCW_PC) {
    case _PC_24: break;
    case _PC_53: word |= 0x0200u; break;
    default: word |= 0x0300u; break;
    }
    switch (cw & _MCW_RC) {
    case _RC_DOWN: word |= 0x0400u; break;
    case _RC_UP: word |= 0x0800u; break;
    case _RC_CHOP: word |= 0x0c00u; break;
    default: break;
    }
    return word;
}

void float_control(std::uint16_t word) {
    unsigned cw = 0;
    if (word & 0x0001u) cw |= _EM_INVALID;
    if (word & 0x0002u) cw |= _EM_DENORMAL;
    if (word & 0x0004u) cw |= _EM_ZERODIVIDE;
    if (word & 0x0008u) cw |= _EM_OVERFLOW;
    if (word & 0x0010u) cw |= _EM_UNDERFLOW;
    if (word & 0x0020u) cw |= _EM_INEXACT;
    switch (word & 0x0300u) {
    case 0x0000u: cw |= _PC_24; break;
    case 0x0200u: cw |= _PC_53; break;
    default: cw |= _PC_64; break;
    }
    switch (word & 0x0c00u) {
    case 0x0400u: cw |= _RC_DOWN; break;
    case 0x0800u: cw |= _RC_UP; break;
    case 0x0c00u: cw |= _RC_CHOP; break;
    default: cw |= _RC_NEAR; break;
    }
    _control87(cw, _MCW_EM | _MCW_PC | _MCW_RC);
}

std::uint16_t float_status() {
    const unsigned sw = _status87();
    std::uint16_t word = 0;
    if (sw & _SW_INVALID) word |= 0x0001u;
    if (sw & _SW_DENORMAL) word |= 0x0002u;
    if (sw & _SW_ZERODIVIDE) word |= 0x0004u;
    if (sw & _SW_OVERFLOW) word |= 0x0008u;
    if (sw & _SW_UNDERFLOW) word |= 0x0010u;
    if (sw & _SW_INEXACT) word |= 0x0020u;
    return word;
}

constexpr Word exception_flags(Word x87) {
    return ((x87 & 0x01) << 4) | ((x87 & 0x04) << 1) | ((x87 & 0x08) >> 1) |
           ((x87 & 0x10) >> 3) | ((x87 & 0x20) >> 5);
}

// 3002E540 and 30030E2B. Power type 8 raises an inexact exception without matherr.
void __cdecl handle_audio_pow_inexact_3002e540(std::uint16_t* control,
        const double* exponent, double* result) {
    const auto original = *control;
    if ((original & 0x20u) != 0) return;
    const auto status = float_status();
    _clearfp();
    const auto precision = original & 0x0300u;
    FloatExceptionRecord record{};
    record.operation = (29u << 5) | ((original >> 10) & 3u) |
        (precision == 0 ? 8u : precision == 0x0200u ? 4u : 0u);
    record.cause = 1;
    record.enabled = exception_flags(~original);
    record.status = exception_flags(status);
    record.base.value = 10.0;
    record.exponent.value = *exponent;
    record.result.value = *result;
    record.base.format = record.exponent.format = record.result.format = 3; // Valid binary64.
    const ULONG_PTR address = reinterpret_cast<ULONG_PTR>(&record);
    RaiseException(EXCEPTION_FLT_INEXACT_RESULT, 0, 1, &address);

    Word updated = original;
    if (record.enabled & 0x10u) updated &= ~0x01u;
    if (record.enabled & 0x08u) updated &= ~0x04u;
    if (record.enabled & 0x04u) updated &= ~0x08u;
    if (record.enabled & 0x02u) updated &= ~0x10u;
    if (record.enabled & 0x01u) updated &= ~0x20u;
    updated = (updated & ~0x0c00u) | ((record.operation & 3u) << 10);
    switch ((record.operation >> 2) & 7u) {
    case 0: updated = (updated & ~0x0c00u) | 0x0300u; break;
    case 1: updated = (updated & ~0x0c00u) | 0x0200u; break;
    case 2: updated &= ~0x0c00u; break;
    }
    *control = static_cast<std::uint16_t>(updated);
    *result = record.result.value;
}

class PackedBits {
public:
    explicit PackedBits(const Byte* input) : next_(input) {}

    Word take(unsigned width) {
        Word bits = reservoir_;
        if (width > remaining_) {
            Word next;
            std::memcpy(&next, next_, sizeof(next));
            next_ += sizeof(next);
            bits |= next << remaining_;
            reservoir_ = next >> (width - remaining_);
            remaining_ += 32 - width;
        } else {
            reservoir_ >>= width;
            remaining_ -= width;
        }
        return bits & ((Word{1} << width) - 1);
    }

    const Byte* next_word() const { return next_; }

private:
    const Byte* next_;
    Word reservoir_ = 0;
    unsigned remaining_ = 0;
};

constexpr Byte run_units[]{2, 3, 4, 5, 6, 8, 9, 10, 11, 12, 13, 14, 15, 16, 32, 64};

// 3003e798. The last eight indices read into the adjacent native table.
constexpr std::uint64_t adjacent_multiplier_bits[]{
    0x0b0a030209080100, 0x0f0e07060d0c0504, 0x1f1e17161d1c1514, 0x2928212019181110,
    0x393831302b2a2322, 0x1b1a13123b3a3332, 0x2f2e27262d2c2524, 0x3f3e37363d3c3534,
};

constexpr std::uint64_t exponent_bits(unsigned index) {
    return index < 24 ? (std::uint64_t{1000} + index) << 52 : adjacent_multiplier_bits[index - 24];
}

// 3001bfe0. Keep the product on the x87 stack until the caller's float store.
void expand_packed_float_3001bfe0(Word packed, float* expanded) {
    const std::int32_t mantissa = (packed >> 5) & 0x077fffff;
    const std::uint64_t bits = exponent_bits(packed & 31);
    double multiplier;
    std::memcpy(&multiplier, &bits, sizeof(multiplier));
    const auto product = static_cast<long double>(mantissa) * multiplier;
    *expanded = static_cast<float>((packed & 0x10000000u) != 0 ? -product : product);
}

// 3001bcda / 3002c050. The base is always positive and the result is always normal.
void read_band_multiplier(std::int32_t code, float* multiplier) {
    constexpr float scale_step = 0.0664f;
    constexpr long double base = 10.0L;
    const auto exponent = static_cast<long double>(code) * scale_step;
    const volatile double saved_exponent = static_cast<double>(exponent);
    auto control = float_control();
    const auto working = static_cast<std::uint16_t>((control & 0x0300u) | 0x007fu);
    if (control != working) float_control(working);
    const long double log2 = exponent * static_cast<long double>(std::log2(static_cast<double>(base)));
    const auto product = nr2003::core::binding_exp2(log2);
    const volatile double saved_product = static_cast<double>(product);
    if ((control & 0x20u) == 0 && (float_status() & 0x20u) != 0) {
        double result = saved_product;
        const double argument = saved_exponent;
        handle_audio_pow_inexact_3002e540(&control, &argument, &result);
        float_control(control);
        *multiplier = static_cast<float>(result);
        return;
    }
    if (control != working) float_control(control);
    *multiplier = static_cast<float>(product);
}

Sample clamp_pcm(std::int32_t value) {
    return static_cast<Sample>((std::clamp)(value, -32768, 32767));
}

std::int32_t round_pcm(long double value) {
    return static_cast<std::int32_t>(std::llrint(static_cast<double>(value)));
}

// 3001c020. FISTP honors the caller's rounding mode before signed saturation.
void write_pcm_3001c020(Sample* pcm, const float* bins, float scale, Word samples) {
    const Word pairs = samples >> 1;
    for (Word pair = 0; pair < pairs; ++pair, bins += 2, pcm += 2) {
        const auto right = static_cast<long double>(bins[1]) * scale;
        const auto left = static_cast<long double>(bins[0]) * scale;
        const auto first = round_pcm(left);
        const auto second = round_pcm(right);
        pcm[0] = clamp_pcm(first);
        pcm[1] = clamp_pcm(second);
    }
    round_pcm(scale);
}

} // namespace

// 3001bc20
Word __cdecl decode_audio_payload_3001bc20(Word samples, float scale, Word* scratch,
    float* coefficients, Sample* pcm, const Byte* input, Word band_count, const Word* band_edges) {
    PackedBits bits(input);
    float bins[4096];
    Sample magnitudes[4096];
    float multipliers[25];
    expand_packed_float_3001bfe0(bits.take(29), bins);
    expand_packed_float_3001bfe0(bits.take(29), bins + 1);
    for (Word band = 0; band < band_count; ++band) {
        read_band_multiplier(bits.take(8), multipliers + band);
    }

    // 3001bd1b. A clear run flag covers eight bins. Other runs use the table.
    for (Word bin = 2; bin < samples;) {
        const Word units = bits.take(1) ? run_units[bits.take(4)] : 1;
        const Word end = (std::min)(bin + units * 8, samples);
        const unsigned width = bits.take(4);
        if (!width) {
            std::memset(magnitudes + bin, 0, (end - bin) * sizeof(Sample));
            bin = end;
            continue;
        }
        for (; bin < end; ++bin) {
            const Word magnitude = bits.take(width);
            magnitudes[bin] = static_cast<Sample>(magnitude && bits.take(1)
                ? -static_cast<std::int32_t>(magnitude) : static_cast<std::int32_t>(magnitude));
        }
    }

    // 3001bf1b. Each band edge counts pairs. Pair zero already holds floats.
    const Sample* quantized = magnitudes + 2;
    float* spectral = bins + 2;
    for (Word band = 0; band < band_count; ++band) {
        const float multiplier = multipliers[band];
        for (Word pair = band_edges[band]; pair < band_edges[band + 1]; ++pair) {
            if (!pair) continue;
            spectral[0] = static_cast<float>(static_cast<long double>(quantized[0]) * multiplier);
            spectral[1] = static_cast<float>(static_cast<long double>(quantized[1]) * multiplier);
            quantized += 2;
            spectral += 2;
        }
    }

    inverse_audio_transform_300173e0(samples, -1, bins, scratch, coefficients);
    write_pcm_3001c020(pcm, bins, scale, samples);
    // 3001bfc1. Return consumed bytes rounded up to a word boundary.
    return (reinterpret_cast<Word>(bits.next_word()) - reinterpret_cast<Word>(input)) & 0x1fffffff;
}

} // namespace bink
