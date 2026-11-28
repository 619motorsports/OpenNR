#include "../core/x87_trig.h"

#include <cstdint>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)
#pragma clang fp exceptions(strict)

namespace bink {
namespace {

using Wide = long double;
using SampleBits [[gnu::may_alias]] = std::uint32_t;
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

using nr2003::core::binding_atan;
using nr2003::core::binding_cos;
using nr2003::core::binding_sin;

// These volatile accesses retain the native reads and binary32 stores.
inline Wide load_sample(const volatile float& sample) {
    return static_cast<Wide>(sample);
}

inline void store_sample(volatile float& sample, Wide value) {
    sample = static_cast<float>(value);
}

inline Wide sum_samples(const volatile float& first, const volatile float& second) {
    const Wide left = load_sample(first);
    return left + load_sample(second);
}

inline Wide difference_samples(const volatile float& first, const volatile float& second) {
    const Wide left = load_sample(first);
    return left - load_sample(second);
}

// The coefficient spills and selected permutation lanes are copied as bits.
inline SampleBits load_sample_bits(const volatile float& sample) {
    return *reinterpret_cast<const volatile SampleBits*>(&sample);
}

inline void store_sample_bits(volatile float& sample, SampleBits value) {
    *reinterpret_cast<volatile SampleBits*>(&sample) = value;
}

// 0x30017520. The smaller complex tables follow the main table in descending size.
void build_complex_weights(int count, std::uint32_t* scratch, float* weights) {
    scratch[0] = static_cast<std::uint32_t>(count);
    scratch[1] = 1;
    if (count <= 2) return;

    int half = count >> 1;
    const Wide quarter_pi = binding_atan(1.0L, 1.0L);
    store_sample_bits(weights[0], 0x3f800000);
    const volatile float delta = static_cast<float>(quarter_pi / half);
    const volatile float diagonal = static_cast<float>(binding_cos(half * load_sample(delta)));
    store_sample_bits(weights[1], load_sample_bits(diagonal));

    if (half >= 4) {
        const Wide angle = load_sample(delta);
        store_sample(weights[2], 0.5L / binding_cos(angle + angle));
        store_sample(weights[3], 0.5L / binding_cos(load_sample(delta) * 6.0L));
    }
    for (int lane = 4; lane < half; lane += 4) {
        const Wide angle = lane * load_sample(delta);
        store_sample(weights[lane], binding_cos(angle));
        store_sample(weights[lane + 1], binding_sin(angle));
        const Wide triple_angle = angle * 3.0L;
        store_sample(weights[lane + 2], binding_cos(triple_angle));
        store_sample(weights[lane + 3], binding_sin(triple_angle));
    }

    while (half > 2) {
        float* const next = weights + half;
        half >>= 1;
        store_sample_bits(next[0], 0x3f800000);
        store_sample(next[1], load_sample(diagonal));
        if (half >= 4) {
            const Wide triple_cosine = load_sample(weights[6]);
            store_sample(next[2], 0.5L / load_sample(weights[4]));
            store_sample(next[3], 0.5L / triple_cosine);
            for (int lane = 4; lane < half; lane += 4) {
                const int parent = 2 * lane;
                const SampleBits triple_cosine_bits = load_sample_bits(weights[parent + 2]);
                const Wide sine = load_sample(weights[parent + 1]);
                const Wide cosine = load_sample(weights[parent]);
                const SampleBits triple_sine_bits = load_sample_bits(weights[parent + 3]);
                store_sample(next[lane], cosine);
                store_sample(next[lane + 1], sine);
                store_sample_bits(next[lane + 2], triple_cosine_bits);
                store_sample_bits(next[lane + 3], triple_sine_bits);
            }
        }
        weights = next;
    }
}

// 0x30017680. The midpoint uses the unrounded cosine, not the stored c[0].
void build_real_weights(int count, std::uint32_t* scratch, float* coefficients) {
    scratch[1] = static_cast<std::uint32_t>(count);
    if (count <= 1) return;

    const int half = count >> 1;
    const Wide quarter_pi = binding_atan(1.0L, 1.0L);
    const volatile float delta = static_cast<float>(quarter_pi / half);
    const Wide diagonal = binding_cos(half * load_sample(delta));
    store_sample(coefficients[0], diagonal);
    store_sample(coefficients[half], diagonal * 0.5L);
    for (int lane = 1; lane < half; ++lane) {
        const Wide angle = lane * load_sample(delta);
        store_sample(coefficients[lane], binding_cos(angle) * 0.5L);
        store_sample(coefficients[count - lane], binding_sin(angle) * 0.5L);
    }
}

// 0x3001b950
void mix_real_inverse(int samples, float* bins, int count, const float* coefficients) {
    const int half = samples >> 1;
    const int step = (2 * count) / half;
    for (int lane = 2, k = step; lane < half; lane += 2, k += step) {
        float* const low = bins + lane;
        float* const high = bins + samples - lane;
        const Wide real_gain = 0.5L - load_sample(coefficients[count - k]);
        const Wide imag_gain = load_sample(coefficients[k]);
        const Wide real_gap = difference_samples(low[0], high[0]);
        const Wide imag_sum = sum_samples(high[1], low[1]);
        const Wide real_cross = imag_sum * imag_gain;
        const volatile float real_correction = static_cast<float>(real_cross + real_gap * real_gain);
        const Wide imag_direct = real_gain * imag_sum;
        const Wide imag_correction = imag_direct - real_gap * imag_gain;
        store_sample(low[0], difference_samples(low[0], real_correction));
        store_sample(low[1], load_sample(low[1]) - imag_correction);
        store_sample(high[0], sum_samples(real_correction, high[0]));
        store_sample(high[1], load_sample(high[1]) - imag_correction);
    }
}

// 0x3001b890
void mix_real_forward(int samples, float* bins, int count, const float* coefficients) {
    const int half = samples >> 1;
    const int step = (2 * count) / half;
    for (int lane = 2, k = step; lane < half; lane += 2, k += step) {
        float* const low = bins + lane;
        float* const high = bins + samples - lane;
        const Wide real_gain = 0.5L - load_sample(coefficients[count - k]);
        const Wide imag_gain = load_sample(coefficients[k]);
        const Wide real_gap = difference_samples(low[0], high[0]);
        const Wide imag_sum = sum_samples(high[1], low[1]);
        const Wide real_direct = real_gap * real_gain;
        const volatile float real_correction = static_cast<float>(real_direct - imag_sum * imag_gain);
        const Wide imag_cross = real_gap * imag_gain;
        const Wide imag_correction = imag_cross + imag_sum * real_gain;
        store_sample(low[0], difference_samples(low[0], real_correction));
        store_sample(low[1], load_sample(low[1]) - imag_correction);
        store_sample(high[0], sum_samples(real_correction, high[0]));
        store_sample(high[1], load_sample(high[1]) - imag_correction);
    }
}

template <bool Conjugate>
inline void exchange_pair(float* left, float* right) {
    const Wide left_real = load_sample(left[0]);
    const Wide left_imag = load_sample(left[1]);
    const volatile float saved_imag = static_cast<float>(Conjugate ? -left_imag : left_imag);
    const Wide right_imag = Conjugate ? -load_sample(right[1]) : load_sample(right[1]);
    const Wide right_real = load_sample(right[0]);
    store_sample(left[0], right_real);
    store_sample(left[1], right_imag);
    store_sample(right[0], left_real);
    store_sample(right[1], load_sample(saved_imag));
}

inline void conjugate_pair(float* pair) {
    store_sample(pair[1], -load_sample(pair[1]));
}

// 0x30017970 (forward), 0x30017bf0 (inverse).
template <bool Conjugate>
void bit_reverse(int samples, std::uint32_t* scratch, float* bins) {
    int span = samples;
    int groups = 1;
    scratch[0] = 0;
    while (8 * groups < span) {
        span >>= 1;
        for (int j = 0; j < groups; ++j) scratch[groups + j] = scratch[j] + span;
        groups *= 2;
    }
    const int step = 2 * groups;
    if (span == 8 * groups) {
        for (int k = 0; k < groups; ++k) {
            for (int j = 0; j < k; ++j) {
                float* const left = bins + 2 * j + scratch[k];
                float* const right = bins + 2 * k + scratch[j];
                exchange_pair<Conjugate>(left, right);
                exchange_pair<Conjugate>(left + step, right + 2 * step);
                exchange_pair<Conjugate>(left + 2 * step, right + step);
                exchange_pair<Conjugate>(left + 3 * step, right + 3 * step);
            }
            float* const diagonal = bins + 2 * k + scratch[k];
            if constexpr (Conjugate) conjugate_pair(diagonal);
            exchange_pair<Conjugate>(diagonal + step, diagonal + 2 * step);
            if constexpr (Conjugate) conjugate_pair(diagonal + 3 * step);
        }
    } else {
        if constexpr (Conjugate) {
            conjugate_pair(bins);
            conjugate_pair(bins + step);
        }
        for (int k = 1; k < groups; ++k) {
            for (int j = 0; j < k; ++j) {
                float* const left = bins + 2 * j + scratch[k];
                float* const right = bins + 2 * k + scratch[j];
                exchange_pair<Conjugate>(left, right);
                exchange_pair<Conjugate>(left + step, right + step);
            }
            if constexpr (Conjugate) {
                float* const diagonal = bins + 2 * k + scratch[k];
                conjugate_pair(diagonal);
                conjugate_pair(diagonal + step);
            }
        }
    }
}

// 0x30017ed0
void reorder_forward_16(float* bins) {
    // Apply the fixed 16-point forward permutation in place.
    const Wide real_1 = load_sample(bins[2]);
    const Wide real_2 = load_sample(bins[4]);
    const Wide real_8 = load_sample(bins[16]);
    volatile float imag_1;
    store_sample_bits(imag_1, load_sample_bits(bins[3]));
    store_sample(bins[2], real_8);
    const Wide imag_8 = load_sample(bins[17]);
    volatile float imag_2;
    store_sample_bits(imag_2, load_sample_bits(bins[5]));
    store_sample(bins[3], imag_8);
    const Wide real_4 = load_sample(bins[8]);
    volatile float real_3;
    store_sample_bits(real_3, load_sample_bits(bins[6]));
    store_sample(bins[4], real_4);
    const Wide imag_4 = load_sample(bins[9]);
    volatile float imag_3;
    store_sample_bits(imag_3, load_sample_bits(bins[7]));
    store_sample(bins[5], imag_4);
    const Wide real_12 = load_sample(bins[24]);
    volatile float real_5;
    store_sample_bits(real_5, load_sample_bits(bins[10]));
    store_sample(bins[6], real_12);
    const Wide imag_12 = load_sample(bins[25]);
    volatile float imag_5;
    store_sample_bits(imag_5, load_sample_bits(bins[11]));
    store_sample(bins[7], imag_12);
    volatile float real_7;
    store_sample_bits(real_7, load_sample_bits(bins[14]));
    store_sample(bins[8], real_2);
    const Wide real_10 = load_sample(bins[20]);
    volatile float imag_7;
    store_sample_bits(imag_7, load_sample_bits(bins[15]));
    store_sample(bins[10], real_10);
    const Wide imag_10 = load_sample(bins[21]);
    volatile float real_11;
    store_sample_bits(real_11, load_sample_bits(bins[22]));
    store_sample(bins[11], imag_10);
    const Wide real_14 = load_sample(bins[28]);
    volatile float imag_11;
    store_sample_bits(imag_11, load_sample_bits(bins[23]));
    store_sample(bins[14], real_14);
    const Wide imag_14 = load_sample(bins[29]);
    store_sample_bits(bins[9], load_sample_bits(imag_2));
    store_sample_bits(bins[17], load_sample_bits(imag_1));
    store_sample(bins[15], imag_14);
    store_sample_bits(bins[20], load_sample_bits(real_5));
    store_sample(bins[16], real_1);
    const Wide real_13 = load_sample(bins[26]);
    store_sample_bits(bins[21], load_sample_bits(imag_5));
    store_sample_bits(bins[24], load_sample_bits(real_3));
    store_sample_bits(bins[25], load_sample_bits(imag_3));
    store_sample(bins[22], real_13);
    const Wide imag_13 = load_sample(bins[27]);
    store_sample_bits(bins[26], load_sample_bits(real_11));
    store_sample_bits(bins[27], load_sample_bits(imag_11));
    store_sample(bins[23], imag_13);
    store_sample_bits(bins[28], load_sample_bits(real_7));
    store_sample_bits(bins[29], load_sample_bits(imag_7));
}

// 0x30017fc0
void reorder_inverse_16(float* bins) {
    // Apply the fixed 16-point inverse permutation in place.
    const Wide real_1 = load_sample(bins[2]);
    const Wide real_3 = load_sample(bins[6]);
    const Wide real_15 = load_sample(bins[30]);
    volatile float imag_1;
    store_sample_bits(imag_1, load_sample_bits(bins[3]));
    store_sample(bins[2], real_15);
    const Wide imag_15 = load_sample(bins[31]);
    volatile float real_2;
    store_sample_bits(real_2, load_sample_bits(bins[4]));
    store_sample(bins[3], imag_15);
    const Wide real_7 = load_sample(bins[14]);
    volatile float imag_2;
    store_sample_bits(imag_2, load_sample_bits(bins[5]));
    store_sample(bins[4], real_7);
    const Wide imag_7 = load_sample(bins[15]);
    volatile float imag_3;
    store_sample_bits(imag_3, load_sample_bits(bins[7]));
    store_sample(bins[5], imag_7);
    const Wide real_11 = load_sample(bins[22]);
    volatile float real_4;
    store_sample_bits(real_4, load_sample_bits(bins[8]));
    store_sample(bins[6], real_11);
    const Wide imag_11 = load_sample(bins[23]);
    volatile float imag_4;
    store_sample_bits(imag_4, load_sample_bits(bins[9]));
    store_sample(bins[7], imag_11);
    volatile float real_5;
    store_sample_bits(real_5, load_sample_bits(bins[10]));
    store_sample(bins[8], real_3);
    const Wide real_13 = load_sample(bins[26]);
    volatile float imag_5;
    store_sample_bits(imag_5, load_sample_bits(bins[11]));
    store_sample(bins[10], real_13);
    const Wide imag_13 = load_sample(bins[27]);
    volatile float real_6;
    store_sample_bits(real_6, load_sample_bits(bins[12]));
    store_sample(bins[11], imag_13);
    const Wide real_9 = load_sample(bins[18]);
    volatile float imag_6;
    store_sample_bits(imag_6, load_sample_bits(bins[13]));
    store_sample(bins[14], real_9);
    const Wide imag_9 = load_sample(bins[19]);
    volatile float real_8;
    store_sample_bits(real_8, load_sample_bits(bins[16]));
    volatile float imag_8;
    store_sample_bits(imag_8, load_sample_bits(bins[17]));
    store_sample(bins[15], imag_9);
    volatile float real_10;
    store_sample_bits(real_10, load_sample_bits(bins[20]));
    store_sample(bins[16], real_1);
    const Wide real_14 = load_sample(bins[28]);
    volatile float imag_10;
    store_sample_bits(imag_10, load_sample_bits(bins[21]));
    volatile float real_12;
    store_sample_bits(real_12, load_sample_bits(bins[24]));
    volatile float imag_12;
    store_sample_bits(imag_12, load_sample_bits(bins[25]));
    store_sample(bins[18], real_14);
    const Wide imag_14 = load_sample(bins[29]);
    store_sample_bits(bins[9], load_sample_bits(imag_3));
    store_sample_bits(bins[12], load_sample_bits(real_5));
    store_sample(bins[19], imag_14);
    store_sample_bits(bins[13], load_sample_bits(imag_5));
    store_sample_bits(bins[17], load_sample_bits(imag_1));
    store_sample_bits(bins[20], load_sample_bits(real_6));
    store_sample_bits(bins[21], load_sample_bits(imag_6));
    store_sample_bits(bins[22], load_sample_bits(real_10));
    store_sample_bits(bins[23], load_sample_bits(imag_10));
    store_sample_bits(bins[24], load_sample_bits(real_2));
    store_sample_bits(bins[25], load_sample_bits(imag_2));
    store_sample_bits(bins[26], load_sample_bits(real_12));
    store_sample_bits(bins[27], load_sample_bits(imag_12));
    store_sample_bits(bins[28], load_sample_bits(real_4));
    store_sample_bits(bins[29], load_sample_bits(imag_4));
    store_sample_bits(bins[30], load_sample_bits(real_8));
    store_sample_bits(bins[31], load_sample_bits(imag_8));
}

// 0x30018100
void reorder_forward_8(float* bins) {
    // Apply the fixed eight-point forward permutation in place.
    const Wide real_1 = load_sample(bins[2]);
    store_sample(bins[2], load_sample(bins[8]));
    const Wide imag_4 = load_sample(bins[9]);
    volatile float imag_1;
    store_sample_bits(imag_1, load_sample_bits(bins[3]));
    store_sample(bins[3], imag_4);
    const Wide real_6 = load_sample(bins[12]);
    volatile float real_3;
    store_sample_bits(real_3, load_sample_bits(bins[6]));
    store_sample(bins[6], real_6);
    const Wide imag_6 = load_sample(bins[13]);
    volatile float imag_3;
    store_sample_bits(imag_3, load_sample_bits(bins[7]));
    store_sample(bins[7], imag_6);
    store_sample_bits(bins[9], load_sample_bits(imag_1));
    store_sample(bins[8], real_1);
    store_sample_bits(bins[12], load_sample_bits(real_3));
    store_sample_bits(bins[13], load_sample_bits(imag_3));
}

// 0x30018160
void reorder_inverse_8(float* bins) {
    // Apply the fixed eight-point inverse permutation in place.
    const Wide real_1 = load_sample(bins[2]);
    store_sample(bins[2], load_sample(bins[14]));
    const Wide imag_7 = load_sample(bins[15]);
    volatile float imag_1;
    store_sample_bits(imag_1, load_sample_bits(bins[3]));
    store_sample(bins[3], imag_7);
    const Wide real_3 = load_sample(bins[6]);
    volatile float real_2;
    store_sample_bits(real_2, load_sample_bits(bins[4]));
    store_sample(bins[4], real_3);
    const Wide imag_3 = load_sample(bins[7]);
    volatile float imag_2;
    store_sample_bits(imag_2, load_sample_bits(bins[5]));
    store_sample(bins[5], imag_3);
    const Wide real_5 = load_sample(bins[10]);
    volatile float real_4;
    store_sample_bits(real_4, load_sample_bits(bins[8]));
    store_sample(bins[6], real_5);
    const Wide imag_5 = load_sample(bins[11]);
    volatile float imag_4;
    store_sample_bits(imag_4, load_sample_bits(bins[9]));
    store_sample(bins[7], imag_5);
    store_sample_bits(bins[9], load_sample_bits(imag_1));
    store_sample(bins[8], real_1);
    const Wide real_6 = load_sample(bins[12]);
    store_sample_bits(bins[12], load_sample_bits(real_2));
    store_sample(bins[10], real_6);
    const Wide imag_6 = load_sample(bins[13]);
    store_sample_bits(bins[13], load_sample_bits(imag_2));
    store_sample(bins[11], imag_6);
    store_sample_bits(bins[14], load_sample_bits(real_4));
    store_sample_bits(bins[15], load_sample_bits(imag_4));
}

// 0x3001a560
void finish_16_primary(float* bins, const float* weights) {
    const Wide diagonal = load_sample(weights[1]);
    const Wide weighted_weight_2 = diagonal * load_sample(weights[2]);
    const Wide odd_rotation = weighted_weight_2 + load_sample(weights[2]);

    // Form the four split-radix subgroups.
    const Wide real_sum_0_8 = sum_samples(bins[0], bins[16]);
    const volatile float imag_sum_0_8 = static_cast<float>(sum_samples(bins[1], bins[17]));
    const volatile float real_difference_0_8 = static_cast<float>(difference_samples(bins[0], bins[16]));
    const volatile float imag_difference_0_8 = static_cast<float>(difference_samples(bins[1], bins[17]));
    const Wide real_sum_12_4 = sum_samples(bins[24], bins[8]);
    const volatile float imag_sum_4_12 = static_cast<float>(sum_samples(bins[9], bins[25]));
    const volatile float real_difference_4_12 = static_cast<float>(difference_samples(bins[8], bins[24]));
    const volatile float imag_difference_4_12 = static_cast<float>(difference_samples(bins[9], bins[25]));
    const volatile float real_sum_12_0 = static_cast<float>(real_sum_12_4 + real_sum_0_8);
    const volatile float imag_sum_4_0 = static_cast<float>(sum_samples(imag_sum_4_12, imag_sum_0_8));
    const volatile float real_difference_0_12 = static_cast<float>(real_sum_0_8 - real_sum_12_4);
    const volatile float imag_difference_0_4 = static_cast<float>(difference_samples(imag_sum_0_8, imag_sum_4_12));
    const volatile float difference_real_difference_0 = static_cast<float>(difference_samples(real_difference_0_8, imag_difference_4_12));
    const volatile float sum_real_difference_4 = static_cast<float>(sum_samples(real_difference_4_12, imag_difference_0_8));
    const volatile float sum_imag_difference_4 = static_cast<float>(sum_samples(imag_difference_4_12, real_difference_0_8));
    const volatile float difference_imag_difference_0 = static_cast<float>(difference_samples(imag_difference_0_8, real_difference_4_12));

    // First rotated lane.
    const Wide real_sum_9_1 = sum_samples(bins[18], bins[2]);
    const volatile float imag_sum_1_9 = static_cast<float>(sum_samples(bins[3], bins[19]));
    const volatile float real_difference_1_9 = static_cast<float>(difference_samples(bins[2], bins[18]));
    const volatile float imag_difference_1_9 = static_cast<float>(difference_samples(bins[3], bins[19]));
    const Wide real_sum_13_5 = sum_samples(bins[26], bins[10]);
    const volatile float imag_sum_5_13 = static_cast<float>(sum_samples(bins[11], bins[27]));
    const volatile float real_difference_5_13 = static_cast<float>(difference_samples(bins[10], bins[26]));
    const volatile float imag_difference_5_13 = static_cast<float>(difference_samples(bins[11], bins[27]));
    const volatile float real_sum_13_9 = static_cast<float>(real_sum_13_5 + real_sum_9_1);
    const volatile float imag_sum_5_1 = static_cast<float>(sum_samples(imag_sum_5_13, imag_sum_1_9));
    const volatile float real_difference_9_13 = static_cast<float>(real_sum_9_1 - real_sum_13_5);
    const volatile float imag_difference_1_5 = static_cast<float>(difference_samples(imag_sum_1_9, imag_sum_5_13));
    const Wide difference_real_difference_1 = difference_samples(real_difference_1_9, imag_difference_5_13);
    const Wide sum_real_difference_5 = sum_samples(real_difference_5_13, imag_difference_1_9);
    const Wide product_difference_real_difference = difference_real_difference_1 * odd_rotation;
    const volatile float real_difference_1_5 = static_cast<float>(product_difference_real_difference - (sum_real_difference_5 * weighted_weight_2));
    const Wide product_sum_real_difference = sum_real_difference_5 * odd_rotation;
    const volatile float real_sum_5_1 = static_cast<float>(product_sum_real_difference + (difference_real_difference_1 * weighted_weight_2));
    const Wide sum_imag_difference_5 = sum_samples(imag_difference_5_13, real_difference_1_9);
    const Wide difference_imag_difference_1 = difference_samples(imag_difference_1_9, real_difference_5_13);
    const Wide product_sum_imag_difference = sum_imag_difference_5 * weighted_weight_2;
    const volatile float imag_difference_5_1 = static_cast<float>(product_sum_imag_difference - (difference_imag_difference_1 * odd_rotation));
    const Wide product_sum_imag_difference_2 = sum_imag_difference_5 * odd_rotation;
    const volatile float imag_sum_5_1_2 = static_cast<float>(product_sum_imag_difference_2 + (difference_imag_difference_1 * weighted_weight_2));

    // Diagonal lane.
    const Wide real_sum_10_2 = sum_samples(bins[20], bins[4]);
    const volatile float imag_sum_2_10 = static_cast<float>(sum_samples(bins[5], bins[21]));
    const volatile float real_difference_2_10 = static_cast<float>(difference_samples(bins[4], bins[20]));
    const volatile float imag_difference_2_10 = static_cast<float>(difference_samples(bins[5], bins[21]));
    const Wide real_sum_14_6 = sum_samples(bins[28], bins[12]);
    const volatile float imag_sum_6_14 = static_cast<float>(sum_samples(bins[13], bins[29]));
    const volatile float real_difference_6_14 = static_cast<float>(difference_samples(bins[12], bins[28]));
    const volatile float imag_difference_6_14 = static_cast<float>(difference_samples(bins[13], bins[29]));
    const volatile float real_sum_14_10 = static_cast<float>(real_sum_14_6 + real_sum_10_2);
    const volatile float imag_sum_6_2 = static_cast<float>(sum_samples(imag_sum_6_14, imag_sum_2_10));
    const volatile float real_difference_10_14 = static_cast<float>(real_sum_10_2 - real_sum_14_6);
    const volatile float imag_difference_2_6 = static_cast<float>(difference_samples(imag_sum_2_10, imag_sum_6_14));
    const Wide difference_real_difference_2 = difference_samples(real_difference_2_10, imag_difference_6_14);
    const Wide sum_real_difference_6 = sum_samples(real_difference_6_14, imag_difference_2_10);
    const volatile float weighted_real_difference_2_6 = static_cast<float>((difference_real_difference_2 - sum_real_difference_6) * diagonal);
    const volatile float weighted_real_sum_6_2 = static_cast<float>((sum_real_difference_6 + difference_real_difference_2) * diagonal);
    const Wide sum_imag_difference_6 = sum_samples(imag_difference_6_14, real_difference_2_10);
    const Wide difference_imag_difference_2 = difference_samples(imag_difference_2_10, real_difference_6_14);
    const volatile float weighted_imag_sum_2_6 = static_cast<float>((difference_imag_difference_2 + sum_imag_difference_6) * diagonal);
    const volatile float weighted_imag_difference_2_6 = static_cast<float>((difference_imag_difference_2 - sum_imag_difference_6) * diagonal);

    // Second rotated lane.
    const Wide real_sum_3_11 = sum_samples(bins[6], bins[22]);
    const volatile float imag_sum_11_3 = static_cast<float>(sum_samples(bins[23], bins[7]));
    const volatile float real_difference_3_11 = static_cast<float>(difference_samples(bins[6], bins[22]));
    const volatile float imag_difference_3_11 = static_cast<float>(difference_samples(bins[7], bins[23]));
    const Wide real_sum_7_15 = sum_samples(bins[14], bins[30]);
    const volatile float imag_sum_15_7 = static_cast<float>(sum_samples(bins[31], bins[15]));
    const volatile float real_difference_7_15 = static_cast<float>(difference_samples(bins[14], bins[30]));
    const volatile float imag_difference_7_15 = static_cast<float>(difference_samples(bins[15], bins[31]));
    const volatile float real_sum_7_3 = static_cast<float>(real_sum_7_15 + real_sum_3_11);
    const volatile float imag_sum_15_11 = static_cast<float>(sum_samples(imag_sum_15_7, imag_sum_11_3));
    const volatile float real_difference_3_7 = static_cast<float>(real_sum_3_11 - real_sum_7_15);
    const volatile float imag_difference_11_15 = static_cast<float>(difference_samples(imag_sum_11_3, imag_sum_15_7));
    const Wide difference_real_difference_3 = difference_samples(real_difference_3_11, imag_difference_7_15);
    const Wide sum_real_difference_7 = sum_samples(real_difference_7_15, imag_difference_3_11);
    const Wide product_difference_real_difference_2 = difference_real_difference_3 * weighted_weight_2;
    const volatile float real_difference_3_7_2 = static_cast<float>(product_difference_real_difference_2 - (sum_real_difference_7 * odd_rotation));
    const Wide product_difference_real_difference_3 = difference_real_difference_3 * odd_rotation;
    const volatile float real_sum_3_7 = static_cast<float>(product_difference_real_difference_3 + (sum_real_difference_7 * weighted_weight_2));
    const Wide sum_imag_difference_7 = sum_samples(imag_difference_7_15, real_difference_3_11);
    const Wide difference_imag_difference_3 = difference_samples(imag_difference_3_11, real_difference_7_15);
    const Wide product_sum_imag_difference_3 = sum_imag_difference_7 * odd_rotation;
    const volatile float imag_difference_7_3 = static_cast<float>(product_sum_imag_difference_3 - (difference_imag_difference_3 * weighted_weight_2));
    const Wide product_difference_imag_difference = difference_imag_difference_3 * odd_rotation;
    const Wide imag_sum_3_7 = product_difference_imag_difference + (sum_imag_difference_7 * weighted_weight_2);
    const volatile float imag_difference_4_2 = static_cast<float>(difference_samples(sum_imag_difference_4, weighted_imag_sum_2_6));
    const volatile float imag_difference_0_2 = static_cast<float>(difference_samples(difference_imag_difference_0, weighted_imag_difference_2_6));
    const volatile float imag_sum_2_4 = static_cast<float>(sum_samples(weighted_imag_sum_2_6, sum_imag_difference_4));
    const volatile float imag_sum_2_0 = static_cast<float>(sum_samples(weighted_imag_difference_2_6, difference_imag_difference_0));
    const volatile float imag_difference_5_7 = static_cast<float>(difference_samples(imag_difference_5_1, imag_difference_7_3));
    const volatile float imag_difference_5_3 = static_cast<float>(load_sample(imag_sum_5_1_2) - imag_sum_3_7);
    const volatile float imag_sum_7_5 = static_cast<float>(sum_samples(imag_difference_7_3, imag_difference_5_1));
    const Wide imag_sum_3_5 = imag_sum_3_7 + load_sample(imag_sum_5_1_2);

    // Finish the two rotated quarters.
    store_sample(bins[24], sum_samples(imag_difference_5_7, imag_difference_4_2));
    store_sample(bins[25], sum_samples(imag_difference_5_3, imag_difference_0_2));
    store_sample(bins[26], difference_samples(imag_difference_4_2, imag_difference_5_7));
    store_sample(bins[27], difference_samples(imag_difference_0_2, imag_difference_5_3));
    store_sample(bins[28], load_sample(imag_sum_2_4) - imag_sum_3_5);
    store_sample(bins[29], sum_samples(imag_sum_7_5, imag_sum_2_0));
    store_sample(bins[30], imag_sum_3_5 + load_sample(imag_sum_2_4));
    store_sample(bins[31], difference_samples(imag_sum_2_0, imag_sum_7_5));
    const Wide real_sum_2_0 = sum_samples(weighted_real_difference_2_6, difference_real_difference_0);
    const volatile float real_sum_6_4 = static_cast<float>(sum_samples(weighted_real_sum_6_2, sum_real_difference_4));
    const volatile float real_difference_0_2 = static_cast<float>(difference_samples(difference_real_difference_0, weighted_real_difference_2_6));
    const volatile float real_difference_4_6 = static_cast<float>(difference_samples(sum_real_difference_4, weighted_real_sum_6_2));
    const Wide real_sum_3_1 = sum_samples(real_difference_3_7_2, real_difference_1_5);
    const volatile float real_sum_3_5 = static_cast<float>(sum_samples(real_sum_3_7, real_sum_5_1));
    const volatile float real_difference_1_3 = static_cast<float>(difference_samples(real_difference_1_5, real_difference_3_7_2));
    const volatile float real_difference_5_3 = static_cast<float>(difference_samples(real_sum_5_1, real_sum_3_7));
    store_sample(bins[16], real_sum_3_1 + real_sum_2_0);
    store_sample(bins[17], sum_samples(real_sum_3_5, real_sum_6_4));
    store_sample(bins[18], real_sum_2_0 - real_sum_3_1);
    store_sample(bins[19], difference_samples(real_sum_6_4, real_sum_3_5));
    store_sample(bins[20], difference_samples(real_difference_0_2, real_difference_5_3));
    store_sample(bins[21], sum_samples(real_difference_1_3, real_difference_4_6));
    store_sample(bins[22], sum_samples(real_difference_5_3, real_difference_0_2));
    store_sample(bins[23], difference_samples(real_difference_4_6, real_difference_1_3));
    const Wide difference_real_difference_9 = difference_samples(real_difference_9_13, imag_difference_11_15);
    const Wide sum_real_difference_3 = sum_samples(real_difference_3_7, imag_difference_1_5);
    const volatile float weighted_real_difference_9_3 = static_cast<float>((difference_real_difference_9 - sum_real_difference_3) * diagonal);
    const volatile float weighted_real_sum_3_9 = static_cast<float>((sum_real_difference_3 + difference_real_difference_9) * diagonal);
    const Wide sum_imag_difference_11 = sum_samples(imag_difference_11_15, real_difference_9_13);
    const Wide difference_imag_difference_1_2 = difference_samples(imag_difference_1_5, real_difference_3_7);
    const volatile float weighted_imag_difference_11_1 = static_cast<float>((sum_imag_difference_11 - difference_imag_difference_1_2) * diagonal);
    const Wide weighted_imag_sum_1_11 = diagonal * (difference_imag_difference_1_2 + sum_imag_difference_11);
    const Wide difference_real_difference_0_2 = difference_samples(real_difference_0_12, imag_difference_2_6);
    const volatile float sum_real_difference_10 = static_cast<float>(sum_samples(real_difference_10_14, imag_difference_0_4));
    const volatile float sum_imag_difference_2 = static_cast<float>(sum_samples(imag_difference_2_6, real_difference_0_12));
    const volatile float difference_imag_difference_0_2 = static_cast<float>(difference_samples(imag_difference_0_4, real_difference_10_14));

    // Finish the two unrotated quarters.
    store_sample(bins[8], load_sample(weighted_real_difference_9_3) + difference_real_difference_0_2);
    store_sample(bins[9], sum_samples(weighted_real_sum_3_9, sum_real_difference_10));
    store_sample(bins[10], difference_real_difference_0_2 - load_sample(weighted_real_difference_9_3));
    store_sample(bins[11], difference_samples(sum_real_difference_10, weighted_real_sum_3_9));
    store_sample(bins[12], load_sample(sum_imag_difference_2) - weighted_imag_sum_1_11);
    store_sample(bins[13], sum_samples(weighted_imag_difference_11_1, difference_imag_difference_0_2));
    store_sample(bins[14], weighted_imag_sum_1_11 + load_sample(sum_imag_difference_2));
    store_sample(bins[15], difference_samples(difference_imag_difference_0_2, weighted_imag_difference_11_1));
    const Wide real_sum_14_12 = sum_samples(real_sum_14_10, real_sum_12_0);
    const volatile float imag_sum_6_4 = static_cast<float>(sum_samples(imag_sum_6_2, imag_sum_4_0));
    const volatile float real_difference_12_14 = static_cast<float>(difference_samples(real_sum_12_0, real_sum_14_10));
    const volatile float imag_difference_4_6 = static_cast<float>(difference_samples(imag_sum_4_0, imag_sum_6_2));
    const Wide real_sum_7_13 = sum_samples(real_sum_7_3, real_sum_13_9);
    const volatile float imag_sum_15_5 = static_cast<float>(sum_samples(imag_sum_15_11, imag_sum_5_1));
    const volatile float real_difference_13_7 = static_cast<float>(difference_samples(real_sum_13_9, real_sum_7_3));
    const volatile float imag_difference_5_15 = static_cast<float>(difference_samples(imag_sum_5_1, imag_sum_15_11));
    store_sample(bins[0], real_sum_7_13 + real_sum_14_12);
    store_sample(bins[1], sum_samples(imag_sum_15_5, imag_sum_6_4));
    store_sample(bins[2], real_sum_14_12 - real_sum_7_13);
    store_sample(bins[3], difference_samples(imag_sum_6_4, imag_sum_15_5));
    store_sample(bins[4], difference_samples(real_difference_12_14, imag_difference_5_15));
    store_sample(bins[5], sum_samples(real_difference_13_7, imag_difference_4_6));
    store_sample(bins[6], sum_samples(imag_difference_5_15, real_difference_12_14));
    store_sample(bins[7], difference_samples(imag_difference_4_6, real_difference_13_7));
}

// 0x3001ab60
void finish_16_secondary(float* bins, const float* weights) {
    const Wide diagonal = load_sample(weights[1]);
    const Wide weight_4 = load_sample(weights[4]);
    const Wide weight_5 = load_sample(weights[5]);
    volatile float weight_6;
    store_sample_bits(weight_6, load_sample_bits(weights[6]));
    const Wide weight_8 = load_sample(weights[8]);
    volatile float weight_7;
    store_sample_bits(weight_7, load_sample_bits(weights[7]));
    const Wide weight_9 = load_sample(weights[9]);

    // Form the four split-radix subgroups using the secondary angles.
    const Wide difference_real_0 = difference_samples(bins[0], bins[17]);
    const volatile float sum_real_8 = static_cast<float>(sum_samples(bins[16], bins[1]));
    const Wide difference_real_4 = difference_samples(bins[8], bins[25]);
    const volatile float sum_imag_4 = static_cast<float>(sum_samples(bins[9], bins[24]));
    const volatile float weighted_difference_difference_real = static_cast<float>((difference_real_4 - load_sample(sum_imag_4)) * diagonal);
    const volatile float weighted_sum_sum_imag_4 = static_cast<float>((load_sample(sum_imag_4) + difference_real_4) * diagonal);
    const volatile float real_sum_4_0 = static_cast<float>(load_sample(weighted_difference_difference_real) + difference_real_0);
    const volatile float sum_sum_sum_imag = static_cast<float>(sum_samples(weighted_sum_sum_imag_4, sum_real_8));
    const volatile float real_difference_0_4 = static_cast<float>(difference_real_0 - load_sample(weighted_difference_difference_real));
    const volatile float difference_sum_real_8 = static_cast<float>(difference_samples(sum_real_8, weighted_sum_sum_imag_4));
    const Wide sum_imag_8 = sum_samples(bins[17], bins[0]);
    const volatile float difference_imag_0 = static_cast<float>(difference_samples(bins[1], bins[16]));
    const Wide sum_imag_12 = sum_samples(bins[25], bins[8]);
    const volatile float difference_imag_4 = static_cast<float>(difference_samples(bins[9], bins[24]));
    const volatile float weighted_imag_difference_12_4 = static_cast<float>((sum_imag_12 - load_sample(difference_imag_4)) * diagonal);
    const volatile float weighted_imag_sum_4_12 = static_cast<float>((load_sample(difference_imag_4) + sum_imag_12) * diagonal);
    const volatile float imag_difference_8_4 = static_cast<float>(sum_imag_8 - load_sample(weighted_imag_sum_4_12));
    const volatile float imag_sum_12_0 = static_cast<float>(sum_samples(weighted_imag_difference_12_4, difference_imag_0));
    const volatile float imag_sum_4_8 = static_cast<float>(load_sample(weighted_imag_sum_4_12) + sum_imag_8);
    const volatile float imag_difference_0_12 = static_cast<float>(difference_samples(difference_imag_0, weighted_imag_difference_12_4));

    // Second lane.
    const Wide difference_real_1 = difference_samples(bins[2], bins[19]);
    const volatile float sum_imag_1 = static_cast<float>(sum_samples(bins[3], bins[18]));
    const Wide weighted_difference_real_1 = difference_real_1 * weight_4;
    const volatile float difference_difference_real_1 = static_cast<float>(weighted_difference_real_1 - (load_sample(sum_imag_1) * weight_5));
    const Wide weighted_difference_real_1_2 = difference_real_1 * weight_5;
    const volatile float sum_difference_real_1 = static_cast<float>(weighted_difference_real_1_2 + (load_sample(sum_imag_1) * weight_4));
    const Wide difference_real_5 = difference_samples(bins[10], bins[27]);
    const volatile float sum_imag_5 = static_cast<float>(sum_samples(bins[11], bins[26]));
    const Wide product_difference_real_5 = difference_real_5 * load_sample(weight_7);
    const Wide loaded_sum_imag_5 = load_sample(sum_imag_5);
    const volatile float difference_product_difference_real = static_cast<float>(product_difference_real_5 - (loaded_sum_imag_5 * load_sample(weight_6)));
    const Wide loaded_sum_imag_5_2 = load_sample(sum_imag_5);
    const Wide product_sum_imag_5 = loaded_sum_imag_5_2 * load_sample(weight_7);
    const volatile float sum_product_sum_imag = static_cast<float>(product_sum_imag_5 + (difference_real_5 * load_sample(weight_6)));
    const volatile float real_sum_5_1 = static_cast<float>(sum_samples(difference_product_difference_real, difference_difference_real_1));
    const volatile float sum_sum_product_sum = static_cast<float>(sum_samples(sum_product_sum_imag, sum_difference_real_1));
    const volatile float real_difference_1_5 = static_cast<float>(difference_samples(difference_difference_real_1, difference_product_difference_real));
    const volatile float difference_sum_difference_real = static_cast<float>(difference_samples(sum_difference_real_1, sum_product_sum_imag));
    const Wide sum_imag_9 = sum_samples(bins[19], bins[2]);
    const volatile float difference_imag_1 = static_cast<float>(difference_samples(bins[3], bins[18]));
    const Wide product_sum_imag_9 = sum_imag_9 * load_sample(weight_6);
    const Wide loaded_difference_imag_1 = load_sample(difference_imag_1);
    const volatile float imag_difference_9_1 = static_cast<float>(product_sum_imag_9 - (loaded_difference_imag_1 * load_sample(weight_7)));
    const Wide product_sum_imag_9_2 = sum_imag_9 * load_sample(weight_7);
    const Wide loaded_difference_imag_1_2 = load_sample(difference_imag_1);
    const volatile float imag_sum_9_1 = static_cast<float>(product_sum_imag_9_2 + (loaded_difference_imag_1_2 * load_sample(weight_6)));
    const Wide sum_imag_13 = sum_samples(bins[27], bins[10]);
    const Wide difference_imag_5_2 = difference_samples(bins[11], bins[26]);
    const volatile float difference_imag_5 = static_cast<float>(difference_imag_5_2);
    const Wide weighted_difference_imag_5 = difference_imag_5_2 * weight_5;
    const volatile float imag_sum_5_13 = static_cast<float>(weighted_difference_imag_5 + (sum_imag_13 * weight_4));
    const Wide weighted_difference_imag_5_2 = load_sample(difference_imag_5) * weight_4;
    const volatile float imag_difference_5_13 = static_cast<float>(weighted_difference_imag_5_2 - (sum_imag_13 * weight_5));
    const volatile float imag_difference_9_5 = static_cast<float>(difference_samples(imag_difference_9_1, imag_sum_5_13));
    const volatile float imag_difference_9_5_2 = static_cast<float>(difference_samples(imag_sum_9_1, imag_difference_5_13));
    const volatile float imag_sum_5_9 = static_cast<float>(sum_samples(imag_sum_5_13, imag_difference_9_1));
    const volatile float imag_sum_5_9_2 = static_cast<float>(sum_samples(imag_difference_5_13, imag_sum_9_1));

    // Third lane.
    const Wide difference_real_2 = difference_samples(bins[4], bins[21]);
    const volatile float sum_imag_2 = static_cast<float>(sum_samples(bins[5], bins[20]));
    const Wide weighted_difference_real_2 = difference_real_2 * weight_8;
    const volatile float difference_difference_real_2 = static_cast<float>(weighted_difference_real_2 - (load_sample(sum_imag_2) * weight_9));
    const Wide weighted_difference_real_2_2 = difference_real_2 * weight_9;
    const volatile float sum_difference_real_2 = static_cast<float>(weighted_difference_real_2_2 + (load_sample(sum_imag_2) * weight_8));
    const Wide difference_real_6 = difference_samples(bins[12], bins[29]);
    const volatile float sum_imag_6 = static_cast<float>(sum_samples(bins[13], bins[28]));
    const Wide weighted_difference_real_6 = difference_real_6 * weight_9;
    const volatile float difference_difference_real_6 = static_cast<float>(weighted_difference_real_6 - (load_sample(sum_imag_6) * weight_8));
    const Wide weighted_sum_imag_6 = load_sample(sum_imag_6) * weight_9;
    const volatile float sum_sum_imag_6 = static_cast<float>(weighted_sum_imag_6 + (difference_real_6 * weight_8));
    const volatile float real_sum_6_2 = static_cast<float>(sum_samples(difference_difference_real_6, difference_difference_real_2));
    const volatile float sum_sum_sum_imag_2 = static_cast<float>(sum_samples(sum_sum_imag_6, sum_difference_real_2));
    const volatile float real_difference_2_6 = static_cast<float>(difference_samples(difference_difference_real_2, difference_difference_real_6));
    const volatile float difference_sum_difference_real_2 = static_cast<float>(difference_samples(sum_difference_real_2, sum_sum_imag_6));
    const Wide sum_imag_10 = sum_samples(bins[21], bins[4]);
    const volatile float difference_imag_2 = static_cast<float>(difference_samples(bins[5], bins[20]));
    const Wide weighted_sum_imag_10 = sum_imag_10 * weight_9;
    const volatile float imag_difference_10_2 = static_cast<float>(weighted_sum_imag_10 - (load_sample(difference_imag_2) * weight_8));
    const Wide weighted_difference_imag_2 = load_sample(difference_imag_2) * weight_9;
    const volatile float imag_sum_2_10 = static_cast<float>(weighted_difference_imag_2 + (sum_imag_10 * weight_8));
    const Wide sum_imag_14 = sum_samples(bins[29], bins[12]);
    const volatile float difference_imag_6 = static_cast<float>(difference_samples(bins[13], bins[28]));
    const Wide weighted_sum_imag_14 = sum_imag_14 * weight_8;
    const volatile float imag_difference_14_6 = static_cast<float>(weighted_sum_imag_14 - (load_sample(difference_imag_6) * weight_9));
    const Wide weighted_sum_imag_14_2 = sum_imag_14 * weight_9;
    const volatile float imag_sum_14_6 = static_cast<float>(weighted_sum_imag_14_2 + (load_sample(difference_imag_6) * weight_8));
    const volatile float imag_difference_10_14 = static_cast<float>(difference_samples(imag_difference_10_2, imag_difference_14_6));
    const volatile float imag_difference_2_14 = static_cast<float>(difference_samples(imag_sum_2_10, imag_sum_14_6));
    const volatile float imag_sum_14_10 = static_cast<float>(sum_samples(imag_difference_14_6, imag_difference_10_2));
    const volatile float imag_sum_14_2 = static_cast<float>(sum_samples(imag_sum_14_6, imag_sum_2_10));

    // Fourth lane.
    const Wide difference_real_3 = difference_samples(bins[6], bins[23]);
    const Wide sum_imag_3 = sum_samples(bins[7], bins[22]);
    const Wide product_difference_real_3 = difference_real_3 * load_sample(weight_6);
    const volatile float difference_product_difference_real_2 = static_cast<float>(product_difference_real_3 - (sum_imag_3 * load_sample(weight_7)));
    const Wide product_difference_real_3_2 = difference_real_3 * load_sample(weight_7);
    const Wide sum_product_difference_real = product_difference_real_3_2 + (sum_imag_3 * load_sample(weight_6));
    const Wide difference_real_7 = difference_samples(bins[14], bins[31]);
    const Wide sum_real_15 = sum_samples(bins[30], bins[15]);
    const Wide weighted_difference_real_7 = difference_real_7 * weight_5;
    const volatile float real_difference_7_15 = static_cast<float>(weighted_difference_real_7 - (sum_real_15 * weight_4));
    const Wide weighted_sum_real_15 = sum_real_15 * weight_5;
    const volatile float real_sum_15_7 = static_cast<float>(weighted_sum_real_15 + (difference_real_7 * weight_4));
    const volatile float real_sum_7_3 = static_cast<float>(sum_samples(real_difference_7_15, difference_product_difference_real_2));
    const volatile float real_sum_15_3 = static_cast<float>(load_sample(real_sum_15_7) + sum_product_difference_real);
    const volatile float real_difference_3_7 = static_cast<float>(difference_samples(difference_product_difference_real_2, real_difference_7_15));
    const volatile float real_difference_3_15 = static_cast<float>(sum_product_difference_real - load_sample(real_sum_15_7));
    const Wide sum_imag_11 = sum_samples(bins[23], bins[6]);
    const Wide difference_imag_3 = difference_samples(bins[7], bins[22]);
    const Wide weighted_sum_imag_11 = sum_imag_11 * weight_5;
    const volatile float imag_sum_11_3 = static_cast<float>(weighted_sum_imag_11 + (difference_imag_3 * weight_4));
    const Wide weighted_difference_imag_3 = difference_imag_3 * weight_5;
    const Wide imag_difference_3_11 = weighted_difference_imag_3 - (sum_imag_11 * weight_4);
    const Wide sum_imag_15 = sum_samples(bins[31], bins[14]);
    const Wide difference_imag_7 = difference_samples(bins[15], bins[30]);
    const Wide product_sum_imag_15 = sum_imag_15 * load_sample(weight_7);
    const volatile float imag_difference_15_7 = static_cast<float>(product_sum_imag_15 - (difference_imag_7 * load_sample(weight_6)));
    const Wide product_difference_imag_7 = difference_imag_7 * load_sample(weight_7);
    const Wide imag_sum_7_15 = product_difference_imag_7 + (sum_imag_15 * load_sample(weight_6));
    const volatile float imag_sum_15_11 = static_cast<float>(sum_samples(imag_difference_15_7, imag_sum_11_3));
    const volatile float imag_sum_7_3 = static_cast<float>(imag_sum_7_15 + imag_difference_3_11);
    const volatile float imag_difference_11_15 = static_cast<float>(difference_samples(imag_sum_11_3, imag_difference_15_7));
    const Wide imag_difference_3_7 = imag_difference_3_11 - imag_sum_7_15;
    const Wide real_sum_6_4 = sum_samples(real_sum_6_2, real_sum_4_0);
    const volatile float imag_sum_6_4 = static_cast<float>(sum_samples(sum_sum_sum_imag_2, sum_sum_sum_imag));
    const Wide real_sum_7_5 = sum_samples(real_sum_7_3, real_sum_5_1);
    const volatile float sum_real_sum_15 = static_cast<float>(sum_samples(real_sum_15_3, sum_sum_product_sum));

    // Finish the four output quarters.
    store_sample(bins[0], real_sum_7_5 + real_sum_6_4);
    store_sample(bins[1], sum_samples(sum_real_sum_15, imag_sum_6_4));
    store_sample(bins[2], real_sum_6_4 - real_sum_7_5);
    store_sample(bins[3], difference_samples(imag_sum_6_4, sum_real_sum_15));
    const Wide real_difference_4_6 = difference_samples(real_sum_4_0, real_sum_6_2);
    const volatile float imag_difference_4_6 = static_cast<float>(difference_samples(sum_sum_sum_imag, sum_sum_sum_imag_2));
    const volatile float real_difference_5_7 = static_cast<float>(difference_samples(real_sum_5_1, real_sum_7_3));
    const Wide difference_sum_sum_product = difference_samples(sum_sum_product_sum, real_sum_15_3);
    store_sample(bins[4], real_difference_4_6 - difference_sum_sum_product);
    store_sample(bins[5], sum_samples(real_difference_5_7, imag_difference_4_6));
    store_sample(bins[6], difference_sum_sum_product + real_difference_4_6);
    store_sample(bins[7], difference_samples(imag_difference_4_6, real_difference_5_7));
    const Wide real_difference_0_2 = difference_samples(real_difference_0_4, difference_sum_difference_real_2);
    const volatile float real_sum_2_8 = static_cast<float>(sum_samples(real_difference_2_6, difference_sum_real_8));
    const Wide real_difference_1_3 = difference_samples(real_difference_1_5, real_difference_3_15);
    const Wide real_sum_3_1 = sum_samples(real_difference_3_7, difference_sum_difference_real);
    const volatile float weighted_real_difference_1_3 = static_cast<float>((real_difference_1_3 - real_sum_3_1) * diagonal);
    const volatile float weighted_real_sum_3_1 = static_cast<float>((real_sum_3_1 + real_difference_1_3) * diagonal);
    store_sample(bins[8], load_sample(weighted_real_difference_1_3) + real_difference_0_2);
    store_sample(bins[9], sum_samples(weighted_real_sum_3_1, real_sum_2_8));
    store_sample(bins[10], real_difference_0_2 - load_sample(weighted_real_difference_1_3));
    store_sample(bins[11], difference_samples(real_sum_2_8, weighted_real_sum_3_1));
    const Wide real_sum_2_0 = sum_samples(difference_sum_difference_real_2, real_difference_0_4);
    const volatile float real_difference_8_2 = static_cast<float>(difference_samples(difference_sum_real_8, real_difference_2_6));
    const Wide real_sum_3_1_2 = sum_samples(real_difference_3_15, real_difference_1_5);
    const Wide real_difference_1_3_2 = difference_samples(difference_sum_difference_real, real_difference_3_7);
    const volatile float weighted_real_difference_3_1 = static_cast<float>((real_sum_3_1_2 - real_difference_1_3_2) * diagonal);
    const Wide weighted_real_sum_3_1_2 = (real_sum_3_1_2 + real_difference_1_3_2) * diagonal;
    store_sample(bins[12], real_sum_2_0 - weighted_real_sum_3_1_2);
    store_sample(bins[13], sum_samples(weighted_real_difference_3_1, real_difference_8_2));
    store_sample(bins[14], weighted_real_sum_3_1_2 + real_sum_2_0);
    store_sample(bins[15], difference_samples(real_difference_8_2, weighted_real_difference_3_1));
    const Wide imag_sum_10_8 = sum_samples(imag_difference_10_14, imag_difference_8_4);
    const volatile float imag_sum_2_12 = static_cast<float>(sum_samples(imag_difference_2_14, imag_sum_12_0));
    const Wide imag_difference_9_15 = difference_samples(imag_difference_9_5, imag_sum_15_11);
    const volatile float imag_difference_9_7 = static_cast<float>(difference_samples(imag_difference_9_5_2, imag_sum_7_3));
    store_sample(bins[16], imag_difference_9_15 + imag_sum_10_8);
    store_sample(bins[17], sum_samples(imag_difference_9_7, imag_sum_2_12));
    store_sample(bins[18], imag_sum_10_8 - imag_difference_9_15);
    store_sample(bins[19], difference_samples(imag_sum_2_12, imag_difference_9_7));
    const Wide imag_difference_8_10 = difference_samples(imag_difference_8_4, imag_difference_10_14);
    const volatile float imag_difference_12_2 = static_cast<float>(difference_samples(imag_sum_12_0, imag_difference_2_14));
    const volatile float imag_sum_15_9 = static_cast<float>(sum_samples(imag_sum_15_11, imag_difference_9_5));
    const Wide imag_sum_7_9 = sum_samples(imag_sum_7_3, imag_difference_9_5_2);
    store_sample(bins[20], imag_difference_8_10 - imag_sum_7_9);
    store_sample(bins[21], sum_samples(imag_sum_15_9, imag_difference_12_2));
    store_sample(bins[22], imag_sum_7_9 + imag_difference_8_10);
    store_sample(bins[23], difference_samples(imag_difference_12_2, imag_sum_15_9));
    const Wide imag_difference_4_14 = difference_samples(imag_sum_4_8, imag_sum_14_2);
    const volatile float imag_sum_14_0 = static_cast<float>(sum_samples(imag_sum_14_10, imag_difference_0_12));
    const Wide imag_sum_3_5 = imag_difference_3_7 + load_sample(imag_sum_5_9);
    const Wide imag_difference_5_11 = difference_samples(imag_sum_5_9_2, imag_difference_11_15);
    const volatile float weighted_imag_difference_3_5 = static_cast<float>((imag_sum_3_5 - imag_difference_5_11) * diagonal);
    const volatile float weighted_imag_sum_5_3 = static_cast<float>((imag_difference_5_11 + imag_sum_3_5) * diagonal);
    store_sample(bins[24], load_sample(weighted_imag_difference_3_5) + imag_difference_4_14);
    store_sample(bins[25], sum_samples(weighted_imag_sum_5_3, imag_sum_14_0));
    store_sample(bins[26], imag_difference_4_14 - load_sample(weighted_imag_difference_3_5));
    store_sample(bins[27], difference_samples(imag_sum_14_0, weighted_imag_sum_5_3));
    const volatile float imag_sum_14_4 = static_cast<float>(sum_samples(imag_sum_14_2, imag_sum_4_8));
    const volatile float imag_difference_0_14 = static_cast<float>(difference_samples(imag_difference_0_12, imag_sum_14_10));
    const Wide imag_difference_5_3 = load_sample(imag_sum_5_9) - imag_difference_3_7;
    const Wide imag_sum_11_5 = sum_samples(imag_difference_11_15, imag_sum_5_9_2);
    const volatile float weighted_imag_difference_5_11 = static_cast<float>((imag_difference_5_3 - imag_sum_11_5) * diagonal);
    const Wide weighted_imag_sum_11_5 = diagonal * (imag_sum_11_5 + imag_difference_5_3);
    store_sample(bins[28], load_sample(imag_sum_14_4) - weighted_imag_sum_11_5);
    store_sample(bins[29], sum_samples(weighted_imag_difference_5_11, imag_difference_0_14));
    store_sample(bins[30], weighted_imag_sum_11_5 + load_sample(imag_sum_14_4));
    store_sample(bins[31], difference_samples(imag_difference_0_14, weighted_imag_difference_5_11));
}

// 0x3001b260
void finish_8_primary(float* bins, const float* weights) {
    const Wide diagonal = load_sample(weights[1]);

    // Split the inputs into sum and difference subgroups.
    const Wide real_sum_4_0 = sum_samples(bins[8], bins[0]);
    const volatile float imag_sum_0_4 = static_cast<float>(sum_samples(bins[1], bins[9]));
    const volatile float real_difference_0_4 = static_cast<float>(difference_samples(bins[0], bins[8]));
    const volatile float imag_difference_0_4 = static_cast<float>(difference_samples(bins[1], bins[9]));
    const Wide real_sum_2_6 = sum_samples(bins[4], bins[12]);
    const volatile float imag_sum_2_6 = static_cast<float>(sum_samples(bins[5], bins[13]));
    const volatile float real_difference_2_6 = static_cast<float>(difference_samples(bins[4], bins[12]));
    const volatile float imag_difference_2_6 = static_cast<float>(difference_samples(bins[5], bins[13]));
    const volatile float real_sum_2_4 = static_cast<float>(real_sum_2_6 + real_sum_4_0);
    const volatile float imag_sum_2_0 = static_cast<float>(sum_samples(imag_sum_2_6, imag_sum_0_4));
    const volatile float real_difference_4_2 = static_cast<float>(real_sum_4_0 - real_sum_2_6);
    const volatile float imag_difference_0_2 = static_cast<float>(difference_samples(imag_sum_0_4, imag_sum_2_6));
    const volatile float difference_real_difference_0 = static_cast<float>(difference_samples(real_difference_0_4, imag_difference_2_6));
    const volatile float sum_real_difference_2 = static_cast<float>(sum_samples(real_difference_2_6, imag_difference_0_4));
    const volatile float sum_imag_difference_2 = static_cast<float>(sum_samples(imag_difference_2_6, real_difference_0_4));
    const volatile float difference_imag_difference_0 = static_cast<float>(difference_samples(imag_difference_0_4, real_difference_2_6));

    // Rotate the odd lanes by the diagonal.
    const Wide real_sum_1_5 = sum_samples(bins[2], bins[10]);
    const volatile float imag_sum_1_5 = static_cast<float>(sum_samples(bins[3], bins[11]));
    const volatile float real_difference_1_5 = static_cast<float>(difference_samples(bins[2], bins[10]));
    const volatile float imag_difference_1_5 = static_cast<float>(difference_samples(bins[3], bins[11]));
    const Wide real_sum_3_7 = sum_samples(bins[6], bins[14]);
    const volatile float imag_sum_3_7 = static_cast<float>(sum_samples(bins[7], bins[15]));
    const volatile float real_difference_3_7 = static_cast<float>(difference_samples(bins[6], bins[14]));
    const volatile float imag_difference_3_7 = static_cast<float>(difference_samples(bins[7], bins[15]));
    const volatile float real_sum_3_1 = static_cast<float>(real_sum_3_7 + real_sum_1_5);
    const volatile float imag_sum_3_1 = static_cast<float>(sum_samples(imag_sum_3_7, imag_sum_1_5));
    const volatile float real_difference_1_3 = static_cast<float>(real_sum_1_5 - real_sum_3_7);
    const volatile float imag_difference_1_3 = static_cast<float>(difference_samples(imag_sum_1_5, imag_sum_3_7));
    const Wide difference_real_difference_1 = difference_samples(real_difference_1_5, imag_difference_3_7);
    const Wide sum_real_difference_3 = sum_samples(real_difference_3_7, imag_difference_1_5);
    const volatile float sum_imag_difference_3 = static_cast<float>(sum_samples(imag_difference_3_7, real_difference_1_5));
    const volatile float difference_imag_difference_1 = static_cast<float>(difference_samples(imag_difference_1_5, real_difference_3_7));
    const volatile float weighted_real_difference_1_3 = static_cast<float>((difference_real_difference_1 - sum_real_difference_3) * diagonal);
    const volatile float weighted_real_sum_3_1 = static_cast<float>((sum_real_difference_3 + difference_real_difference_1) * diagonal);
    const volatile float weighted_imag_difference_3_1 = static_cast<float>(difference_samples(sum_imag_difference_3, difference_imag_difference_1) * diagonal);
    const Wide weighted_imag_sum_1_3 = diagonal * sum_samples(difference_imag_difference_1, sum_imag_difference_3);

    // Finish the odd quarters.
    store_sample(bins[8], sum_samples(weighted_real_difference_1_3, difference_real_difference_0));
    store_sample(bins[9], sum_samples(weighted_real_sum_3_1, sum_real_difference_2));
    store_sample(bins[10], difference_samples(difference_real_difference_0, weighted_real_difference_1_3));
    store_sample(bins[11], difference_samples(sum_real_difference_2, weighted_real_sum_3_1));
    store_sample(bins[12], load_sample(sum_imag_difference_2) - weighted_imag_sum_1_3);
    store_sample(bins[13], sum_samples(weighted_imag_difference_3_1, difference_imag_difference_0));
    store_sample(bins[14], weighted_imag_sum_1_3 + load_sample(sum_imag_difference_2));
    store_sample(bins[15], difference_samples(difference_imag_difference_0, weighted_imag_difference_3_1));

    // Finish the even quarters.
    store_sample(bins[0], sum_samples(real_sum_3_1, real_sum_2_4));
    store_sample(bins[1], sum_samples(imag_sum_3_1, imag_sum_2_0));
    store_sample(bins[2], difference_samples(real_sum_2_4, real_sum_3_1));
    store_sample(bins[3], difference_samples(imag_sum_2_0, imag_sum_3_1));
    store_sample(bins[4], difference_samples(real_difference_4_2, imag_difference_1_3));
    store_sample(bins[5], sum_samples(real_difference_1_3, imag_difference_0_2));
    store_sample(bins[6], sum_samples(imag_difference_1_3, real_difference_4_2));
    store_sample(bins[7], difference_samples(imag_difference_0_2, real_difference_1_3));
}

// 0x3001b490
void finish_8_secondary(float* bins, const float* weights) {
    const Wide diagonal = load_sample(weights[1]);

    // Mix the even lanes and their secondary twiddles.
    const Wide real_0 = load_sample(bins[0]);
    volatile float weight_4;
    store_sample_bits(weight_4, load_sample_bits(weights[4]));
    const Wide difference_real_0_2 = real_0 - load_sample(bins[9]);
    volatile float weight_5;
    store_sample_bits(weight_5, load_sample_bits(weights[5]));
    const volatile float difference_real_0 = static_cast<float>(difference_real_0_2);
    const volatile float sum_real_4 = static_cast<float>(sum_samples(bins[8], bins[1]));
    const volatile float sum_imag_4 = static_cast<float>(sum_samples(bins[9], bins[0]));
    const volatile float difference_imag_0 = static_cast<float>(difference_samples(bins[1], bins[8]));
    const Wide difference_real_2 = difference_samples(bins[4], bins[13]);
    const Wide sum_real_6 = sum_samples(bins[12], bins[5]);
    const volatile float weighted_real_difference_2_6 = static_cast<float>((difference_real_2 - sum_real_6) * diagonal);
    const volatile float weighted_real_sum_6_2 = static_cast<float>((sum_real_6 + difference_real_2) * diagonal);
    const Wide sum_imag_6 = sum_samples(bins[13], bins[4]);
    const Wide difference_imag_2 = difference_samples(bins[5], bins[12]);
    const volatile float weighted_imag_difference_6_2 = static_cast<float>((sum_imag_6 - difference_imag_2) * diagonal);
    const Wide weighted_imag_sum_2_6 = diagonal * (difference_imag_2 + sum_imag_6);

    // Mix the odd lanes and their secondary twiddles.
    const Wide difference_real_1 = difference_samples(bins[2], bins[11]);
    const Wide sum_imag_1 = sum_samples(bins[3], bins[10]);
    const Wide product_difference_real_1 = difference_real_1 * load_sample(weight_4);
    const volatile float difference_product_difference_real = static_cast<float>(product_difference_real_1 - (sum_imag_1 * load_sample(weight_5)));
    const Wide product_difference_real_1_2 = difference_real_1 * load_sample(weight_5);
    const Wide sum_product_difference_real = product_difference_real_1_2 + (sum_imag_1 * load_sample(weight_4));
    const Wide sum_imag_5 = sum_samples(bins[11], bins[2]);
    const Wide difference_imag_1 = difference_samples(bins[3], bins[10]);
    const Wide product_sum_imag_5 = sum_imag_5 * load_sample(weight_5);
    const volatile float imag_difference_5_1 = static_cast<float>(product_sum_imag_5 - (difference_imag_1 * load_sample(weight_4)));
    const Wide product_difference_imag_1 = difference_imag_1 * load_sample(weight_5);
    const volatile float imag_sum_1_5 = static_cast<float>(product_difference_imag_1 + (sum_imag_5 * load_sample(weight_4)));
    const Wide difference_real_3 = difference_samples(bins[6], bins[15]);
    const Wide sum_imag_3 = sum_samples(bins[7], bins[14]);
    const Wide product_difference_real_3 = difference_real_3 * load_sample(weight_5);
    const volatile float difference_product_difference_real_2 = static_cast<float>(product_difference_real_3 - (sum_imag_3 * load_sample(weight_4)));
    const Wide product_sum_imag_3 = sum_imag_3 * load_sample(weight_5);
    const Wide sum_product_sum_imag = product_sum_imag_3 + (difference_real_3 * load_sample(weight_4));
    const Wide sum_imag_7 = sum_samples(bins[15], bins[6]);
    const Wide difference_imag_3 = difference_samples(bins[7], bins[14]);
    const Wide product_sum_imag_7 = sum_imag_7 * load_sample(weight_4);
    const volatile float imag_difference_7_3 = static_cast<float>(product_sum_imag_7 - (difference_imag_3 * load_sample(weight_5)));
    const Wide product_sum_imag_7_2 = sum_imag_7 * load_sample(weight_5);
    const volatile float imag_sum_7_3 = static_cast<float>(product_sum_imag_7_2 + (difference_imag_3 * load_sample(weight_4)));
    const Wide real_sum_2_0 = sum_samples(weighted_real_difference_2_6, difference_real_0);
    const volatile float real_sum_6_4 = static_cast<float>(sum_samples(weighted_real_sum_6_2, sum_real_4));
    const Wide real_sum_3_1 = sum_samples(difference_product_difference_real_2, difference_product_difference_real);
    const volatile float sum_sum_product_sum = static_cast<float>(sum_product_sum_imag + sum_product_difference_real);

    // Finish the four output quarters.
    store_sample(bins[0], real_sum_3_1 + real_sum_2_0);
    store_sample(bins[1], sum_samples(sum_sum_product_sum, real_sum_6_4));
    store_sample(bins[2], real_sum_2_0 - real_sum_3_1);
    store_sample(bins[3], difference_samples(real_sum_6_4, sum_sum_product_sum));
    const volatile float real_difference_0_2 = static_cast<float>(difference_samples(difference_real_0, weighted_real_difference_2_6));
    const volatile float real_difference_4_6 = static_cast<float>(difference_samples(sum_real_4, weighted_real_sum_6_2));
    const volatile float real_difference_1_3 = static_cast<float>(difference_samples(difference_product_difference_real, difference_product_difference_real_2));
    const Wide difference_sum_product_difference = sum_product_difference_real - sum_product_sum_imag;
    store_sample(bins[4], load_sample(real_difference_0_2) - difference_sum_product_difference);
    store_sample(bins[5], sum_samples(real_difference_1_3, real_difference_4_6));
    store_sample(bins[6], difference_sum_product_difference + load_sample(real_difference_0_2));
    store_sample(bins[7], difference_samples(real_difference_4_6, real_difference_1_3));
    const Wide imag_difference_4_2 = load_sample(sum_imag_4) - weighted_imag_sum_2_6;
    const volatile float imag_sum_6_0 = static_cast<float>(sum_samples(weighted_imag_difference_6_2, difference_imag_0));
    const Wide imag_difference_5_7 = difference_samples(imag_difference_5_1, imag_difference_7_3);
    const volatile float imag_difference_1_7 = static_cast<float>(difference_samples(imag_sum_1_5, imag_sum_7_3));
    store_sample(bins[8], imag_difference_5_7 + imag_difference_4_2);
    store_sample(bins[9], sum_samples(imag_difference_1_7, imag_sum_6_0));
    store_sample(bins[10], imag_difference_4_2 - imag_difference_5_7);
    store_sample(bins[11], difference_samples(imag_sum_6_0, imag_difference_1_7));
    const Wide imag_sum_2_4 = weighted_imag_sum_2_6 + load_sample(sum_imag_4);
    const volatile float imag_difference_0_6 = static_cast<float>(difference_samples(difference_imag_0, weighted_imag_difference_6_2));
    const volatile float imag_sum_7_5 = static_cast<float>(sum_samples(imag_difference_7_3, imag_difference_5_1));
    const Wide imag_sum_7_1 = sum_samples(imag_sum_7_3, imag_sum_1_5);
    store_sample(bins[12], imag_sum_2_4 - imag_sum_7_1);
    store_sample(bins[13], sum_samples(imag_sum_7_5, imag_difference_0_6));
    store_sample(bins[14], imag_sum_7_1 + imag_sum_2_4);
    store_sample(bins[15], difference_samples(imag_difference_0_6, imag_sum_7_5));
}

// 0x3001b700
void finish_forward_4(float* bins) {
    // Compute the sums and differences of opposite pairs.
    const Wide real_sum_0_2 = sum_samples(bins[0], bins[4]);
    const volatile float imag_sum_0_2 = static_cast<float>(sum_samples(bins[1], bins[5]));
    const volatile float real_difference_0_2 = static_cast<float>(difference_samples(bins[0], bins[4]));
    const volatile float imag_difference_0_2 = static_cast<float>(difference_samples(bins[1], bins[5]));
    const Wide real_sum_3_1 = sum_samples(bins[6], bins[2]);
    const volatile float imag_sum_1_3 = static_cast<float>(sum_samples(bins[3], bins[7]));
    const volatile float real_difference_1_3 = static_cast<float>(difference_samples(bins[2], bins[6]));
    const volatile float imag_difference_1_3 = static_cast<float>(difference_samples(bins[3], bins[7]));

    // Write the even outputs, then the rotated odd outputs.
    store_sample(bins[0], real_sum_3_1 + real_sum_0_2);
    store_sample(bins[1], sum_samples(imag_sum_1_3, imag_sum_0_2));
    store_sample(bins[4], real_sum_0_2 - real_sum_3_1);
    store_sample(bins[5], difference_samples(imag_sum_0_2, imag_sum_1_3));
    store_sample(bins[2], difference_samples(real_difference_0_2, imag_difference_1_3));
    store_sample(bins[3], sum_samples(real_difference_1_3, imag_difference_0_2));
    store_sample(bins[6], sum_samples(imag_difference_1_3, real_difference_0_2));
    store_sample(bins[7], difference_samples(imag_difference_0_2, real_difference_1_3));
}

// 0x3001b7b0
void finish_inverse_4(float* bins) {
    // Compute the sums and differences of opposite pairs.
    const Wide real_sum_0_2 = sum_samples(bins[0], bins[4]);
    const volatile float imag_sum_0_2 = static_cast<float>(sum_samples(bins[1], bins[5]));
    const volatile float real_difference_0_2 = static_cast<float>(difference_samples(bins[0], bins[4]));
    const volatile float imag_difference_0_2 = static_cast<float>(difference_samples(bins[1], bins[5]));
    const Wide real_sum_3_1 = sum_samples(bins[6], bins[2]);
    const volatile float imag_sum_1_3 = static_cast<float>(sum_samples(bins[3], bins[7]));
    const volatile float real_difference_1_3 = static_cast<float>(difference_samples(bins[2], bins[6]));
    const volatile float imag_difference_1_3 = static_cast<float>(difference_samples(bins[3], bins[7]));

    // Write the even outputs, then the oppositely rotated odd outputs.
    store_sample(bins[0], real_sum_3_1 + real_sum_0_2);
    store_sample(bins[1], sum_samples(imag_sum_1_3, imag_sum_0_2));
    store_sample(bins[4], real_sum_0_2 - real_sum_3_1);
    store_sample(bins[5], difference_samples(imag_sum_0_2, imag_sum_1_3));
    store_sample(bins[2], sum_samples(imag_difference_1_3, real_difference_0_2));
    store_sample(bins[3], difference_samples(imag_difference_0_2, real_difference_1_3));
    store_sample(bins[6], difference_samples(real_difference_0_2, imag_difference_1_3));
    store_sample(bins[7], sum_samples(real_difference_1_3, imag_difference_0_2));
}

// 0x3001b860
void finish_2(float* bins) {
    const Wide real_difference_0_1 = difference_samples(bins[0], bins[2]);
    const volatile float imag_difference_0_1 = static_cast<float>(difference_samples(bins[1], bins[3]));
    store_sample(bins[0], sum_samples(bins[0], bins[2]));
    const Wide imag_1 = load_sample(bins[3]);
    store_sample_bits(bins[3], load_sample_bits(imag_difference_0_1));
    store_sample(bins[1], imag_1 + load_sample(bins[1]));
    store_sample(bins[2], real_difference_0_1);
}

// 0x30019a80
void middle_primary(int samples, float* bins, const float* weights) {
    const int quarter = samples >> 2;
    const int half_quarter = quarter >> 1;
    float* const lane0 = bins;
    float* const lane1 = bins + quarter;
    float* const lane2 = bins + 2 * quarter;
    float* const lane3 = bins + 3 * quarter;
    // Combine lane zero without a rotation.
    const Wide real_sum_lane_2_lane_0 = sum_samples(lane2[0], lane0[0]);
    const volatile float imag_sum_lane_0_lane_2 = static_cast<float>(sum_samples(lane0[1], lane2[1]));
    const volatile float real_difference_lane_0_lane_2 = static_cast<float>(difference_samples(lane0[0], lane2[0]));
    const volatile float imag_difference_lane_0_lane_2 = static_cast<float>(difference_samples(lane0[1], lane2[1]));
    const Wide real_sum_lane_3_lane_1 = sum_samples(lane3[0], lane1[0]);
    const volatile float imag_sum_lane_1_lane_3 = static_cast<float>(sum_samples(lane1[1], lane3[1]));
    const volatile float real_difference_lane_1_lane_3 = static_cast<float>(difference_samples(lane1[0], lane3[0]));
    const volatile float imag_difference_lane_1_lane_3 = static_cast<float>(difference_samples(lane1[1], lane3[1]));
    store_sample(lane0[0], real_sum_lane_3_lane_1 + real_sum_lane_2_lane_0);
    store_sample(lane0[1], sum_samples(imag_sum_lane_1_lane_3, imag_sum_lane_0_lane_2));
    store_sample(lane1[0], real_sum_lane_2_lane_0 - real_sum_lane_3_lane_1);
    store_sample(lane1[1], difference_samples(imag_sum_lane_0_lane_2, imag_sum_lane_1_lane_3));
    store_sample(lane2[0], difference_samples(real_difference_lane_0_lane_2, imag_difference_lane_1_lane_3));
    store_sample(lane2[1], sum_samples(real_difference_lane_1_lane_3, imag_difference_lane_0_lane_2));
    store_sample(lane3[0], sum_samples(imag_difference_lane_1_lane_3, real_difference_lane_0_lane_2));
    store_sample(lane3[1], difference_samples(imag_difference_lane_0_lane_2, real_difference_lane_1_lane_3));

    // Each pass combines the two lanes at equal distance from a quarter boundary.
    for (int lane = 2, offset = 4; lane < half_quarter; lane += 2, offset += 4) {
        float* const low0 = bins + lane;
        float* const low1 = bins + lane + quarter;
        float* const low2 = bins + lane + 2 * quarter;
        float* const low3 = bins + lane + 3 * quarter;
        float* const high0 = bins + quarter - lane;
        float* const high1 = bins + quarter - lane + quarter;
        float* const high2 = bins + quarter - lane + 2 * quarter;
        float* const high3 = bins + quarter - lane + 3 * quarter;
        const float* const twiddle = weights + offset;
        const Wide cosine = load_sample(twiddle[0]);
        const Wide sine = load_sample(twiddle[1]);
        volatile float triple_cosine;
        store_sample_bits(triple_cosine, load_sample_bits(twiddle[2]));
        const volatile float negative_triple_sine = static_cast<float>(-load_sample(twiddle[3]));

        // Butterflies on the ascending lane.
        const Wide real_sum_low0_low2 = sum_samples(low0[0], low2[0]);
        const volatile float imag_sum_low2_low0 = static_cast<float>(sum_samples(low2[1], low0[1]));
        const volatile float real_difference_low0_low2 = static_cast<float>(difference_samples(low0[0], low2[0]));
        const volatile float imag_difference_low0_low2 = static_cast<float>(difference_samples(low0[1], low2[1]));
        const Wide real_sum_low3_low1 = sum_samples(low3[0], low1[0]);
        const volatile float imag_sum_low3_low1 = static_cast<float>(sum_samples(low3[1], low1[1]));
        const volatile float real_difference_low1_low3 = static_cast<float>(difference_samples(low1[0], low3[0]));
        const volatile float imag_difference_low1_low3 = static_cast<float>(difference_samples(low1[1], low3[1]));
        store_sample(low0[0], real_sum_low3_low1 + real_sum_low0_low2);
        store_sample(low0[1], sum_samples(imag_sum_low3_low1, imag_sum_low2_low0));
        store_sample(low1[0], real_sum_low0_low2 - real_sum_low3_low1);
        store_sample(low1[1], difference_samples(imag_sum_low2_low0, imag_sum_low3_low1));
        const Wide difference_real_difference_low0 = difference_samples(real_difference_low0_low2, imag_difference_low1_low3);
        const Wide sum_real_difference_low1 = sum_samples(real_difference_low1_low3, imag_difference_low0_low2);
        const Wide weighted_difference_real_difference = cosine * difference_real_difference_low0;
        store_sample(low2[0], weighted_difference_real_difference - (sine * sum_real_difference_low1));
        const Wide weighted_sum_real_difference_low1 = cosine * sum_real_difference_low1;
        store_sample(low2[1], weighted_sum_real_difference_low1 + (sine * difference_real_difference_low0));
        const Wide sum_imag_difference_low1 = sum_samples(imag_difference_low1_low3, real_difference_low0_low2);
        const Wide difference_imag_difference_low0 = difference_samples(imag_difference_low0_low2, real_difference_low1_low3);
        const Wide weighted_difference_imag_difference = load_sample(negative_triple_sine) * difference_imag_difference_low0;
        store_sample(low3[0], weighted_difference_imag_difference + (load_sample(triple_cosine) * sum_imag_difference_low1));
        const Wide product_triple_cosine = load_sample(triple_cosine) * difference_imag_difference_low0;
        store_sample(low3[1], product_triple_cosine - (load_sample(negative_triple_sine) * sum_imag_difference_low1));

        // Butterflies on the reflected lane.
        const Wide real_sum_high2_high0 = sum_samples(high2[0], high0[0]);
        const volatile float imag_sum_high0_high2 = static_cast<float>(sum_samples(high0[1], high2[1]));
        const volatile float real_difference_high0_high2 = static_cast<float>(difference_samples(high0[0], high2[0]));
        const volatile float imag_difference_high0_high2 = static_cast<float>(difference_samples(high0[1], high2[1]));
        const Wide real_sum_high3_high1 = sum_samples(high3[0], high1[0]);
        const volatile float imag_sum_high3_high1 = static_cast<float>(sum_samples(high3[1], high1[1]));
        const volatile float real_difference_high1_high3 = static_cast<float>(difference_samples(high1[0], high3[0]));
        const volatile float imag_difference_high1_high3 = static_cast<float>(difference_samples(high1[1], high3[1]));
        store_sample(high0[0], real_sum_high3_high1 + real_sum_high2_high0);
        store_sample(high0[1], sum_samples(imag_sum_high3_high1, imag_sum_high0_high2));
        store_sample(high1[0], real_sum_high2_high0 - real_sum_high3_high1);
        store_sample(high1[1], difference_samples(imag_sum_high0_high2, imag_sum_high3_high1));
        const Wide difference_real_difference_high0 = difference_samples(real_difference_high0_high2, imag_difference_high1_high3);
        const Wide sum_real_difference_high1 = sum_samples(real_difference_high1_high3, imag_difference_high0_high2);
        const Wide weighted_difference_real_difference_2 = sine * difference_real_difference_high0;
        store_sample(high2[0], weighted_difference_real_difference_2 - (cosine * sum_real_difference_high1));
        const Wide weighted_sum_real_difference_high1 = sine * sum_real_difference_high1;
        store_sample(high2[1], weighted_sum_real_difference_high1 + (cosine * difference_real_difference_high0));
        const Wide sum_imag_difference_high1 = sum_samples(imag_difference_high1_high3, real_difference_high0_high2);
        const Wide difference_imag_difference_high0 = difference_samples(imag_difference_high0_high2, real_difference_high1_high3);
        const Wide product_triple_cosine_2 = load_sample(triple_cosine) * difference_imag_difference_high0;
        store_sample(high3[0], product_triple_cosine_2 + (load_sample(negative_triple_sine) * sum_imag_difference_high1));
        const Wide weighted_difference_imag_difference_2 = load_sample(negative_triple_sine) * difference_imag_difference_high0;
        store_sample(high3[1], weighted_difference_imag_difference_2 - (load_sample(triple_cosine) * sum_imag_difference_high1));
    }

    float* const center0 = bins + half_quarter;
    float* const center1 = bins + half_quarter + quarter;
    float* const center2 = bins + half_quarter + 2 * quarter;
    float* const center3 = bins + half_quarter + 3 * quarter;
    const Wide diagonal = load_sample(weights[1]);

    // The center lane uses the diagonal coefficient with no table lookup for its angle.
    const Wide real_sum_center2_center0 = sum_samples(center2[0], center0[0]);
    const volatile float imag_sum_center2_center0 = static_cast<float>(sum_samples(center2[1], center0[1]));
    const volatile float real_difference_center0_center2 = static_cast<float>(difference_samples(center0[0], center2[0]));
    const volatile float imag_difference_center0_center2 = static_cast<float>(difference_samples(center0[1], center2[1]));
    const Wide real_sum_center3_center1 = sum_samples(center3[0], center1[0]);
    const volatile float imag_sum_center3_center1 = static_cast<float>(sum_samples(center3[1], center1[1]));
    const volatile float real_difference_center1_center3 = static_cast<float>(difference_samples(center1[0], center3[0]));
    const volatile float imag_difference_center1_center3 = static_cast<float>(difference_samples(center1[1], center3[1]));
    store_sample(center0[0], real_sum_center3_center1 + real_sum_center2_center0);
    store_sample(center0[1], sum_samples(imag_sum_center3_center1, imag_sum_center2_center0));
    store_sample(center1[0], real_sum_center2_center0 - real_sum_center3_center1);
    store_sample(center1[1], difference_samples(imag_sum_center2_center0, imag_sum_center3_center1));
    const Wide difference_real_difference_center0 = difference_samples(real_difference_center0_center2, imag_difference_center1_center3);
    const Wide sum_real_difference_center1 = sum_samples(real_difference_center1_center3, imag_difference_center0_center2);
    store_sample(center2[0], (difference_real_difference_center0 - sum_real_difference_center1) * diagonal);
    store_sample(center2[1], (sum_real_difference_center1 + difference_real_difference_center0) * diagonal);
    const Wide sum_imag_difference_center1 = sum_samples(imag_difference_center1_center3, real_difference_center0_center2);
    const Wide difference_imag_difference_center0 = difference_samples(imag_difference_center0_center2, real_difference_center1_center3);
    store_sample(center3[0], -((difference_imag_difference_center0 + sum_imag_difference_center1) * diagonal));
    store_sample(center3[1], -((difference_imag_difference_center0 - sum_imag_difference_center1) * diagonal));
}

// 0x30019e90
void middle_secondary(int samples, float* bins, const float* weights) {
    const int quarter = samples >> 2;
    const int half_quarter = quarter >> 1;
    float* const lane0 = bins;
    float* const lane1 = bins + quarter;
    float* const lane2 = bins + 2 * quarter;
    float* const lane3 = bins + 3 * quarter;
    const Wide diagonal = load_sample(weights[1]);

    // Combine the first lane with the secondary phase.
    const Wide difference_lane_0_real = difference_samples(lane0[0], lane2[1]);
    const volatile float sum_lane_0_imag = static_cast<float>(sum_samples(lane0[1], lane2[0]));
    const volatile float sum_lane_2_imag = static_cast<float>(sum_samples(lane2[1], lane0[0]));
    const volatile float difference_lane_0_imag = static_cast<float>(difference_samples(lane0[1], lane2[0]));
    const Wide difference_lane_1_real = difference_samples(lane1[0], lane3[1]);
    const Wide sum_lane_3_real = sum_samples(lane3[0], lane1[1]);
    const volatile float sum_lane_1_real = static_cast<float>(sum_samples(lane1[0], lane3[1]));
    const volatile float difference_lane_1_imag = static_cast<float>(difference_samples(lane1[1], lane3[0]));
    const volatile float weighted_real_difference_lane_1_lane = static_cast<float>((difference_lane_1_real - sum_lane_3_real) * diagonal);
    const volatile float weighted_real_sum_lane_3_lane_1 = static_cast<float>((sum_lane_3_real + difference_lane_1_real) * diagonal);
    store_sample(lane0[0], load_sample(weighted_real_difference_lane_1_lane) + difference_lane_0_real);
    store_sample(lane0[1], sum_samples(weighted_real_sum_lane_3_lane_1, sum_lane_0_imag));
    store_sample(lane1[0], difference_lane_0_real - load_sample(weighted_real_difference_lane_1_lane));
    store_sample(lane1[1], difference_samples(sum_lane_0_imag, weighted_real_sum_lane_3_lane_1));
    const volatile float weighted_difference_sum_lane_1 = static_cast<float>(difference_samples(sum_lane_1_real, difference_lane_1_imag) * diagonal);
    const Wide weighted_sum_difference_lane_1 = diagonal * sum_samples(difference_lane_1_imag, sum_lane_1_real);
    store_sample(lane2[0], load_sample(sum_lane_2_imag) - weighted_sum_difference_lane_1);
    store_sample(lane2[1], sum_samples(weighted_difference_sum_lane_1, difference_lane_0_imag));
    store_sample(lane3[0], weighted_sum_difference_lane_1 + load_sample(sum_lane_2_imag));
    store_sample(lane3[1], difference_samples(difference_lane_0_imag, weighted_difference_sum_lane_1));

    // Each pass combines the two lanes at equal distance from a quarter boundary.
    for (int lane = 2, offset = 4; lane < half_quarter; lane += 2, offset += 4) {
        float* const low0 = bins + lane;
        float* const low1 = bins + lane + quarter;
        float* const low2 = bins + lane + 2 * quarter;
        float* const low3 = bins + lane + 3 * quarter;
        float* const high0 = bins + quarter - lane;
        float* const high1 = bins + quarter - lane + quarter;
        float* const high2 = bins + quarter - lane + 2 * quarter;
        float* const high3 = bins + quarter - lane + 3 * quarter;
        const float* const twiddle = weights + offset;
        const float* const reverse_twiddle = weights + 2 * quarter - offset;
        const Wide cosine = load_sample(twiddle[0]);
        const Wide sine = load_sample(twiddle[1]);
        volatile float triple_cosine;
        store_sample_bits(triple_cosine, load_sample_bits(twiddle[2]));
        const volatile float negative_triple_sine = static_cast<float>(-load_sample(twiddle[3]));
        const Wide reverse_cosine = load_sample(reverse_twiddle[0]);
        const Wide reverse_sine = load_sample(reverse_twiddle[1]);
        volatile float reverse_triple_cosine;
        store_sample_bits(reverse_triple_cosine, load_sample_bits(reverse_twiddle[2]));
        const volatile float negative_reverse_triple_sine = static_cast<float>(-load_sample(reverse_twiddle[3]));

        // Butterflies with ascending twiddles.
        const Wide difference_low0_real = difference_samples(low0[0], low2[1]);
        const Wide sum_low0_imag = sum_samples(low0[1], low2[0]);
        const volatile float sum_low0_real = static_cast<float>(sum_samples(low0[0], low2[1]));
        const volatile float difference_low0_imag = static_cast<float>(difference_samples(low0[1], low2[0]));
        const volatile float difference_low1_real = static_cast<float>(difference_samples(low1[0], low3[1]));
        const volatile float sum_low1_imag = static_cast<float>(sum_samples(low1[1], low3[0]));
        const volatile float sum_low1_real = static_cast<float>(sum_samples(low1[0], low3[1]));
        const volatile float difference_low1_imag = static_cast<float>(difference_samples(low1[1], low3[0]));
        const Wide weighted_difference_low0_real = cosine * difference_low0_real;
        const volatile float difference_difference_low0_real = static_cast<float>(weighted_difference_low0_real - (sine * sum_low0_imag));
        const Wide weighted_sum_low0_imag = cosine * sum_low0_imag;
        const volatile float sum_sum_low0_imag = static_cast<float>(weighted_sum_low0_imag + (sine * difference_low0_real));
        const Wide weighted_difference_low1_real = reverse_sine * load_sample(difference_low1_real);
        const Wide difference_difference_low1_real = weighted_difference_low1_real - (reverse_cosine * load_sample(sum_low1_imag));
        const Wide weighted_sum_low1_imag = reverse_sine * load_sample(sum_low1_imag);
        const volatile float sum_sum_low1_imag = static_cast<float>(weighted_sum_low1_imag + (reverse_cosine * load_sample(difference_low1_real)));
        store_sample(low0[0], difference_difference_low1_real + load_sample(difference_difference_low0_real));
        store_sample(low0[1], sum_samples(sum_sum_low1_imag, sum_sum_low0_imag));
        store_sample(low1[0], load_sample(difference_difference_low0_real) - difference_difference_low1_real);
        store_sample(low1[1], difference_samples(sum_sum_low0_imag, sum_sum_low1_imag));
        const Wide loaded_negative_triple_sine = load_sample(negative_triple_sine);
        const Wide weighted_difference_low0_imag = loaded_negative_triple_sine * load_sample(difference_low0_imag);
        const Wide loaded_triple_cosine = load_sample(triple_cosine);
        const Wide sum_difference_low0_imag = weighted_difference_low0_imag + (loaded_triple_cosine * load_sample(sum_low0_real));
        const Wide loaded_triple_cosine_2 = load_sample(triple_cosine);
        const Wide product_triple_cosine = loaded_triple_cosine_2 * load_sample(difference_low0_imag);
        const Wide loaded_negative_triple_sine_2 = load_sample(negative_triple_sine);
        const volatile float difference_product_triple_cosine = static_cast<float>(product_triple_cosine - (loaded_negative_triple_sine_2 * load_sample(sum_low0_real)));
        const Wide loaded_reverse_triple_cosine = load_sample(reverse_triple_cosine);
        const Wide product_reverse_triple_cosine = loaded_reverse_triple_cosine * load_sample(difference_low1_imag);
        const Wide loaded_negative_reverse_triple_sine = load_sample(negative_reverse_triple_sine);
        const Wide sum_product_reverse_triple = product_reverse_triple_cosine + (loaded_negative_reverse_triple_sine * load_sample(sum_low1_real));
        const Wide loaded_negative_reverse_triple_sine_2 = load_sample(negative_reverse_triple_sine);
        const Wide weighted_difference_low1_imag = loaded_negative_reverse_triple_sine_2 * load_sample(difference_low1_imag);
        const Wide loaded_reverse_triple_cosine_2 = load_sample(reverse_triple_cosine);
        const volatile float difference_difference_low1_imag = static_cast<float>(weighted_difference_low1_imag - (loaded_reverse_triple_cosine_2 * load_sample(sum_low1_real)));
        store_sample(low2[0], sum_product_reverse_triple + sum_difference_low0_imag);
        store_sample(low2[1], sum_samples(difference_difference_low1_imag, difference_product_triple_cosine));
        store_sample(low3[0], sum_difference_low0_imag - sum_product_reverse_triple);
        store_sample(low3[1], difference_samples(difference_product_triple_cosine, difference_difference_low1_imag));

        // Butterflies with descending twiddles.
        const Wide difference_high0_real = difference_samples(high0[0], high2[1]);
        const Wide sum_high2_real = sum_samples(high2[0], high0[1]);
        const volatile float sum_high0_real = static_cast<float>(sum_samples(high0[0], high2[1]));
        const volatile float difference_high0_imag = static_cast<float>(difference_samples(high0[1], high2[0]));
        const volatile float difference_high1_real = static_cast<float>(difference_samples(high1[0], high3[1]));
        const volatile float sum_high1_imag = static_cast<float>(sum_samples(high1[1], high3[0]));
        const volatile float sum_high3_imag = static_cast<float>(sum_samples(high3[1], high1[0]));
        const volatile float difference_high1_imag = static_cast<float>(difference_samples(high1[1], high3[0]));
        const Wide weighted_difference_high0_real = reverse_cosine * difference_high0_real;
        const volatile float real_difference_high0_high2 = static_cast<float>(weighted_difference_high0_real - (reverse_sine * sum_high2_real));
        const Wide weighted_sum_high2_real = reverse_cosine * sum_high2_real;
        const volatile float real_sum_high2_high0 = static_cast<float>(weighted_sum_high2_real + (reverse_sine * difference_high0_real));
        const Wide weighted_difference_high1_real = sine * load_sample(difference_high1_real);
        const volatile float difference_difference_high1_real = static_cast<float>(weighted_difference_high1_real - (cosine * load_sample(sum_high1_imag)));
        const Wide weighted_sum_high1_imag = sine * load_sample(sum_high1_imag);
        const Wide sum_sum_high1_imag = weighted_sum_high1_imag + (cosine * load_sample(difference_high1_real));
        store_sample(high0[0], sum_samples(difference_difference_high1_real, real_difference_high0_high2));
        store_sample(high0[1], sum_sum_high1_imag + load_sample(real_sum_high2_high0));
        store_sample(high1[0], difference_samples(real_difference_high0_high2, difference_difference_high1_real));
        store_sample(high1[1], load_sample(real_sum_high2_high0) - sum_sum_high1_imag);
        const Wide loaded_negative_reverse_triple_sine_3 = load_sample(negative_reverse_triple_sine);
        const Wide weighted_difference_high0_imag = loaded_negative_reverse_triple_sine_3 * load_sample(difference_high0_imag);
        const Wide loaded_reverse_triple_cosine_3 = load_sample(reverse_triple_cosine);
        const Wide sum_difference_high0_imag = weighted_difference_high0_imag + (loaded_reverse_triple_cosine_3 * load_sample(sum_high0_real));
        const Wide loaded_reverse_triple_cosine_4 = load_sample(reverse_triple_cosine);
        const Wide product_reverse_triple_cosine_2 = loaded_reverse_triple_cosine_4 * load_sample(difference_high0_imag);
        const Wide loaded_negative_reverse_triple_sine_4 = load_sample(negative_reverse_triple_sine);
        const volatile float difference_product_reverse_triple = static_cast<float>(product_reverse_triple_cosine_2 - (loaded_negative_reverse_triple_sine_4 * load_sample(sum_high0_real)));
        const Wide loaded_triple_cosine_3 = load_sample(triple_cosine);
        const Wide product_triple_cosine_2 = loaded_triple_cosine_3 * load_sample(difference_high1_imag);
        const Wide loaded_negative_triple_sine_3 = load_sample(negative_triple_sine);
        const Wide sum_product_triple_cosine = product_triple_cosine_2 + (loaded_negative_triple_sine_3 * load_sample(sum_high3_imag));
        const Wide loaded_negative_triple_sine_4 = load_sample(negative_triple_sine);
        const Wide weighted_difference_high1_imag = loaded_negative_triple_sine_4 * load_sample(difference_high1_imag);
        const Wide loaded_triple_cosine_4 = load_sample(triple_cosine);
        const volatile float difference_difference_high1_imag = static_cast<float>(weighted_difference_high1_imag - (loaded_triple_cosine_4 * load_sample(sum_high3_imag)));
        store_sample(high2[0], sum_product_triple_cosine + sum_difference_high0_imag);
        store_sample(high2[1], sum_samples(difference_difference_high1_imag, difference_product_reverse_triple));
        store_sample(high3[0], sum_difference_high0_imag - sum_product_triple_cosine);
        store_sample(high3[1], difference_samples(difference_product_reverse_triple, difference_difference_high1_imag));
    }

    float* const center0 = bins + half_quarter;
    float* const center1 = bins + half_quarter + quarter;
    float* const center2 = bins + half_quarter + 2 * quarter;
    float* const center3 = bins + half_quarter + 3 * quarter;
    const float* const center_twiddle = weights + quarter;
    const Wide center_cosine = load_sample(center_twiddle[0]);
    const Wide center_sine = load_sample(center_twiddle[1]);

    // Finish the center lane with its dedicated coefficients.
    const Wide difference_center0_real = difference_samples(center0[0], center2[1]);
    const Wide sum_center0_imag = sum_samples(center0[1], center2[0]);
    const volatile float sum_center0_real = static_cast<float>(sum_samples(center0[0], center2[1]));
    const volatile float difference_center0_imag = static_cast<float>(difference_samples(center0[1], center2[0]));
    const volatile float difference_center1_real = static_cast<float>(difference_samples(center1[0], center3[1]));
    const volatile float sum_center3_real = static_cast<float>(sum_samples(center3[0], center1[1]));
    const volatile float sum_center1_real = static_cast<float>(sum_samples(center1[0], center3[1]));
    const volatile float difference_center1_imag = static_cast<float>(difference_samples(center1[1], center3[0]));
    const Wide weighted_difference_center0_real = center_cosine * difference_center0_real;
    const volatile float difference_difference_center0_real = static_cast<float>(weighted_difference_center0_real - (center_sine * sum_center0_imag));
    const Wide weighted_sum_center0_imag = center_cosine * sum_center0_imag;
    const Wide sum_sum_center0_imag = weighted_sum_center0_imag + (center_sine * difference_center0_real);
    const Wide weighted_difference_center1_real = center_sine * load_sample(difference_center1_real);
    const Wide real_difference_center1_center3 = weighted_difference_center1_real - (center_cosine * load_sample(sum_center3_real));
    const Wide weighted_sum_center3_real = center_sine * load_sample(sum_center3_real);
    const volatile float real_sum_center3_center1 = static_cast<float>(weighted_sum_center3_real + (center_cosine * load_sample(difference_center1_real)));
    store_sample(center0[0], real_difference_center1_center3 + load_sample(difference_difference_center0_real));
    store_sample(center0[1], load_sample(real_sum_center3_center1) + sum_sum_center0_imag);
    store_sample(center1[0], load_sample(difference_difference_center0_real) - real_difference_center1_center3);
    store_sample(center1[1], sum_sum_center0_imag - load_sample(real_sum_center3_center1));
    const Wide weighted_sum_center0_real = center_sine * load_sample(sum_center0_real);
    const volatile float difference_sum_center0_real = static_cast<float>(weighted_sum_center0_real - (center_cosine * load_sample(difference_center0_imag)));
    const Wide weighted_difference_center0_imag = center_sine * load_sample(difference_center0_imag);
    const volatile float sum_difference_center0_imag = static_cast<float>(weighted_difference_center0_imag + (center_cosine * load_sample(sum_center0_real)));
    const Wide weighted_sum_center1_real = center_cosine * load_sample(sum_center1_real);
    const volatile float difference_sum_center1_real = static_cast<float>(weighted_sum_center1_real - (center_sine * load_sample(difference_center1_imag)));
    const Wide weighted_difference_center1_imag = center_cosine * load_sample(difference_center1_imag);
    const Wide sum_difference_center1_imag = weighted_difference_center1_imag + (center_sine * load_sample(sum_center1_real));
    store_sample(center2[0], difference_samples(difference_sum_center0_real, difference_sum_center1_real));
    store_sample(center2[1], load_sample(sum_difference_center0_imag) - sum_difference_center1_imag);
    store_sample(center3[0], sum_samples(difference_sum_center1_real, difference_sum_center0_real));
    store_sample(center3[1], sum_difference_center1_imag + load_sample(sum_difference_center0_imag));
}

// 0x30018af0
void first_inverse(int samples, float* bins, const float* weights) {
    const int quarter = samples >> 2;
    const int half_quarter = quarter >> 1;
    float* const lane0 = bins;
    float* const lane1 = bins + quarter;
    float* const lane2 = bins + 2 * quarter;
    float* const lane3 = bins + 3 * quarter;

    volatile float previous_one_real, previous_one_imag, previous_three_real, previous_three_imag;
    volatile float pair_scale_one, pair_scale_three, diagonal;

    // Lane zero needs no rotation. Seed the paired twiddles for the inner loop.
    const Wide real_sum_lane_2_lane_0 = sum_samples(lane2[0], lane0[0]);
    const Wide negative_lane_0_imag = -load_sample(lane0[1]);
    const Wide imag_difference_lane_0_lane_2_2 = negative_lane_0_imag - load_sample(lane2[1]);
    store_sample_bits(previous_one_imag, 0);
    store_sample_bits(previous_three_real, 0x3f800000);
    store_sample_bits(previous_three_imag, 0);
    const volatile float imag_difference_lane_0_lane_2 = static_cast<float>(imag_difference_lane_0_lane_2_2);
    const volatile float real_difference_lane_0_lane_2 = static_cast<float>(difference_samples(lane0[0], lane2[0]));
    const volatile float imag_difference_lane_2_lane_0 = static_cast<float>(difference_samples(lane2[1], lane0[1]));
    const Wide real_sum_lane_1_lane_3 = sum_samples(lane1[0], lane3[0]);
    const volatile float imag_sum_lane_1_lane_3 = static_cast<float>(sum_samples(lane1[1], lane3[1]));
    const volatile float real_difference_lane_1_lane_3 = static_cast<float>(difference_samples(lane1[0], lane3[0]));
    const volatile float imag_difference_lane_1_lane_3 = static_cast<float>(difference_samples(lane1[1], lane3[1]));
    store_sample(lane0[0], real_sum_lane_1_lane_3 + real_sum_lane_2_lane_0);
    store_sample(lane0[1], difference_samples(imag_difference_lane_0_lane_2, imag_sum_lane_1_lane_3));
    store_sample(lane1[0], real_sum_lane_2_lane_0 - real_sum_lane_1_lane_3);
    store_sample(lane1[1], sum_samples(imag_sum_lane_1_lane_3, imag_difference_lane_0_lane_2));
    store_sample(lane2[0], sum_samples(imag_difference_lane_1_lane_3, real_difference_lane_0_lane_2));
    store_sample(lane2[1], sum_samples(real_difference_lane_1_lane_3, imag_difference_lane_2_lane_0));
    store_sample(lane3[0], difference_samples(real_difference_lane_0_lane_2, imag_difference_lane_1_lane_3));
    store_sample(lane3[1], difference_samples(imag_difference_lane_2_lane_0, real_difference_lane_1_lane_3));
    store_sample_bits(diagonal, load_sample_bits(weights[1]));
    store_sample_bits(pair_scale_three, load_sample_bits(weights[3]));
    store_sample_bits(pair_scale_one, load_sample_bits(weights[2]));
    store_sample(previous_one_real, 1.0L);

    for (int lane = 2, offset = 4; lane < half_quarter - 2; lane += 4, offset += 4) {
        float* const low0 = bins + lane;
        float* const low1 = bins + lane + quarter;
        float* const low2 = bins + lane + 2 * quarter;
        float* const low3 = bins + lane + 3 * quarter;
        float* const high0 = bins + quarter - lane;
        float* const high1 = bins + quarter - lane + quarter;
        float* const high2 = bins + quarter - lane + 2 * quarter;
        float* const high3 = bins + quarter - lane + 3 * quarter;
        const float* const twiddle = weights + offset;
        // Interpolate the odd angle and advance the stored even angle.
        const Wide sum_previous_one_real = sum_samples(previous_one_real, twiddle[0]);
        const volatile float odd_cosine = static_cast<float>(sum_previous_one_real * load_sample(pair_scale_one));
        const Wide sum_previous_one_imag = sum_samples(previous_one_imag, twiddle[1]);
        const volatile float odd_sine = static_cast<float>(sum_previous_one_imag * load_sample(pair_scale_one));
        const Wide sum_previous_three_real = sum_samples(previous_three_real, twiddle[2]);
        const volatile float odd_triple_cosine = static_cast<float>(sum_previous_three_real * load_sample(pair_scale_three));
        const Wide difference_previous_three_imag = difference_samples(previous_three_imag, twiddle[3]);
        const volatile float odd_triple_sine = static_cast<float>(difference_previous_three_imag * load_sample(pair_scale_three));
        const Wide even_cosine = load_sample(twiddle[0]);
        store_sample_bits(previous_one_imag, load_sample_bits(twiddle[1]));
        store_sample_bits(previous_three_real, load_sample_bits(twiddle[2]));
        store_sample(previous_three_imag, -load_sample(twiddle[3]));

        // Butterflies on the two ascending lanes.
        const Wide real_sum_low0_low2 = sum_samples(low0[0], low2[0]);
        const Wide negative_low0_imag = -load_sample(low0[1]);
        const volatile float imag_difference_low0_low2 = static_cast<float>(negative_low0_imag - load_sample(low2[1]));
        const volatile float real_difference_low0_low2 = static_cast<float>(difference_samples(low0[0], low2[0]));
        const volatile float imag_difference_low2_low0 = static_cast<float>(difference_samples(low2[1], low0[1]));
        const volatile float real_sum_low2_next_low0_next = static_cast<float>(sum_samples(low2[2], low0[2]));
        const Wide negative_low0_next_imag = -load_sample(low0[3]);
        const volatile float imag_difference_low0_next_low2_next = static_cast<float>(negative_low0_next_imag - load_sample(low2[3]));
        const volatile float real_difference_low0_next_low2_next = static_cast<float>(difference_samples(low0[2], low2[2]));
        const volatile float imag_difference_low2_next_low0_next = static_cast<float>(difference_samples(low2[3], low0[3]));
        const Wide real_sum_low3_low1 = sum_samples(low3[0], low1[0]);
        const volatile float imag_sum_low3_low1 = static_cast<float>(sum_samples(low3[1], low1[1]));
        const volatile float real_difference_low1_low3 = static_cast<float>(difference_samples(low1[0], low3[0]));
        const volatile float imag_difference_low1_low3 = static_cast<float>(difference_samples(low1[1], low3[1]));
        const volatile float real_sum_low1_next_low3_next = static_cast<float>(sum_samples(low1[2], low3[2]));
        const volatile float imag_sum_low3_next_low1_next = static_cast<float>(sum_samples(low3[3], low1[3]));
        const volatile float real_difference_low1_next_low3_next = static_cast<float>(difference_samples(low1[2], low3[2]));
        const volatile float imag_difference_low1_next_low3_next = static_cast<float>(difference_samples(low1[3], low3[3]));
        store_sample(low0[0], real_sum_low3_low1 + real_sum_low0_low2);
        store_sample(low0[1], difference_samples(imag_difference_low0_low2, imag_sum_low3_low1));
        store_sample(low0[2], sum_samples(real_sum_low1_next_low3_next, real_sum_low2_next_low0_next));
        store_sample(low0[3], difference_samples(imag_difference_low0_next_low2_next, imag_sum_low3_next_low1_next));
        store_sample(low1[0], real_sum_low0_low2 - real_sum_low3_low1);
        store_sample(low1[1], sum_samples(imag_sum_low3_low1, imag_difference_low0_low2));
        store_sample(low1[2], difference_samples(real_sum_low2_next_low0_next, real_sum_low1_next_low3_next));
        store_sample(low1[3], sum_samples(imag_sum_low3_next_low1_next, imag_difference_low0_next_low2_next));
        const Wide sum_imag_difference_low1 = sum_samples(imag_difference_low1_low3, real_difference_low0_low2);
        const Wide sum_real_difference_low1 = sum_samples(real_difference_low1_low3, imag_difference_low2_low0);
        const Wide product_odd_cosine = load_sample(odd_cosine) * sum_imag_difference_low1;
        store_sample(low2[0], product_odd_cosine - (load_sample(odd_sine) * sum_real_difference_low1));
        const Wide product_odd_cosine_2 = load_sample(odd_cosine) * sum_real_difference_low1;
        store_sample(low2[1], product_odd_cosine_2 + (load_sample(odd_sine) * sum_imag_difference_low1));
        const Wide sum_imag_difference_low1_2 = sum_samples(imag_difference_low1_next_low3_next, real_difference_low0_next_low2_next);
        const Wide sum_real_difference_low1_2 = sum_samples(real_difference_low1_next_low3_next, imag_difference_low2_next_low0_next);
        const Wide weighted_sum_imag_difference_low1 = even_cosine * sum_imag_difference_low1_2;
        store_sample(low2[2], weighted_sum_imag_difference_low1 - (load_sample(previous_one_imag) * sum_real_difference_low1_2));
        const Wide weighted_sum_real_difference_low1 = even_cosine * sum_real_difference_low1_2;
        store_sample(low2[3], weighted_sum_real_difference_low1 + (load_sample(previous_one_imag) * sum_imag_difference_low1_2));
        const Wide difference_real_difference_low0 = difference_samples(real_difference_low0_low2, imag_difference_low1_low3);
        const Wide difference_imag_difference_low2 = difference_samples(imag_difference_low2_low0, real_difference_low1_low3);
        const Wide product_odd_triple_sine = load_sample(odd_triple_sine) * difference_imag_difference_low2;
        store_sample(low3[0], product_odd_triple_sine + (load_sample(odd_triple_cosine) * difference_real_difference_low0));
        const Wide product_odd_triple_cosine = load_sample(odd_triple_cosine) * difference_imag_difference_low2;
        store_sample(low3[1], product_odd_triple_cosine - (load_sample(odd_triple_sine) * difference_real_difference_low0));
        const Wide difference_real_difference_low0_2 = difference_samples(real_difference_low0_next_low2_next, imag_difference_low1_next_low3_next);
        const Wide difference_imag_difference_low2_2 = difference_samples(imag_difference_low2_next_low0_next, real_difference_low1_next_low3_next);
        const Wide weighted_difference_imag_difference = load_sample(previous_three_imag) * difference_imag_difference_low2_2;
        store_sample(low3[2], weighted_difference_imag_difference + (load_sample(previous_three_real) * difference_real_difference_low0_2));
        const Wide weighted_difference_imag_difference_2 = load_sample(previous_three_real) * difference_imag_difference_low2_2;
        store_sample(low3[3], weighted_difference_imag_difference_2 - (load_sample(previous_three_imag) * difference_real_difference_low0_2));

        // Butterflies on the two reflected lanes.
        const Wide real_sum_high0_high2 = sum_samples(high0[0], high2[0]);
        const Wide negative_high0_imag = -load_sample(high0[1]);
        const volatile float imag_difference_high0_high2 = static_cast<float>(negative_high0_imag - load_sample(high2[1]));
        const volatile float real_difference_high0_high2 = static_cast<float>(difference_samples(high0[0], high2[0]));
        const volatile float imag_difference_high2_high0 = static_cast<float>(difference_samples(high2[1], high0[1]));
        const volatile float real_sum_high0_prior_high2_prior = static_cast<float>(sum_samples(high0[-2], high2[-2]));
        const Wide negative_high0_prior_imag = -load_sample(high0[-1]);
        const volatile float imag_difference_high0_prior_high2_pr = static_cast<float>(negative_high0_prior_imag - load_sample(high2[-1]));
        const volatile float real_difference_high0_prior_high2_pr = static_cast<float>(difference_samples(high0[-2], high2[-2]));
        const volatile float imag_difference_high2_prior_high0_pr = static_cast<float>(difference_samples(high2[-1], high0[-1]));
        const Wide real_sum_high1_high3 = sum_samples(high1[0], high3[0]);
        const volatile float imag_sum_high1_high3 = static_cast<float>(sum_samples(high1[1], high3[1]));
        const volatile float real_difference_high1_high3 = static_cast<float>(difference_samples(high1[0], high3[0]));
        const volatile float imag_difference_high1_high3 = static_cast<float>(difference_samples(high1[1], high3[1]));
        const volatile float real_sum_high1_prior_high3_prior = static_cast<float>(sum_samples(high1[-2], high3[-2]));
        const volatile float imag_sum_high3_prior_high1_prior = static_cast<float>(sum_samples(high3[-1], high1[-1]));
        const volatile float real_difference_high1_prior_high3_pr = static_cast<float>(difference_samples(high1[-2], high3[-2]));
        const volatile float imag_difference_high1_prior_high3_pr = static_cast<float>(difference_samples(high1[-1], high3[-1]));
        store_sample(high0[0], real_sum_high1_high3 + real_sum_high0_high2);
        store_sample(high0[1], difference_samples(imag_difference_high0_high2, imag_sum_high1_high3));
        store_sample(high0[-2], sum_samples(real_sum_high1_prior_high3_prior, real_sum_high0_prior_high2_prior));
        store_sample(high0[-1], difference_samples(imag_difference_high0_prior_high2_pr, imag_sum_high3_prior_high1_prior));
        store_sample(high1[0], real_sum_high0_high2 - real_sum_high1_high3);
        store_sample(high1[1], sum_samples(imag_sum_high1_high3, imag_difference_high0_high2));
        store_sample(high1[-2], difference_samples(real_sum_high0_prior_high2_prior, real_sum_high1_prior_high3_prior));
        store_sample(high1[-1], sum_samples(imag_sum_high3_prior_high1_prior, imag_difference_high0_prior_high2_pr));
        const Wide sum_imag_difference_high1 = sum_samples(imag_difference_high1_high3, real_difference_high0_high2);
        const Wide sum_real_difference_high1 = sum_samples(real_difference_high1_high3, imag_difference_high2_high0);
        const Wide product_odd_sine = load_sample(odd_sine) * sum_imag_difference_high1;
        store_sample(high2[0], product_odd_sine - (load_sample(odd_cosine) * sum_real_difference_high1));
        const Wide product_odd_sine_2 = load_sample(odd_sine) * sum_real_difference_high1;
        store_sample(high2[1], product_odd_sine_2 + (load_sample(odd_cosine) * sum_imag_difference_high1));
        const Wide sum_imag_difference_high1_2 = sum_samples(imag_difference_high1_prior_high3_pr, real_difference_high0_prior_high2_pr);
        const Wide sum_real_difference_high1_2 = sum_samples(real_difference_high1_prior_high3_pr, imag_difference_high2_prior_high0_pr);
        const Wide weighted_sum_imag_difference_high1 = load_sample(previous_one_imag) * sum_imag_difference_high1_2;
        store_sample(high2[-2], weighted_sum_imag_difference_high1 - (even_cosine * sum_real_difference_high1_2));
        const Wide weighted_sum_real_difference_high1 = load_sample(previous_one_imag) * sum_real_difference_high1_2;
        store_sample(high2[-1], weighted_sum_real_difference_high1 + (even_cosine * sum_imag_difference_high1_2));
        const Wide difference_real_difference_high0 = difference_samples(real_difference_high0_high2, imag_difference_high1_high3);
        const Wide difference_imag_difference_high2 = difference_samples(imag_difference_high2_high0, real_difference_high1_high3);
        const Wide product_odd_triple_cosine_2 = load_sample(odd_triple_cosine) * difference_imag_difference_high2;
        store_sample(high3[0], product_odd_triple_cosine_2 + (load_sample(odd_triple_sine) * difference_real_difference_high0));
        const Wide product_odd_triple_sine_2 = load_sample(odd_triple_sine) * difference_imag_difference_high2;
        store_sample(high3[1], product_odd_triple_sine_2 - (load_sample(odd_triple_cosine) * difference_real_difference_high0));
        const Wide difference_real_difference_high0_2 = difference_samples(real_difference_high0_prior_high2_pr, imag_difference_high1_prior_high3_pr);
        const Wide difference_imag_difference_high2_2 = difference_samples(imag_difference_high2_prior_high0_pr, real_difference_high1_prior_high3_pr);
        const Wide weighted_difference_imag_difference_3 = load_sample(previous_three_real) * difference_imag_difference_high2_2;
        store_sample(high3[-2], weighted_difference_imag_difference_3 + (load_sample(previous_three_imag) * difference_real_difference_high0_2));
        const Wide weighted_difference_imag_difference_4 = load_sample(previous_three_imag) * difference_imag_difference_high2_2;
        store_sample(high3[-1], weighted_difference_imag_difference_4 - (load_sample(previous_three_real) * difference_real_difference_high0_2));
        store_sample(previous_one_real, even_cosine);
    }

    // Close the three lanes around the diagonal with the last twiddle and w[1].
    float* const center0 = bins + half_quarter;
    float* const center1 = bins + half_quarter + quarter;
    float* const center2 = bins + half_quarter + 2 * quarter;
    float* const center3 = bins + half_quarter + 3 * quarter;
    // Interpolate the final odd angle against the diagonal.
    const Wide sum_previous_one_real = sum_samples(previous_one_real, diagonal);
    const Wide adjacent_cosine = sum_previous_one_real * load_sample(pair_scale_one);
    const Wide sum_previous_one_imag = sum_samples(previous_one_imag, diagonal);
    const Wide adjacent_sine = sum_previous_one_imag * load_sample(pair_scale_one);
    const Wide difference_previous_three_real = difference_samples(previous_three_real, diagonal);
    const volatile float adjacent_triple_cosine = static_cast<float>(difference_previous_three_real * load_sample(pair_scale_three));
    const Wide difference_previous_three_imag = difference_samples(previous_three_imag, diagonal);
    const volatile float adjacent_triple_sine = static_cast<float>(difference_previous_three_imag * load_sample(pair_scale_three));

    // Lane just below the diagonal.
    const Wide real_sum_center0_prior_center2_prior = sum_samples(center0[-2], center2[-2]);
    const Wide negative_center0_prior_imag = -load_sample(center0[-1]);
    const volatile float imag_difference_center0_prior_center = static_cast<float>(negative_center0_prior_imag - load_sample(center2[-1]));
    const volatile float real_difference_center0_prior_center = static_cast<float>(difference_samples(center0[-2], center2[-2]));
    const volatile float imag_difference_center2_prior_center = static_cast<float>(difference_samples(center2[-1], center0[-1]));
    const Wide real_sum_center1_prior_center3_prior = sum_samples(center1[-2], center3[-2]);
    const volatile float imag_sum_center1_prior_center3_prior = static_cast<float>(sum_samples(center1[-1], center3[-1]));
    const volatile float real_difference_center1_prior_center = static_cast<float>(difference_samples(center1[-2], center3[-2]));
    const volatile float imag_difference_center1_prior_center = static_cast<float>(difference_samples(center1[-1], center3[-1]));
    store_sample(center0[-2], real_sum_center1_prior_center3_prior + real_sum_center0_prior_center2_prior);
    store_sample(center0[-1], difference_samples(imag_difference_center0_prior_center, imag_sum_center1_prior_center3_prior));
    store_sample(center1[-2], real_sum_center0_prior_center2_prior - real_sum_center1_prior_center3_prior);
    store_sample(center1[-1], sum_samples(imag_sum_center1_prior_center3_prior, imag_difference_center0_prior_center));
    const Wide sum_imag_difference_center1 = sum_samples(imag_difference_center1_prior_center, real_difference_center0_prior_center);
    const Wide sum_real_difference_center1 = sum_samples(real_difference_center1_prior_center, imag_difference_center2_prior_center);
    const Wide product_sum_previous_one = adjacent_cosine * sum_imag_difference_center1;
    store_sample(center2[-2], product_sum_previous_one - (adjacent_sine * sum_real_difference_center1));
    const Wide product_sum_previous_one_2 = adjacent_cosine * sum_real_difference_center1;
    store_sample(center2[-1], product_sum_previous_one_2 + (adjacent_sine * sum_imag_difference_center1));
    const Wide difference_real_difference_center0 = difference_samples(real_difference_center0_prior_center, imag_difference_center1_prior_center);
    const Wide difference_imag_difference_center2 = difference_samples(imag_difference_center2_prior_center, real_difference_center1_prior_center);
    const Wide product_adjacent_triple_sine = load_sample(adjacent_triple_sine) * difference_imag_difference_center2;
    store_sample(center3[-2], product_adjacent_triple_sine + (load_sample(adjacent_triple_cosine) * difference_real_difference_center0));
    const Wide product_adjacent_triple_cosine = load_sample(adjacent_triple_cosine) * difference_imag_difference_center2;
    store_sample(center3[-1], product_adjacent_triple_cosine - (load_sample(adjacent_triple_sine) * difference_real_difference_center0));

    // Diagonal lane.
    const Wide real_sum_center2_center0 = sum_samples(center2[0], center0[0]);
    const Wide negative_center0_imag = -load_sample(center0[1]);
    const volatile float imag_difference_center0_center2 = static_cast<float>(negative_center0_imag - load_sample(center2[1]));
    const volatile float real_difference_center0_center2 = static_cast<float>(difference_samples(center0[0], center2[0]));
    const volatile float imag_difference_center2_center0 = static_cast<float>(difference_samples(center2[1], center0[1]));
    const Wide real_sum_center1_center3 = sum_samples(center1[0], center3[0]);
    const volatile float imag_sum_center3_center1 = static_cast<float>(sum_samples(center3[1], center1[1]));
    const volatile float real_difference_center1_center3 = static_cast<float>(difference_samples(center1[0], center3[0]));
    const volatile float imag_difference_center1_center3 = static_cast<float>(difference_samples(center1[1], center3[1]));
    store_sample(center0[0], real_sum_center1_center3 + real_sum_center2_center0);
    store_sample(center0[1], difference_samples(imag_difference_center0_center2, imag_sum_center3_center1));
    store_sample(center1[0], real_sum_center2_center0 - real_sum_center1_center3);
    store_sample(center1[1], sum_samples(imag_sum_center3_center1, imag_difference_center0_center2));
    const Wide sum_imag_difference_center1_2 = sum_samples(imag_difference_center1_center3, real_difference_center0_center2);
    const Wide sum_real_difference_center1_2 = sum_samples(real_difference_center1_center3, imag_difference_center2_center0);
    const Wide difference_sum_imag_difference = sum_imag_difference_center1_2 - sum_real_difference_center1_2;
    store_sample(center2[0], difference_sum_imag_difference * load_sample(diagonal));
    const Wide sum_sum_real_difference = sum_real_difference_center1_2 + sum_imag_difference_center1_2;
    store_sample(center2[1], sum_sum_real_difference * load_sample(diagonal));
    const Wide difference_real_difference_center0_2 = difference_samples(real_difference_center0_center2, imag_difference_center1_center3);
    const Wide difference_imag_difference_center2_2 = difference_samples(imag_difference_center2_center0, real_difference_center1_center3);
    const Wide sum_difference_imag_difference = difference_imag_difference_center2_2 + difference_real_difference_center0_2;
    store_sample(center3[0], -(sum_difference_imag_difference * load_sample(diagonal)));
    const Wide difference_difference_imag_differenc = difference_imag_difference_center2_2 - difference_real_difference_center0_2;
    store_sample(center3[1], -(difference_difference_imag_differenc * load_sample(diagonal)));

    // Lane just above the diagonal.
    const Wide real_sum_center2_next_center0_next = sum_samples(center2[2], center0[2]);
    const Wide negative_center0_next_imag = -load_sample(center0[3]);
    const volatile float imag_difference_center0_next_center2 = static_cast<float>(negative_center0_next_imag - load_sample(center2[3]));
    const volatile float real_difference_center0_next_center2 = static_cast<float>(difference_samples(center0[2], center2[2]));
    const volatile float imag_difference_center2_next_center0 = static_cast<float>(difference_samples(center2[3], center0[3]));
    const Wide real_sum_center3_next_center1_next = sum_samples(center3[2], center1[2]);
    const volatile float imag_sum_center3_next_center1_next = static_cast<float>(sum_samples(center3[3], center1[3]));
    const volatile float real_difference_center1_next_center3 = static_cast<float>(difference_samples(center1[2], center3[2]));
    const volatile float imag_difference_center1_next_center3 = static_cast<float>(difference_samples(center1[3], center3[3]));
    store_sample(center0[2], real_sum_center3_next_center1_next + real_sum_center2_next_center0_next);
    store_sample(center0[3], difference_samples(imag_difference_center0_next_center2, imag_sum_center3_next_center1_next));
    store_sample(center1[2], real_sum_center2_next_center0_next - real_sum_center3_next_center1_next);
    store_sample(center1[3], sum_samples(imag_sum_center3_next_center1_next, imag_difference_center0_next_center2));
    const Wide sum_imag_difference_center1_3 = sum_samples(imag_difference_center1_next_center3, real_difference_center0_next_center2);
    const Wide sum_real_difference_center1_3 = sum_samples(real_difference_center1_next_center3, imag_difference_center2_next_center0);
    const Wide product_sum_previous_one_3 = adjacent_sine * sum_imag_difference_center1_3;
    store_sample(center2[2], product_sum_previous_one_3 - (adjacent_cosine * sum_real_difference_center1_3));
    const Wide product_sum_previous_one_4 = adjacent_sine * sum_real_difference_center1_3;
    store_sample(center2[3], product_sum_previous_one_4 + (adjacent_cosine * sum_imag_difference_center1_3));
    const Wide difference_real_difference_center0_3 = difference_samples(real_difference_center0_next_center2, imag_difference_center1_next_center3);
    const Wide difference_imag_difference_center2_3 = difference_samples(imag_difference_center2_next_center0, real_difference_center1_next_center3);
    const Wide product_adjacent_triple_cosine_2 = load_sample(adjacent_triple_cosine) * difference_imag_difference_center2_3;
    store_sample(center3[2], product_adjacent_triple_cosine_2 + (load_sample(adjacent_triple_sine) * difference_real_difference_center0_3));
    const Wide product_adjacent_triple_sine_2 = load_sample(adjacent_triple_sine) * difference_imag_difference_center2_3;
    store_sample(center3[3], product_adjacent_triple_sine_2 - (load_sample(adjacent_triple_cosine) * difference_real_difference_center0_3));
}

// 0x300181f0
void first_forward(int samples, float* bins, const float* weights) {
    const int quarter = samples >> 2;
    const int half_quarter = quarter >> 1;
    float* const lane0 = bins;
    float* const lane1 = bins + quarter;
    float* const lane2 = bins + 2 * quarter;
    float* const lane3 = bins + 3 * quarter;

    volatile float previous_one_real, previous_one_imag, previous_three_real, previous_three_imag;
    volatile float pair_scale_one, pair_scale_three, diagonal;

    // Lane zero needs no rotation. Seed the paired twiddles for the inner loop.
    const Wide real_sum_lane_2_lane_0 = sum_samples(lane2[0], lane0[0]);
    const Wide imag_sum_lane_0_lane_2_2 = sum_samples(lane0[1], lane2[1]);
    store_sample_bits(previous_one_imag, 0);
    store_sample_bits(previous_three_real, 0x3f800000);
    const volatile float imag_sum_lane_0_lane_2 = static_cast<float>(imag_sum_lane_0_lane_2_2);
    store_sample_bits(previous_three_imag, 0);
    const volatile float real_difference_lane_0_lane_2 = static_cast<float>(difference_samples(lane0[0], lane2[0]));
    const volatile float imag_difference_lane_0_lane_2 = static_cast<float>(difference_samples(lane0[1], lane2[1]));
    const Wide real_sum_lane_3_lane_1 = sum_samples(lane3[0], lane1[0]);
    const volatile float imag_sum_lane_3_lane_1 = static_cast<float>(sum_samples(lane3[1], lane1[1]));
    const volatile float real_difference_lane_1_lane_3 = static_cast<float>(difference_samples(lane1[0], lane3[0]));
    const volatile float imag_difference_lane_1_lane_3 = static_cast<float>(difference_samples(lane1[1], lane3[1]));
    store_sample(lane0[0], real_sum_lane_3_lane_1 + real_sum_lane_2_lane_0);
    store_sample(lane0[1], sum_samples(imag_sum_lane_3_lane_1, imag_sum_lane_0_lane_2));
    store_sample(lane1[0], real_sum_lane_2_lane_0 - real_sum_lane_3_lane_1);
    store_sample(lane1[1], difference_samples(imag_sum_lane_0_lane_2, imag_sum_lane_3_lane_1));
    store_sample(lane2[0], difference_samples(real_difference_lane_0_lane_2, imag_difference_lane_1_lane_3));
    store_sample(lane2[1], sum_samples(real_difference_lane_1_lane_3, imag_difference_lane_0_lane_2));
    store_sample(lane3[0], sum_samples(imag_difference_lane_1_lane_3, real_difference_lane_0_lane_2));
    store_sample(lane3[1], difference_samples(imag_difference_lane_0_lane_2, real_difference_lane_1_lane_3));
    store_sample_bits(diagonal, load_sample_bits(weights[1]));
    store_sample_bits(pair_scale_three, load_sample_bits(weights[3]));
    store_sample_bits(pair_scale_one, load_sample_bits(weights[2]));
    store_sample(previous_one_real, 1.0L);

    for (int lane = 2, offset = 4; lane < half_quarter - 2; lane += 4, offset += 4) {
        float* const low0 = bins + lane;
        float* const low1 = bins + lane + quarter;
        float* const low2 = bins + lane + 2 * quarter;
        float* const low3 = bins + lane + 3 * quarter;
        float* const high0 = bins + quarter - lane;
        float* const high1 = bins + quarter - lane + quarter;
        float* const high2 = bins + quarter - lane + 2 * quarter;
        float* const high3 = bins + quarter - lane + 3 * quarter;
        const float* const twiddle = weights + offset;
        // Interpolate the odd angle and advance the stored even angle.
        const Wide sum_previous_one_real = sum_samples(previous_one_real, twiddle[0]);
        const volatile float odd_cosine = static_cast<float>(sum_previous_one_real * load_sample(pair_scale_one));
        const Wide sum_previous_one_imag = sum_samples(previous_one_imag, twiddle[1]);
        const volatile float odd_sine = static_cast<float>(sum_previous_one_imag * load_sample(pair_scale_one));
        const Wide sum_previous_three_real = sum_samples(previous_three_real, twiddle[2]);
        const volatile float odd_triple_cosine = static_cast<float>(sum_previous_three_real * load_sample(pair_scale_three));
        const Wide difference_previous_three_imag = difference_samples(previous_three_imag, twiddle[3]);
        const volatile float odd_triple_sine = static_cast<float>(difference_previous_three_imag * load_sample(pair_scale_three));
        const Wide even_cosine = load_sample(twiddle[0]);
        store_sample_bits(previous_one_imag, load_sample_bits(twiddle[1]));
        store_sample_bits(previous_three_real, load_sample_bits(twiddle[2]));
        store_sample(previous_three_imag, -load_sample(twiddle[3]));

        // Butterflies on the two ascending lanes.
        const Wide real_sum_low2_low0 = sum_samples(low2[0], low0[0]);
        const volatile float imag_sum_low0_low2 = static_cast<float>(sum_samples(low0[1], low2[1]));
        const volatile float real_difference_low0_low2 = static_cast<float>(difference_samples(low0[0], low2[0]));
        const volatile float imag_difference_low0_low2 = static_cast<float>(difference_samples(low0[1], low2[1]));
        const volatile float real_sum_low2_next_low0_next = static_cast<float>(sum_samples(low2[2], low0[2]));
        const volatile float imag_sum_low0_next_low2_next = static_cast<float>(sum_samples(low0[3], low2[3]));
        const volatile float real_difference_low0_next_low2_next = static_cast<float>(difference_samples(low0[2], low2[2]));
        const volatile float imag_difference_low0_next_low2_next = static_cast<float>(difference_samples(low0[3], low2[3]));
        const Wide real_sum_low3_low1 = sum_samples(low3[0], low1[0]);
        const volatile float imag_sum_low3_low1 = static_cast<float>(sum_samples(low3[1], low1[1]));
        const volatile float real_difference_low1_low3 = static_cast<float>(difference_samples(low1[0], low3[0]));
        const volatile float imag_difference_low1_low3 = static_cast<float>(difference_samples(low1[1], low3[1]));
        const volatile float real_sum_low3_next_low1_next = static_cast<float>(sum_samples(low3[2], low1[2]));
        const volatile float imag_sum_low3_next_low1_next = static_cast<float>(sum_samples(low3[3], low1[3]));
        const volatile float real_difference_low1_next_low3_next = static_cast<float>(difference_samples(low1[2], low3[2]));
        const volatile float imag_difference_low1_next_low3_next = static_cast<float>(difference_samples(low1[3], low3[3]));
        store_sample(low0[0], real_sum_low3_low1 + real_sum_low2_low0);
        store_sample(low0[1], sum_samples(imag_sum_low3_low1, imag_sum_low0_low2));
        store_sample(low0[2], sum_samples(real_sum_low3_next_low1_next, real_sum_low2_next_low0_next));
        store_sample(low0[3], sum_samples(imag_sum_low3_next_low1_next, imag_sum_low0_next_low2_next));
        store_sample(low1[0], real_sum_low2_low0 - real_sum_low3_low1);
        store_sample(low1[1], difference_samples(imag_sum_low0_low2, imag_sum_low3_low1));
        store_sample(low1[2], difference_samples(real_sum_low2_next_low0_next, real_sum_low3_next_low1_next));
        store_sample(low1[3], difference_samples(imag_sum_low0_next_low2_next, imag_sum_low3_next_low1_next));
        const Wide difference_real_difference_low0 = difference_samples(real_difference_low0_low2, imag_difference_low1_low3);
        const Wide sum_real_difference_low1 = sum_samples(real_difference_low1_low3, imag_difference_low0_low2);
        const Wide product_odd_cosine = load_sample(odd_cosine) * difference_real_difference_low0;
        store_sample(low2[0], product_odd_cosine - (load_sample(odd_sine) * sum_real_difference_low1));
        const Wide product_odd_cosine_2 = load_sample(odd_cosine) * sum_real_difference_low1;
        store_sample(low2[1], product_odd_cosine_2 + (load_sample(odd_sine) * difference_real_difference_low0));
        const Wide difference_real_difference_low0_2 = difference_samples(real_difference_low0_next_low2_next, imag_difference_low1_next_low3_next);
        const Wide sum_real_difference_low1_2 = sum_samples(real_difference_low1_next_low3_next, imag_difference_low0_next_low2_next);
        const Wide weighted_difference_real_difference = even_cosine * difference_real_difference_low0_2;
        store_sample(low2[2], weighted_difference_real_difference - (load_sample(previous_one_imag) * sum_real_difference_low1_2));
        const Wide weighted_sum_real_difference_low1 = even_cosine * sum_real_difference_low1_2;
        store_sample(low2[3], weighted_sum_real_difference_low1 + (load_sample(previous_one_imag) * difference_real_difference_low0_2));
        const Wide sum_imag_difference_low1 = sum_samples(imag_difference_low1_low3, real_difference_low0_low2);
        const Wide difference_imag_difference_low0 = difference_samples(imag_difference_low0_low2, real_difference_low1_low3);
        const Wide product_odd_triple_sine = load_sample(odd_triple_sine) * difference_imag_difference_low0;
        store_sample(low3[0], product_odd_triple_sine + (load_sample(odd_triple_cosine) * sum_imag_difference_low1));
        const Wide product_odd_triple_cosine = load_sample(odd_triple_cosine) * difference_imag_difference_low0;
        store_sample(low3[1], product_odd_triple_cosine - (load_sample(odd_triple_sine) * sum_imag_difference_low1));
        const Wide sum_imag_difference_low1_2 = sum_samples(imag_difference_low1_next_low3_next, real_difference_low0_next_low2_next);
        const Wide difference_imag_difference_low0_2 = difference_samples(imag_difference_low0_next_low2_next, real_difference_low1_next_low3_next);
        const Wide weighted_difference_imag_difference = load_sample(previous_three_imag) * difference_imag_difference_low0_2;
        store_sample(low3[2], weighted_difference_imag_difference + (load_sample(previous_three_real) * sum_imag_difference_low1_2));
        const Wide weighted_difference_imag_difference_2 = load_sample(previous_three_real) * difference_imag_difference_low0_2;
        store_sample(low3[3], weighted_difference_imag_difference_2 - (load_sample(previous_three_imag) * sum_imag_difference_low1_2));

        // Butterflies on the two reflected lanes.
        const Wide real_sum_high0_high2 = sum_samples(high0[0], high2[0]);
        const volatile float imag_sum_high0_high2 = static_cast<float>(sum_samples(high0[1], high2[1]));
        const volatile float real_difference_high0_high2 = static_cast<float>(difference_samples(high0[0], high2[0]));
        const volatile float imag_difference_high0_high2 = static_cast<float>(difference_samples(high0[1], high2[1]));
        const volatile float real_sum_high2_prior_high0_prior = static_cast<float>(sum_samples(high2[-2], high0[-2]));
        const volatile float imag_sum_high0_prior_high2_prior = static_cast<float>(sum_samples(high0[-1], high2[-1]));
        const volatile float real_difference_high0_prior_high2_pr = static_cast<float>(difference_samples(high0[-2], high2[-2]));
        const volatile float imag_difference_high0_prior_high2_pr = static_cast<float>(difference_samples(high0[-1], high2[-1]));
        const Wide real_sum_high1_high3 = sum_samples(high1[0], high3[0]);
        const volatile float imag_sum_high1_high3 = static_cast<float>(sum_samples(high1[1], high3[1]));
        const volatile float real_difference_high1_high3 = static_cast<float>(difference_samples(high1[0], high3[0]));
        const volatile float imag_difference_high1_high3 = static_cast<float>(difference_samples(high1[1], high3[1]));
        const volatile float real_sum_high1_prior_high3_prior = static_cast<float>(sum_samples(high1[-2], high3[-2]));
        const volatile float imag_sum_high1_prior_high3_prior = static_cast<float>(sum_samples(high1[-1], high3[-1]));
        const volatile float real_difference_high1_prior_high3_pr = static_cast<float>(difference_samples(high1[-2], high3[-2]));
        const volatile float imag_difference_high1_prior_high3_pr = static_cast<float>(difference_samples(high1[-1], high3[-1]));
        store_sample(high0[0], real_sum_high1_high3 + real_sum_high0_high2);
        store_sample(high0[1], sum_samples(imag_sum_high1_high3, imag_sum_high0_high2));
        store_sample(high0[-2], sum_samples(real_sum_high1_prior_high3_prior, real_sum_high2_prior_high0_prior));
        store_sample(high0[-1], sum_samples(imag_sum_high1_prior_high3_prior, imag_sum_high0_prior_high2_prior));
        store_sample(high1[0], real_sum_high0_high2 - real_sum_high1_high3);
        store_sample(high1[1], difference_samples(imag_sum_high0_high2, imag_sum_high1_high3));
        store_sample(high1[-2], difference_samples(real_sum_high2_prior_high0_prior, real_sum_high1_prior_high3_prior));
        store_sample(high1[-1], difference_samples(imag_sum_high0_prior_high2_prior, imag_sum_high1_prior_high3_prior));
        const Wide difference_real_difference_high0 = difference_samples(real_difference_high0_high2, imag_difference_high1_high3);
        const Wide sum_real_difference_high1 = sum_samples(real_difference_high1_high3, imag_difference_high0_high2);
        const Wide product_odd_sine = load_sample(odd_sine) * difference_real_difference_high0;
        store_sample(high2[0], product_odd_sine - (load_sample(odd_cosine) * sum_real_difference_high1));
        const Wide product_odd_sine_2 = load_sample(odd_sine) * sum_real_difference_high1;
        store_sample(high2[1], product_odd_sine_2 + (load_sample(odd_cosine) * difference_real_difference_high0));
        const Wide difference_real_difference_high0_2 = difference_samples(real_difference_high0_prior_high2_pr, imag_difference_high1_prior_high3_pr);
        const Wide sum_real_difference_high1_2 = sum_samples(real_difference_high1_prior_high3_pr, imag_difference_high0_prior_high2_pr);
        const Wide weighted_difference_real_difference_2 = load_sample(previous_one_imag) * difference_real_difference_high0_2;
        store_sample(high2[-2], weighted_difference_real_difference_2 - (even_cosine * sum_real_difference_high1_2));
        const Wide weighted_sum_real_difference_high1 = load_sample(previous_one_imag) * sum_real_difference_high1_2;
        store_sample(high2[-1], weighted_sum_real_difference_high1 + (even_cosine * difference_real_difference_high0_2));
        const Wide sum_imag_difference_high1 = sum_samples(imag_difference_high1_high3, real_difference_high0_high2);
        const Wide difference_imag_difference_high0 = difference_samples(imag_difference_high0_high2, real_difference_high1_high3);
        const Wide product_odd_triple_cosine_2 = load_sample(odd_triple_cosine) * difference_imag_difference_high0;
        store_sample(high3[0], product_odd_triple_cosine_2 + (load_sample(odd_triple_sine) * sum_imag_difference_high1));
        const Wide product_odd_triple_sine_2 = load_sample(odd_triple_sine) * difference_imag_difference_high0;
        store_sample(high3[1], product_odd_triple_sine_2 - (load_sample(odd_triple_cosine) * sum_imag_difference_high1));
        const Wide sum_imag_difference_high1_2 = sum_samples(imag_difference_high1_prior_high3_pr, real_difference_high0_prior_high2_pr);
        const Wide difference_imag_difference_high0_2 = difference_samples(imag_difference_high0_prior_high2_pr, real_difference_high1_prior_high3_pr);
        const Wide weighted_difference_imag_difference_3 = load_sample(previous_three_real) * difference_imag_difference_high0_2;
        store_sample(high3[-2], weighted_difference_imag_difference_3 + (load_sample(previous_three_imag) * sum_imag_difference_high1_2));
        const Wide weighted_difference_imag_difference_4 = load_sample(previous_three_imag) * difference_imag_difference_high0_2;
        store_sample(high3[-1], weighted_difference_imag_difference_4 - (load_sample(previous_three_real) * sum_imag_difference_high1_2));
        store_sample(previous_one_real, even_cosine);
    }

    // Close the three lanes around the diagonal with the last twiddle and w[1].
    float* const center0 = bins + half_quarter;
    float* const center1 = bins + half_quarter + quarter;
    float* const center2 = bins + half_quarter + 2 * quarter;
    float* const center3 = bins + half_quarter + 3 * quarter;
    // Interpolate the final odd angle against the diagonal.
    const Wide sum_previous_one_real = sum_samples(previous_one_real, diagonal);
    const Wide adjacent_cosine = sum_previous_one_real * load_sample(pair_scale_one);
    const Wide sum_previous_one_imag = sum_samples(previous_one_imag, diagonal);
    const Wide adjacent_sine = sum_previous_one_imag * load_sample(pair_scale_one);
    const Wide difference_previous_three_real = difference_samples(previous_three_real, diagonal);
    const volatile float adjacent_triple_cosine = static_cast<float>(difference_previous_three_real * load_sample(pair_scale_three));
    const Wide difference_previous_three_imag = difference_samples(previous_three_imag, diagonal);
    const volatile float adjacent_triple_sine = static_cast<float>(difference_previous_three_imag * load_sample(pair_scale_three));

    // Lane just below the diagonal.
    const Wide real_sum_center2_prior_center0_prior = sum_samples(center2[-2], center0[-2]);
    const volatile float imag_sum_center2_prior_center0_prior = static_cast<float>(sum_samples(center2[-1], center0[-1]));
    const volatile float real_difference_center0_prior_center = static_cast<float>(difference_samples(center0[-2], center2[-2]));
    const volatile float imag_difference_center0_prior_center = static_cast<float>(difference_samples(center0[-1], center2[-1]));
    const Wide real_sum_center3_prior_center1_prior = sum_samples(center3[-2], center1[-2]);
    const volatile float imag_sum_center1_prior_center3_prior = static_cast<float>(sum_samples(center1[-1], center3[-1]));
    const volatile float real_difference_center1_prior_center = static_cast<float>(difference_samples(center1[-2], center3[-2]));
    const volatile float imag_difference_center1_prior_center = static_cast<float>(difference_samples(center1[-1], center3[-1]));
    store_sample(center0[-2], real_sum_center3_prior_center1_prior + real_sum_center2_prior_center0_prior);
    store_sample(center0[-1], sum_samples(imag_sum_center1_prior_center3_prior, imag_sum_center2_prior_center0_prior));
    store_sample(center1[-2], real_sum_center2_prior_center0_prior - real_sum_center3_prior_center1_prior);
    store_sample(center1[-1], difference_samples(imag_sum_center2_prior_center0_prior, imag_sum_center1_prior_center3_prior));
    const Wide difference_real_difference_center0 = difference_samples(real_difference_center0_prior_center, imag_difference_center1_prior_center);
    const Wide sum_real_difference_center1 = sum_samples(real_difference_center1_prior_center, imag_difference_center0_prior_center);
    const Wide product_sum_previous_one = adjacent_cosine * difference_real_difference_center0;
    store_sample(center2[-2], product_sum_previous_one - (adjacent_sine * sum_real_difference_center1));
    const Wide product_sum_previous_one_2 = adjacent_cosine * sum_real_difference_center1;
    store_sample(center2[-1], product_sum_previous_one_2 + (adjacent_sine * difference_real_difference_center0));
    const Wide sum_imag_difference_center1 = sum_samples(imag_difference_center1_prior_center, real_difference_center0_prior_center);
    const Wide difference_imag_difference_center0 = difference_samples(imag_difference_center0_prior_center, real_difference_center1_prior_center);
    const Wide product_adjacent_triple_sine = load_sample(adjacent_triple_sine) * difference_imag_difference_center0;
    store_sample(center3[-2], product_adjacent_triple_sine + (load_sample(adjacent_triple_cosine) * sum_imag_difference_center1));
    const Wide product_adjacent_triple_cosine = load_sample(adjacent_triple_cosine) * difference_imag_difference_center0;
    store_sample(center3[-1], product_adjacent_triple_cosine - (load_sample(adjacent_triple_sine) * sum_imag_difference_center1));

    // Diagonal lane.
    const Wide real_sum_center0_center2 = sum_samples(center0[0], center2[0]);
    const volatile float imag_sum_center0_center2 = static_cast<float>(sum_samples(center0[1], center2[1]));
    const volatile float real_difference_center0_center2 = static_cast<float>(difference_samples(center0[0], center2[0]));
    const volatile float imag_difference_center0_center2 = static_cast<float>(difference_samples(center0[1], center2[1]));
    const Wide real_sum_center3_center1 = sum_samples(center3[0], center1[0]);
    const volatile float imag_sum_center3_center1 = static_cast<float>(sum_samples(center3[1], center1[1]));
    const volatile float real_difference_center1_center3 = static_cast<float>(difference_samples(center1[0], center3[0]));
    const volatile float imag_difference_center1_center3 = static_cast<float>(difference_samples(center1[1], center3[1]));
    store_sample(center0[0], real_sum_center3_center1 + real_sum_center0_center2);
    store_sample(center0[1], sum_samples(imag_sum_center3_center1, imag_sum_center0_center2));
    store_sample(center1[0], real_sum_center0_center2 - real_sum_center3_center1);
    store_sample(center1[1], difference_samples(imag_sum_center0_center2, imag_sum_center3_center1));
    const Wide difference_real_difference_center0_2 = difference_samples(real_difference_center0_center2, imag_difference_center1_center3);
    const Wide sum_real_difference_center1_2 = sum_samples(real_difference_center1_center3, imag_difference_center0_center2);
    const Wide real_difference_center0_center1 = difference_real_difference_center0_2 - sum_real_difference_center1_2;
    store_sample(center2[0], real_difference_center0_center1 * load_sample(diagonal));
    const Wide real_sum_center1_center0 = sum_real_difference_center1_2 + difference_real_difference_center0_2;
    store_sample(center2[1], real_sum_center1_center0 * load_sample(diagonal));
    const Wide sum_imag_difference_center1_2 = sum_samples(imag_difference_center1_center3, real_difference_center0_center2);
    const Wide difference_imag_difference_center0_2 = difference_samples(imag_difference_center0_center2, real_difference_center1_center3);
    const Wide imag_sum_center0_center1 = difference_imag_difference_center0_2 + sum_imag_difference_center1_2;
    store_sample(center3[0], -(imag_sum_center0_center1 * load_sample(diagonal)));
    const Wide imag_difference_center0_center1 = difference_imag_difference_center0_2 - sum_imag_difference_center1_2;
    store_sample(center3[1], -(imag_difference_center0_center1 * load_sample(diagonal)));

    // Lane just above the diagonal.
    const Wide real_sum_center2_next_center0_next = sum_samples(center2[2], center0[2]);
    const volatile float imag_sum_center0_next_center2_next = static_cast<float>(sum_samples(center0[3], center2[3]));
    const volatile float real_difference_center0_next_center2 = static_cast<float>(difference_samples(center0[2], center2[2]));
    const volatile float imag_difference_center0_next_center2 = static_cast<float>(difference_samples(center0[3], center2[3]));
    const Wide real_sum_center1_next_center3_next = sum_samples(center1[2], center3[2]);
    const volatile float imag_sum_center3_next_center1_next = static_cast<float>(sum_samples(center3[3], center1[3]));
    const volatile float real_difference_center1_next_center3 = static_cast<float>(difference_samples(center1[2], center3[2]));
    const volatile float imag_difference_center1_next_center3 = static_cast<float>(difference_samples(center1[3], center3[3]));
    store_sample(center0[2], real_sum_center1_next_center3_next + real_sum_center2_next_center0_next);
    store_sample(center0[3], sum_samples(imag_sum_center3_next_center1_next, imag_sum_center0_next_center2_next));
    store_sample(center1[2], real_sum_center2_next_center0_next - real_sum_center1_next_center3_next);
    store_sample(center1[3], difference_samples(imag_sum_center0_next_center2_next, imag_sum_center3_next_center1_next));
    const Wide difference_real_difference_center0_3 = difference_samples(real_difference_center0_next_center2, imag_difference_center1_next_center3);
    const Wide sum_real_difference_center1_3 = sum_samples(real_difference_center1_next_center3, imag_difference_center0_next_center2);
    const Wide product_sum_previous_one_3 = adjacent_sine * difference_real_difference_center0_3;
    store_sample(center2[2], product_sum_previous_one_3 - (adjacent_cosine * sum_real_difference_center1_3));
    const Wide product_sum_previous_one_4 = adjacent_sine * sum_real_difference_center1_3;
    store_sample(center2[3], product_sum_previous_one_4 + (adjacent_cosine * difference_real_difference_center0_3));
    const Wide sum_imag_difference_center1_3 = sum_samples(imag_difference_center1_next_center3, real_difference_center0_next_center2);
    const Wide difference_imag_difference_center0_3 = difference_samples(imag_difference_center0_next_center2, real_difference_center1_next_center3);
    const Wide product_adjacent_triple_cosine_2 = load_sample(adjacent_triple_cosine) * difference_imag_difference_center0_3;
    store_sample(center3[2], product_adjacent_triple_cosine_2 + (load_sample(adjacent_triple_sine) * sum_imag_difference_center1_3));
    const Wide product_adjacent_triple_sine_2 = load_sample(adjacent_triple_sine) * difference_imag_difference_center0_3;
    store_sample(center3[3], product_adjacent_triple_sine_2 - (load_sample(adjacent_triple_cosine) * sum_imag_difference_center1_3));
}

// 0x3001a420 (primary), 0x3001a4c0 (secondary).
template <bool Secondary>
void finish_quarters(int samples, float* bins, int count, const float* weights) {
    if (samples == 128) {
        const float* const primary = weights + count - 8;
        const float* const secondary = weights + count - 32;
        finish_16_primary(bins, primary);
        finish_16_secondary(bins + 32, secondary);
        finish_16_primary(bins + 64, primary);
        if constexpr (Secondary) finish_16_secondary(bins + 96, secondary);
        else finish_16_primary(bins + 96, primary);
    } else {
        const float* const table = weights + count - 16;
        finish_8_primary(bins, table);
        finish_8_secondary(bins + 16, table);
        finish_8_primary(bins + 32, table);
        if constexpr (Secondary) finish_8_secondary(bins + 48, table);
        else finish_8_primary(bins + 48, table);
    }
}

template <bool Secondary, bool Finish>
void apply_middle(int samples, float* bins, int count, const float* weights) {
    if constexpr (Secondary) middle_secondary(samples, bins, weights + count - samples);
    else middle_primary(samples, bins, weights + count - (samples >> 1));
    if constexpr (Finish) finish_quarters<Secondary>(samples, bins, count, weights);
}

// 0x30019540. Visit the left three children at each spacing, then the last child.
template <bool Finish>
void primary_layer(int samples, int span, float* bins, int count, const float* weights) {
    for (int spacing = span; spacing < samples; spacing *= 4) {
        for (int offset = spacing - span; offset < samples; offset += 4 * spacing) {
            apply_middle<false, Finish>(span, bins + offset, count, weights);
            apply_middle<true, Finish>(span, bins + offset + spacing, count, weights);
            apply_middle<false, Finish>(span, bins + offset + 2 * spacing, count, weights);
        }
    }
    apply_middle<false, Finish>(span, bins + samples - span, count, weights);
}

// 0x300197b0. Each half follows the same middle-stage pattern.
template <bool Finish>
void secondary_layer(int half, int span, float* bins, int count, const float* weights) {
    for (int spacing = span; spacing < half; spacing *= 4) {
        for (int offset = spacing - span; offset < half; offset += 2 * spacing) {
            apply_middle<false, Finish>(span, bins + offset, count, weights);
            apply_middle<false, Finish>(span, bins + offset + half, count, weights);
        }
        for (int offset = 2 * spacing - span; offset < half; offset += 4 * spacing) {
            apply_middle<true, Finish>(span, bins + offset, count, weights);
            apply_middle<true, Finish>(span, bins + offset + half, count, weights);
        }
    }
}

template <bool Secondary>
void finish_middle_tree(int samples, float* bins, int count, const float* weights) {
    int span = samples >> 2;
    const int half = samples >> 1;
    for (; span > 128; span >>= 2) {
        if constexpr (Secondary) secondary_layer<false>(half, span, bins, count, weights);
        else primary_layer<false>(samples, span, bins, count, weights);
    }
    if constexpr (Secondary) secondary_layer<true>(half, span, bins, count, weights);
    else primary_layer<true>(samples, span, bins, count, weights);
}

// 0x30019400 (primary), 0x300194a0 (secondary). The fourth call is a loop.
template <bool Secondary>
void recursive_middle(int samples, float* bins, int count, const float* weights) {
    apply_middle<Secondary, false>(samples, bins, count, weights);
    while (samples > 512) {
        samples >>= 2;
        recursive_middle<false>(samples, bins, count, weights);
        recursive_middle<true>(samples, bins + samples, count, weights);
        recursive_middle<false>(samples, bins + 2 * samples, count, weights);
        bins += 3 * samples;
        apply_middle<Secondary, false>(samples, bins, count, weights);
    }
    finish_middle_tree<Secondary>(samples, bins, count, weights);
}

// 0x30017710 (forward), 0x30017840 (inverse).
template <bool Inverse>
void complex_transform(int samples, float* bins, std::uint32_t* scratch,
    int count, const float* weights) {
    if (samples > 32) {
        const int quarter = samples >> 2;
        const float* const first_weights = weights + count - quarter;
        if constexpr (Inverse) first_inverse(samples, bins, first_weights);
        else first_forward(samples, bins, first_weights);
        if (samples > 512) {
            recursive_middle<false>(quarter, bins, count, weights);
            recursive_middle<true>(quarter, bins + quarter, count, weights);
            recursive_middle<false>(quarter, bins + 2 * quarter, count, weights);
            recursive_middle<false>(quarter, bins + 3 * quarter, count, weights);
        } else if (quarter > 32) {
            finish_middle_tree<false>(samples, bins, count, weights);
        } else {
            finish_quarters<false>(samples, bins, count, weights);
        }
        bit_reverse<Inverse>(samples, scratch, bins);
    } else if (samples > 8) {
        if (samples == 32) {
            finish_16_primary(bins, weights + count - 8);
            if constexpr (Inverse) reorder_inverse_16(bins);
            else reorder_forward_16(bins);
        } else {
            finish_8_primary(bins, weights);
            if constexpr (Inverse) reorder_inverse_8(bins);
            else reorder_forward_8(bins);
        }
    } else if (samples == 8) {
        if constexpr (Inverse) finish_inverse_4(bins);
        else finish_forward_4(bins);
    } else if (samples == 4) {
        finish_2(bins);
    }
}

} // namespace

// 0x300173e0
void __cdecl inverse_audio_transform_300173e0(std::int32_t samples, std::int32_t direction,
    float* bins, std::uint32_t* scratch, float* weights) {
    int complex_count = static_cast<int>(scratch[0]);
    if (samples > 4 * complex_count) {
        complex_count = samples >> 2;
        build_complex_weights(complex_count, scratch, weights);
    }
    int real_count = static_cast<int>(scratch[1]);
    if (samples > 4 * real_count) {
        real_count = samples >> 2;
        build_real_weights(real_count, scratch, weights + complex_count);
    }

    if (direction < 0) {
        const Wide nyquist = difference_samples(bins[0], bins[1]) * 0.5L;
        store_sample(bins[1], nyquist);
        store_sample(bins[0], load_sample(bins[0]) - nyquist);
        if (samples > 4) mix_real_inverse(samples, bins, real_count, weights + complex_count);
        if (samples >= 4) complex_transform<true>(samples, bins, scratch + 2, complex_count, weights);
    } else {
        if (samples >= 4) complex_transform<false>(samples, bins, scratch + 2, complex_count, weights);
        if (samples > 4) mix_real_forward(samples, bins, real_count, weights + complex_count);
        const Wide nyquist = difference_samples(bins[0], bins[1]);
        store_sample(bins[0], sum_samples(bins[0], bins[1]));
        store_sample(bins[1], nyquist);
    }
}

} // namespace bink
