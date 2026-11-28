#include "dxg_surface_filter_math.h"

#pragma STDC FENV_ACCESS ON
#if defined(NR2003_DXG_EXTENDED_FILTER_MATH)
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);
#endif

namespace nr::graphics {

namespace {

volatile unsigned short linear_control_word_100c70d4;
volatile unsigned short dxt_control_word_100c7cd0;

long double unsigned_extent(unsigned value) {
    const auto converted = static_cast<long double>(static_cast<int>(value));
    return value & 0x80000000u ? converted + 0x1p32L : converted;
}

// 1008647A and 1008AE9A. Keep the legacy control word and FISTP result.
int floor_tap(double position, unsigned short truncation, float& floor_single) {
    static constexpr unsigned short floor_control = 0x173f;
    int index;
    asm volatile("fldcw %3\n\tfldl %2\n\tfrndint\n\tfldcw %4\n\tfstps %1\n\tflds %1\n\tfistpl %0"
                 : "=m"(index), "=m"(floor_single)
                 : "m"(position), "m"(floor_control), "m"(truncation) : "st", "memory");
    return index;
}

template<unsigned Tap, unsigned Spills>
long double box_add(long double sum, float sample) {
    sum += sample;
    if constexpr (Spills & (1u << Tap)) return static_cast<float>(sum);
    else return sum;
}

// 1006D3CF / 1006D7F2. Each bit marks a single-precision store.
template<bool Volume, float FloatPixel::*Channel, unsigned Spills>
float box_channel(const FloatPixel* a, const FloatPixel* b, const FloatPixel* c, const FloatPixel* d,
                  unsigned right) {
    long double sum = a[right].*Channel;
    sum = box_add<2, Spills>(sum, a->*Channel);
    sum = box_add<3, Spills>(sum, b->*Channel);
    sum = box_add<4, Spills>(sum, b[right].*Channel);
    if constexpr (Volume) {
        sum = box_add<5, Spills>(sum, c->*Channel);
        sum = box_add<6, Spills>(sum, c[right].*Channel);
        sum = box_add<7, Spills>(sum, d->*Channel);
        sum = box_add<8, Spills>(sum, d[right].*Channel);
    }
    return static_cast<float>(sum * (Volume ? 0.125L : 0.25L));
}

template<bool Volume>
void write_box(FloatPixel* out, unsigned width, unsigned right, const FloatPixel* a, const FloatPixel* b,
               const FloatPixel* c, const FloatPixel* d) {
    for (unsigned x = 0; x < width; ++x) {
        const unsigned left = 2 * x;
        if constexpr (Volume) {
            out[x].red = box_channel<true, &FloatPixel::red,    0x138>(a + left, b + left, c + left, d + left, right);
            out[x].green = box_channel<true, &FloatPixel::green,0x070>(a + left, b + left, c + left, d + left, right);
            out[x].blue = box_channel<true, &FloatPixel::blue,  0x0e4>(a + left, b + left, c + left, d + left, right);
            out[x].alpha = box_channel<true, &FloatPixel::alpha,0x1cc>(a + left, b + left, c + left, d + left, right);
        } else {
            out[x].red = box_channel<false, &FloatPixel::red,    0x18>(a + left, b + left, nullptr, nullptr, right);
            out[x].green = box_channel<false, &FloatPixel::green,0x10>(a + left, b + left, nullptr, nullptr, right);
            out[x].blue = box_channel<false, &FloatPixel::blue,  0x04>(a + left, b + left, nullptr, nullptr, right);
            out[x].alpha = box_channel<false, &FloatPixel::alpha,0x0c>(a + left, b + left, nullptr, nullptr, right);
        }
    }
}

template<float FloatPixel::*Channel>
long double blend_x(const FloatPixel* row, const LinearTap& x) {
    long double second = static_cast<long double>(x.second_weight) * (row[x.second].*Channel);
    if constexpr (Channel != &FloatPixel::alpha) second = static_cast<float>(second);
    long double first = static_cast<long double>(x.first_weight) * (row[x.first].*Channel);
    if constexpr (Channel != &FloatPixel::red) first = static_cast<float>(first);
    const auto sum = first + second;
    if constexpr (Channel == &FloatPixel::alpha) return sum;
    else return static_cast<float>(sum);
}

template<float FloatPixel::*Channel>
long double weighted_axis(long double sample, float weight) {
    const auto product = sample * weight;
    if constexpr (Channel == &FloatPixel::alpha) return product;
    else return static_cast<float>(product);
}

template<float FloatPixel::*Channel>
long double blend_pair(long double first, long double second) {
    const auto sum = first + second;
    if constexpr (Channel == &FloatPixel::alpha) return sum;
    else return static_cast<float>(sum);
}

template<float FloatPixel::*Channel>
long double blend_y(const FloatPixel* first, const FloatPixel* second, const LinearTap& x, const LinearTap& y) {
    const auto last = weighted_axis<Channel>(blend_x<Channel>(second, x), y.second_weight);
    const auto start = weighted_axis<Channel>(blend_x<Channel>(first, x), y.first_weight);
    return blend_pair<Channel>(start, last);
}

// 1006DF41 / 1006E3C9. Blend X, Y, then Z, starting each pair with its second tap.
template<bool Volume, float FloatPixel::*Channel>
float linear_channel(const LinearTap& x, const LinearTap& y, const LinearTap* z,
                     const FloatPixel* first_a, const FloatPixel* second_a,
                     const FloatPixel* first_b, const FloatPixel* second_b) {
    if constexpr (Volume) {
        const auto last = weighted_axis<Channel>(blend_y<Channel>(first_b, second_b, x, y), z->second_weight);
        const auto start = weighted_axis<Channel>(blend_y<Channel>(first_a, second_a, x, y), z->first_weight);
        return static_cast<float>(blend_pair<Channel>(start, last));
    } else {
        return static_cast<float>(blend_y<Channel>(first_a, second_a, x, y));
    }
}

template<bool Volume>
void write_linear(FloatPixel* out, unsigned width, const LinearTap* x, const LinearTap& y, const LinearTap* z,
                  const FloatPixel* first_a, const FloatPixel* second_a,
                  const FloatPixel* first_b, const FloatPixel* second_b) {
    for (unsigned col = 0; col < width; ++col) {
        const auto& tap = x[col];
        out[col].red = linear_channel<Volume, &FloatPixel::red>(tap, y, z, first_a, second_a, first_b, second_b);
        out[col].green = linear_channel<Volume, &FloatPixel::green>(tap, y, z, first_a, second_a, first_b, second_b);
        out[col].blue = linear_channel<Volume, &FloatPixel::blue>(tap, y, z, first_a, second_a, first_b, second_b);
        out[col].alpha = linear_channel<Volume, &FloatPixel::alpha>(tap, y, z, first_a, second_a, first_b, second_b);
    }
}

// 1008647A, finite path. The input has already spilled to binary64.
long double area_floor(double position) {
    static constexpr unsigned short floor_control = 0x173f;
    unsigned short previous;
    long double rounded;
    asm volatile("fstcw %1\n\tfldcw %3\n\tfldl %2\n\tfrndint\n\tfldcw %1"
                 : "=t"(rounded), "=m"(previous) : "m"(position), "m"(floor_control) : "memory");
    return rounded;
}

// 10085CE4. Preserve the caller's x87 control word around the qword store.
unsigned area_integer(long double value) {
    unsigned short previous;
    asm volatile("fstcw %0" : "=m"(previous));
    const auto toward_zero = static_cast<unsigned short>(previous | 0x0c00u);
    long long integer;
    asm volatile("fldcw %2\n\tfistpll %0\n\tfldcw %3"
                 : "=m"(integer) : "t"(value), "m"(toward_zero), "m"(previous) : "st", "memory");
    return static_cast<unsigned>(integer);
}

void add_area_pixel(FloatPixel& out, const FloatPixel& in, long double weight) {
    // Spill every channel after every contribution, not once per output pixel.
    out.red = static_cast<float>(weight * in.red + out.red);
    out.green = static_cast<float>(weight * in.green + out.green);
    out.blue = static_cast<float>(weight * in.blue + out.blue);
    out.alpha = static_cast<float>(weight * in.alpha + out.alpha);
}

void add_area_taps(FloatPixel* out, const FloatPixel& in, const AreaSpan& x, float y) {
    for (const auto& tap : x)
        add_area_pixel(out[tap.index], in, static_cast<long double>(tap.weight) * y);
}

void add_area_taps(FloatPixel* out, const FloatPixel& in, const AreaSpan& x, float y, float z) {
    for (const auto& tap : x)
        add_area_pixel(out[tap.index], in, (static_cast<long double>(tap.weight) * y) * z);
}

template<class T>
T read_block_word(const void* address) {
    T value;
    __builtin_memcpy(&value, address, sizeof(value));
    return value;
}

template<class T>
void write_block_word(void* address, T value) {
    __builtin_memcpy(address, &value, sizeof(value));
}

unsigned read_block_indices24(const unsigned char* bytes) {
    return bytes[0] | (unsigned(bytes[1]) << 8) | (unsigned(bytes[2]) << 16);
}

float scale_block_sample(unsigned sample, float scale) {
    return static_cast<float>(static_cast<long double>(sample) * scale);
}

// 10077610. The component products round before interpolation.
FloatPixel unpack_565(unsigned short word) {
    return {
        scale_block_sample(word >> 11, 0x1.084210p-5f),
        scale_block_sample((word >> 5) & 63u, 0x1.041042p-6f),
        scale_block_sample(word & 31u, 0x1.084210p-5f),
        1.0f,
    };
}

long double block_delta(float first, float second) {
    return static_cast<long double>(second) - first;
}

float interpolate_block_channel(float first, long double delta, float weight) {
    return static_cast<float>(delta * weight + first);
}

void interpolate_block_colors(FloatPixel* palette, bool opaque) {
    const auto& first = palette[0];
    const auto& second = palette[1];
    auto& middle = palette[2];
    if (!opaque) {
        middle = {
            interpolate_block_channel(first.red, block_delta(first.red, second.red), 0.5f),
            interpolate_block_channel(first.green, block_delta(first.green, second.green), 0.5f),
            interpolate_block_channel(first.blue, block_delta(first.blue, second.blue), 0.5f),
            1.0f,
        };
        palette[3] = {};
        return;
    }
    // The fourth color uses the spilled green and blue differences, not red.
    constexpr float third = 0x1.555556p-2f;
    constexpr float two_thirds = 0x1.555556p-1f;
    const auto red = block_delta(first.red, second.red);
    middle.red = interpolate_block_channel(first.red, red, third);
    const auto green = block_delta(first.green, second.green);
    const volatile float green_single = static_cast<float>(green);
    middle.green = interpolate_block_channel(first.green, green, third);
    const auto blue = block_delta(first.blue, second.blue);
    const volatile float blue_single = static_cast<float>(blue);
    middle.blue = interpolate_block_channel(first.blue, blue, third);
    middle.alpha = 1.0f;
    palette[3] = {
        interpolate_block_channel(first.red, red, two_thirds),
        interpolate_block_channel(first.green, green_single, two_thirds),
        interpolate_block_channel(first.blue, blue_single, two_thirds),
        1.0f,
    };
}

// 1007765C. The stored alpha stays unchanged.
void unpremultiply_block(FloatPixel* pixels) {
    for (unsigned i = 0; i != 16; ++i) {
        auto& pixel = pixels[i];
        const auto alpha = pixel.alpha;
        if (alpha == 0.0f) {
            pixel.red = pixel.green = pixel.blue = 0.0f;
        } else if (alpha < 1.0f) {
            const auto scale = 1.0L / alpha;
            pixel.red = pixel.red < alpha ? static_cast<float>(pixel.red * scale) : 1.0f;
            pixel.green = pixel.green < alpha ? static_cast<float>(pixel.green * scale) : 1.0f;
            pixel.blue = pixel.blue < alpha ? static_cast<float>(pixel.blue * scale) : 1.0f;
        }
    }
}

// 100776DA. The premultiplied formats pass a separate block to the encoder.
void premultiply_block(FloatPixel* out, const FloatPixel* in) {
    for (unsigned i = 0; i != 16; ++i) {
        const auto& pixel = in[i];
        const auto alpha = static_cast<long double>(pixel.alpha);
        out[i] = {
            static_cast<float>(alpha * pixel.red),
            static_cast<float>(alpha * pixel.green),
            static_cast<float>(alpha * pixel.blue),
            pixel.alpha,
        };
    }
}

// 1007770A. Block encoders share this saved control word.
void begin_dxt_truncation() {
    unsigned short saved;
    asm volatile("fnstcw %0" : "=m"(saved));
    const auto truncation = static_cast<unsigned short>(saved | 0x0c00);
    asm volatile("fldcw %0" :: "m"(truncation) : "memory");
    dxt_control_word_100c7cd0 = saved;
}

void end_dxt_truncation() {
    asm volatile("fldcw %0" :: "m"(dxt_control_word_100c7cd0) : "memory");
}

int dxt_store_integer(float sample) {
    int result;
    asm volatile("fistpl %0" : "=m"(result) : "t"(sample) : "st", "memory");
    return result;
}

void spread_dxt_error(float* errors, unsigned i, long double difference) {
    const auto column = i & 3u;
    if (column != 3) errors[i + 1] = static_cast<float>(difference * (7.0f / 16) + errors[i + 1]);
    if (i >= 12) return;
    if (column != 0) errors[i + 3] = static_cast<float>(difference * (3.0f / 16) + errors[i + 3]);
    errors[i + 4] = static_cast<float>(difference * (5.0f / 16) + errors[i + 4]);
    if (column != 3) errors[i + 5] = static_cast<float>(difference * (1.0f / 16) + errors[i + 5]);
}

// 10078BB0. Quantize and spread the alpha error in row order.
void encode_explicit_alpha(unsigned char* encoded, const FloatPixel* pixels) {
    write_block_word(encoded, 0u);
    write_block_word(encoded + 4, 0u);
    float errors[16]{};
    begin_dxt_truncation();
    for (unsigned i = 0; i != 16; ++i) {
        const auto corrected = static_cast<long double>(errors[i]) + pixels[i].alpha;
        const volatile float spill = static_cast<float>(corrected);
        const auto index = dxt_store_integer(static_cast<float>(corrected * 15.0L + 0.5L));
        auto* word = encoded + (i / 8) * 4;
        write_block_word(word, (read_block_word<unsigned>(word) >> 4) | (unsigned(index) << 28));
        const auto difference = static_cast<long double>(spill) - unsigned_extent(unsigned(index)) * 0x1.111112p-4f;
        spread_dxt_error(errors, i, difference);
    }
    end_dxt_truncation();
}

struct Dxt5AlphaRange {
    float low, high;
};

struct Dxt5AlphaWeights {
    float low, high;
};

constexpr Dxt5AlphaWeights dxt5_weights_6[] = {
    {1.0f, 0.0f}, {0x1.99999ap-1f, 0x1.99999ap-3f},
    {0x1.333334p-1f, 0x1.99999ap-2f}, {0x1.99999ap-2f, 0x1.333334p-1f},
    {0x1.99999ap-3f, 0x1.99999ap-1f}, {0.0f, 1.0f},
};

// The last high weight at 1009E990 is 8/7, not 1.
constexpr Dxt5AlphaWeights dxt5_weights_8[] = {
    {1.0f, 0.0f}, {0x1.b6db6ep-1f, 0x1.24924ap-3f},
    {0x1.6db6dcp-1f, 0x1.24924ap-2f}, {0x1.24924ap-1f, 0x1.b6db6ep-2f},
    {0x1.b6db6ep-2f, 0x1.24924ap-1f}, {0x1.24924ap-2f, 0x1.6db6dcp-1f},
    {0x1.24924ap-3f, 0x1.b6db6ep-1f}, {0.0f, 0x1.24924ap+0f},
};

constexpr unsigned dxt5_codes_6[] = {0, 2, 3, 4, 5, 1};
constexpr unsigned dxt5_codes_8[] = {0, 2, 3, 4, 5, 6, 7, 1};
constexpr float dxt5_byte_scale = 0x1.010102p-8f;

int round_dxt5_index(long double scaled) {
    return dxt_store_integer(static_cast<float>(scaled + 0.5L));
}

// 10078CEF. Keep the corrected value in x87 for rounding and spill it for error.
Dxt5AlphaRange prepare_dxt5_samples(float (&samples)[16], const FloatPixel* pixels) {
    Dxt5AlphaRange extrema{pixels[0].alpha, pixels[0].alpha};
    float errors[16]{};
    begin_dxt_truncation();
    for (unsigned i = 0; i != 16; ++i) {
        const auto corrected = static_cast<long double>(errors[i]) + pixels[i].alpha;
        const volatile float spill = static_cast<float>(corrected);
        const auto index = round_dxt5_index(corrected * 255.0L);
        const auto quantized = static_cast<long double>(index) * dxt5_byte_scale;
        const bool new_low = quantized < extrema.low;
        samples[i] = static_cast<float>(quantized);
        if (new_low) extrema.low = samples[i];
        else if (quantized > extrema.high) extrema.high = samples[i];
        spread_dxt_error(errors, i, static_cast<long double>(spill) - quantized);
    }
    end_dxt_truncation();
    return extrema;
}

bool dxt5_uses_zero(float low, float sample) {
    return static_cast<long double>(low) * 0.5L >= sample;
}

bool dxt5_uses_one(float high, float sample) {
    return (static_cast<long double>(high) + 1.0L) * 0.5L <= sample;
}

float clamp_dxt5_endpoint(float endpoint) {
    return endpoint < 0.0f ? 0.0f : (endpoint > 1.0f ? 1.0f : endpoint);
}

// 10077827. Reassign samples and refine the two endpoints up to eight times.
Dxt5AlphaRange fit_dxt5_endpoints(const float (&samples)[16], bool six) {
    float low = 1.0f, high = 0.0f;
    for (float sample : samples) {
        if (sample < low && (!six || sample > 0.0f)) low = sample;
        if (sample > high && (!six || sample < 1.0f)) high = sample;
    }
    const unsigned last = six ? 5 : 7;
    const float limit = six ? 5.0f : 7.0f;
    const auto* weights = six ? dxt5_weights_6 : dxt5_weights_8;
    begin_dxt_truncation();
    for (unsigned iteration = 0; iteration != 8; ++iteration) {
        const auto span = static_cast<long double>(high) - low;
        if (span < 0x1p-8f) break;
        const auto scale = static_cast<float>(limit / span);
        float palette[8];
        for (unsigned i = 0; i <= last; ++i) {
            const auto high_part = static_cast<long double>(high) * weights[i].high;
            const auto low_part = static_cast<long double>(low) * weights[i].low;
            palette[i] = static_cast<float>(high_part + low_part);
        }
        float low_error = 0.0f, high_error = 0.0f;
        float low_weight = 0.0f, high_weight = 0.0f;
        for (float sample : samples) {
            const auto projected = (static_cast<long double>(sample) - low) * scale;
            unsigned i;
            if (projected <= 0.0L) {
                if (six && dxt5_uses_zero(low, sample)) continue;
                i = 0;
            } else if (projected >= limit) {
                if (six && dxt5_uses_one(high, sample)) continue;
                i = last;
            } else {
                i = static_cast<unsigned>(round_dxt5_index(projected));
                if (i > last) continue;
            }
            const auto difference = static_cast<long double>(sample) - palette[i];
            const auto a = static_cast<long double>(weights[i].low);
            const auto b = static_cast<long double>(weights[i].high);
            low_error = static_cast<float>(difference * a + low_error);
            low_weight = static_cast<float>(a * a + low_weight);
            high_error = static_cast<float>(difference * b + high_error);
            high_weight = static_cast<float>(b * b + high_weight);
        }
        if (low_weight > 0.0f) low = static_cast<float>(low - static_cast<long double>(low_error) / low_weight);
        if (high_weight > 0.0f) high = static_cast<float>(high - static_cast<long double>(high_error) / high_weight);
        if (low > high) {
            const auto previous_low = low;
            low = high;
            high = previous_low;
        }
        if (static_cast<long double>(low_error) * low_error < 0x1p-6f &&
            static_cast<long double>(high_error) * high_error < 0x1p-6f) break;
    }
    end_dxt_truncation();
    return {clamp_dxt5_endpoint(low), clamp_dxt5_endpoint(high)};
}

void write_dxt5_constant(unsigned char* encoded, unsigned char alpha) {
    encoded[0] = encoded[1] = alpha;
    write_block_word(encoded + 2, 0u);
    write_block_word(encoded + 6, static_cast<unsigned short>(0));
}

// 10078EB3..1007910C. The final palette and scale use the caller's rounding.
void write_dxt5_indices(unsigned char* encoded, const FloatPixel* pixels,
                        unsigned char first, unsigned char second, bool six) {
    encoded[0] = first;
    encoded[1] = second;
    float palette[8] = {scale_block_sample(first, dxt5_byte_scale), scale_block_sample(second, dxt5_byte_scale)};
    const unsigned parts = six ? 5 : 7;
    const float reciprocal = six ? 0x1.99999ap-3f : 0x1.24924ap-3f;
    for (unsigned i = 1; i != parts; ++i) {
        const auto left = static_cast<long double>(parts - i) * palette[0];
        const auto right = static_cast<long double>(i) * palette[1];
        palette[i + 1] = static_cast<float>((left + right) * reciprocal);
    }
    if (six) {
        palette[6] = 0.0f;
        palette[7] = 1.0f;
    }
    const auto* codes = six ? dxt5_codes_6 : dxt5_codes_8;
    const float limit = six ? 5.0f : 7.0f;
    const auto scale = palette[0] == palette[1] ? 0.0f :
        static_cast<float>(limit / (static_cast<long double>(palette[1]) - palette[0]));
    float errors[16]{};
    begin_dxt_truncation();
    for (unsigned half = 0; half != 2; ++half) {
        unsigned packed = 0;
        for (unsigned i = half * 8; i != (half + 1) * 8; ++i) {
            const auto corrected = static_cast<long double>(errors[i]) + pixels[i].alpha;
            const volatile float spill = static_cast<float>(corrected);
            const auto projected = (corrected - palette[0]) * scale;
            unsigned code;
            if (projected <= 0.0L) code = six && dxt5_uses_zero(palette[0], spill) ? 6 : 0;
            else if (projected >= limit) code = six && dxt5_uses_one(palette[1], spill) ? 7 : 1;
            else code = codes[round_dxt5_index(projected)];
            packed = (packed >> 3) | (code << 21);
            spread_dxt_error(errors, i, static_cast<long double>(spill) - palette[code]);
        }
        auto* indices = encoded + 2 + half * 3;
        indices[0] = static_cast<unsigned char>(packed);
        indices[1] = static_cast<unsigned char>(packed >> 8);
        indices[2] = static_cast<unsigned char>(packed >> 16);
    }
    end_dxt_truncation();
}

struct DxtRgb {
    float red;
    float green;
    float blue;
};

struct DxtEndpoints {
    DxtRgb first;
    DxtRgb last;
};

constexpr float dxt_red_weight = 0x1.302a60p-2f;
constexpr float dxt_blue_weight = 0x1.9cce68p-4f;
constexpr float dxt_third = 0x1.555556p-2f;
constexpr float dxt_two_thirds = 0x1.555556p-1f;
constexpr float dxt_fit_weights[2][4] = {
    {1.0f, dxt_two_thirds, dxt_third, 0.0f},
    {1.0f, 0.5f, 0.0f},
};

float dxt_accumulate(float sum, long double increment, long double weight) {
    return static_cast<float>(increment * weight + sum);
}

void spread_dxt_color(DxtRgb* errors, unsigned i, long double red, long double green, long double blue) {
    const auto spread = [&](unsigned offset, float weight) {
        auto& error = errors[i + offset];
        error.red = dxt_accumulate(error.red, red, weight);
        error.green = dxt_accumulate(error.green, green, weight);
        error.blue = dxt_accumulate(error.blue, blue, weight);
    };
    const auto column = i & 3u;
    if (column != 3) spread(1, 7.0f / 16);
    if (i >= 12) return;
    if (column != 0) spread(3, 3.0f / 16);
    spread(4, 5.0f / 16);
    if (column == 3) return;
    auto& diagonal = errors[i + 5];
    diagonal.red = dxt_accumulate(diagonal.red, red, 1.0f / 16);
    const volatile float green_single = static_cast<float>(green);
    const volatile float blue_single = static_cast<float>(blue);
    diagonal.green = dxt_accumulate(diagonal.green, green_single, 1.0f / 16);
    diagonal.blue = dxt_accumulate(diagonal.blue, blue_single, 1.0f / 16);
}

float corrected_dxt_channel(float channel, float error) {
    return static_cast<float>(static_cast<long double>(channel) + error);
}

int quantize_dxt_channel(float channel, float scale) {
    return dxt_store_integer(static_cast<float>(static_cast<long double>(channel) * scale + 0.5f));
}

void prepare_dxt_colors(DxtRgb* colors, const FloatPixel* pixels) {
    DxtRgb errors[16]{};
    begin_dxt_truncation();
    for (unsigned i = 0; i != 16; ++i) {
        const auto& p = pixels[i];
        const auto& e = errors[i];
        const auto r = corrected_dxt_channel(p.red, e.red);
        const auto g = corrected_dxt_channel(p.green, e.green);
        const auto b = corrected_dxt_channel(p.blue, e.blue);
        const volatile float red = static_cast<float>(quantize_dxt_channel(r, 31.0f) * 0x1.084210p-5L);
        const volatile float green = static_cast<float>(quantize_dxt_channel(g, 63.0f) * 0x1.041042p-6L);
        const auto blue = quantize_dxt_channel(b, 31.0f) * 0x1.084210p-5L;
        spread_dxt_color(errors, i, block_delta(red, r), block_delta(green, g), static_cast<long double>(b) - blue);
        colors[i] = {static_cast<float>(red * static_cast<long double>(dxt_red_weight)), green,
                     static_cast<float>(blue * dxt_blue_weight)};
    }
    end_dxt_truncation();
}

void dxt_color_extrema(const DxtRgb* points, DxtEndpoints& ends) {
    ends = {{dxt_red_weight, 1.0f, dxt_blue_weight}, {}};
    for (unsigned i = 0; i != 16; ++i) {
        const auto& p = points[i];
        if (p.red < ends.first.red) ends.first.red = p.red;
        if (p.green < ends.first.green) ends.first.green = p.green;
        if (p.blue < ends.first.blue) ends.first.blue = p.blue;
        if (p.red > ends.last.red) ends.last.red = p.red;
        if (p.green > ends.last.green) ends.last.green = p.green;
        if (p.blue > ends.last.blue) ends.last.blue = p.blue;
    }
}

DxtRgb dxt_color_center(const DxtEndpoints& ends) {
    return {
        static_cast<float>((static_cast<long double>(ends.first.red) + ends.last.red) * 0.5f),
        static_cast<float>((static_cast<long double>(ends.first.green) + ends.last.green) * 0.5f),
        static_cast<float>((static_cast<long double>(ends.first.blue) + ends.last.blue) * 0.5f),
    };
}

long double square_dxt(long double x) { return x * x; }

void dxt_orient_colors(const DxtRgb* points, DxtEndpoints& ends, const DxtRgb& axis) {
    const auto center = dxt_color_center(ends);
    long double sum = 0.0L;
    float other[3]{};
    for (unsigned i = 0; i != 16; ++i) {
        const auto& p = points[i];
        const volatile float r = static_cast<float>(block_delta(center.red, p.red) * axis.red);
        const volatile float g = static_cast<float>(block_delta(center.green, p.green) * axis.green);
        const auto b = block_delta(center.blue, p.blue) * axis.blue;
        const auto rg = static_cast<long double>(r) - g;
        sum += square_dxt((g + b) + r);
        other[0] = static_cast<float>(square_dxt((static_cast<long double>(g) + r) - b) + other[0]);
        other[1] = static_cast<float>(square_dxt(rg + b) + other[1]);
        other[2] = static_cast<float>(square_dxt(rg - b) + other[2]);
    }
    unsigned direction = 0;
    for (unsigned i = 0; i != 3; ++i) {
        if (sum < other[i]) {
            sum = other[i];
            direction = i + 1;
        }
    }
    if (direction & 2) {
        const auto green = ends.first.green;
        ends.first.green = ends.last.green;
        ends.last.green = green;
    }
    if (direction & 1) {
        const auto blue = ends.first.blue;
        ends.first.blue = ends.last.blue;
        ends.last.blue = blue;
    }
}

void fit_dxt_palette(DxtRgb* palette, const DxtEndpoints& ends, unsigned count) {
    const auto& weights = dxt_fit_weights[count == 3];
    for (unsigned i = 0; i != count; ++i) {
        const auto a = static_cast<long double>(weights[i]);
        const auto b = static_cast<long double>(weights[count - 1 - i]);
        palette[i] = {
            static_cast<float>(a * ends.first.red + b * ends.last.red),
            static_cast<float>(a * ends.first.green + b * ends.last.green),
            static_cast<float>(a * ends.first.blue + b * ends.last.blue),
        };
    }
}

struct DxtFitUpdate {
    DxtRgb sum{};
    float weight{};

    void add(float factor, long double red, float green, long double blue) {
        const auto step = static_cast<long double>(factor) * 0.125f;
        weight = dxt_accumulate(weight, step, factor);
        sum.red = dxt_accumulate(sum.red, red, step);
        sum.green = dxt_accumulate(sum.green, green, step);
        sum.blue = dxt_accumulate(sum.blue, blue, step);
    }

    void apply(DxtRgb& endpoint) const {
        if (!(weight > 0.0f)) return;
        const auto scale = -1.0L / weight;
        endpoint.red = dxt_accumulate(endpoint.red, sum.red, scale);
        endpoint.green = dxt_accumulate(endpoint.green, sum.green, scale);
        endpoint.blue = dxt_accumulate(endpoint.blue, sum.blue, scale);
    }

    bool settled() const {
        constexpr float limit = 0x1p-16f;
        return square_dxt(sum.red) < limit && square_dxt(sum.green) < limit && square_dxt(sum.blue) < limit;
    }
};

// 10077B2C. Orient the RGB box, then refine both endpoints against the selected palette.
DxtEndpoints fit_dxt_colors(const DxtRgb* points, unsigned count) {
    DxtEndpoints ends;
    dxt_color_extrema(points, ends);
    const auto& lo = ends.first;
    const auto& hi = ends.last;
    const volatile float r0 = static_cast<float>(block_delta(lo.red, hi.red));
    const volatile float g0 = static_cast<float>(block_delta(lo.green, hi.green));
    const auto b0 = block_delta(lo.blue, hi.blue);
    const auto size = (square_dxt(b0) + square_dxt(g0)) + square_dxt(r0);
    if (size < 0x1p-126f) return ends;
    const volatile float size_single = static_cast<float>(size);
    const auto inverse = 1.0L / size;
    dxt_orient_colors(points, ends, {static_cast<float>(r0 * inverse), static_cast<float>(g0 * inverse),
                                    static_cast<float>(b0 * inverse)});
    if (size_single < 0x1p-12f) return ends;
    begin_dxt_truncation();
    const auto& weights = dxt_fit_weights[count == 3];
    const auto last = count - 1;
    for (unsigned pass = 0; pass != 8; ++pass) {
        DxtRgb palette[4];
        fit_dxt_palette(palette, ends, count);
        const auto r = block_delta(lo.red, hi.red);
        const volatile float g = static_cast<float>(block_delta(lo.green, hi.green));
        const auto b = block_delta(lo.blue, hi.blue);
        const auto size = (square_dxt(b) + square_dxt(g)) + square_dxt(r);
        if (size < 0x1p-12f) break;
        const auto scale = static_cast<long double>(last) / size;
        const DxtRgb axis{static_cast<float>(r * scale), static_cast<float>(g * scale), static_cast<float>(b * scale)};
        DxtFitUpdate first;
        DxtFitUpdate second;
        for (unsigned i = 0; i != 16; ++i) {
            const auto& p = points[i];
            const auto t = (block_delta(lo.green, p.green) * axis.green + block_delta(lo.red, p.red) * axis.red)
                         + block_delta(lo.blue, p.blue) * axis.blue;
            const volatile float t_single = static_cast<float>(t);
            const auto index = t >= last ? last : unsigned(dxt_store_integer(static_cast<float>(static_cast<long double>(t_single) + 0.5f)));
            const auto& slot = palette[index];
            const auto red = block_delta(p.red, slot.red);
            const volatile float green = static_cast<float>(block_delta(p.green, slot.green));
            const auto blue = block_delta(p.blue, slot.blue);
            first.add(weights[index], red, green, blue);
            second.add(weights[last - index], red, green, blue);
        }
        first.apply(ends.first);
        second.apply(ends.last);
        if (first.settled() && second.settled()) break;
    }
    end_dxt_truncation();
    return ends;
}

// 1007772D. The endpoint clamp runs before the x87 truncation phase.
unsigned short pack_565(const DxtRgb& scaled) {
    const auto clamp = [](float x) { return x >= 1.0f ? 1.0f : (x <= 0.0f ? 0.0f : x); };
    const auto red = clamp(static_cast<float>(scaled.red * 0x1.aeec5cp+1L));
    const auto green = clamp(scaled.green);
    const auto blue = clamp(static_cast<float>(scaled.blue * 0x1.3d83bap+3L));
    begin_dxt_truncation();
    const auto r = unsigned(quantize_dxt_channel(red, 31.0f));
    const auto g = unsigned(quantize_dxt_channel(green, 63.0f));
    const auto b = unsigned(quantize_dxt_channel(blue, 31.0f));
    end_dxt_truncation();
    return static_cast<unsigned short>(((r << 6 | g) << 5) | b);
}

DxtRgb unpack_weighted_565(unsigned short word) {
    const auto pixel = unpack_565(word);
    return {static_cast<float>(static_cast<long double>(pixel.red) * dxt_red_weight), pixel.green,
            static_cast<float>(static_cast<long double>(pixel.blue) * dxt_blue_weight)};
}

unsigned encode_dxt_color_indices(DxtRgb* points, const FloatPixel* pixels, unsigned short first, unsigned short second, bool transparent) {
    DxtRgb palette[4];
    palette[0] = unpack_weighted_565(first);
    palette[1] = unpack_weighted_565(second);
    const auto& lo = palette[0];
    const auto& hi = palette[1];
    const auto red = block_delta(lo.red, hi.red);
    const auto green = block_delta(lo.green, hi.green);
    const auto blue = block_delta(lo.blue, hi.blue);
    const volatile float red_single = static_cast<float>(red);
    const volatile float blue_single = static_cast<float>(blue);
    const auto blend = [&](float weight) -> DxtRgb {
        return {interpolate_block_channel(lo.red, red, weight), interpolate_block_channel(lo.green, green, weight),
                interpolate_block_channel(lo.blue, blue, weight)};
    };
    const float last = transparent ? 2.0f : 3.0f;
    palette[2] = blend(transparent ? 0.5f : dxt_third);
    if (!transparent) palette[3] = blend(dxt_two_thirds);
    const auto scale = first == second ? 0.0L : last / ((square_dxt(blue_single) + square_dxt(green)) + square_dxt(red_single));
    const DxtRgb axis{static_cast<float>(red_single * scale), static_cast<float>(green * scale), static_cast<float>(blue_single * scale)};
    for (unsigned i = 0; i != 16; ++i) points[i] = {};
    begin_dxt_truncation();
    constexpr unsigned remap[2][4] = {{0, 2, 3, 1}, {0, 2, 1}};
    unsigned packed = 0;
    for (unsigned i = 0; i != 16; ++i) {
        packed >>= 2;
        const auto& p = pixels[i];
        if (transparent && p.alpha < 0.5f) {
            packed |= 3u << 30;
            continue;
        }
        const auto& e = points[i];
        const DxtRgb sample{dxt_accumulate(e.red, p.red, dxt_red_weight),
                            corrected_dxt_channel(p.green, e.green),
                            dxt_accumulate(e.blue, p.blue, dxt_blue_weight)};
        const auto t = (block_delta(lo.red, sample.red) * axis.red + block_delta(lo.blue, sample.blue) * axis.blue)
                     + block_delta(lo.green, sample.green) * axis.green;
        unsigned index = 0;
        if (t > 0.0L) {
            index = t >= last ? 1u : remap[transparent][dxt_store_integer(static_cast<float>(t + 0.5f))];
        }
        packed |= index << 30;
        const auto& selected = palette[index];
        const volatile float blue_error = static_cast<float>(block_delta(selected.blue, sample.blue));
        spread_dxt_color(points, i, block_delta(selected.red, sample.red), block_delta(selected.green, sample.green), blue_error);
    }
    end_dxt_truncation();
    return packed;
}

} // namespace

// 1006B4C0. Build source-to-destination spans. The allocation uses a separate
// capacity pass with the unspilled scale, not the number of taps later emitted.
AreaAxis* make_area_axis(unsigned source, unsigned destination, bool wrap, void* (*allocate)(unsigned)) {
    if (!source || !destination) return nullptr;

    const auto destination_single = static_cast<float>(unsigned_extent(destination));
    const auto source_extent = unsigned_extent(source);
    const auto source_single = static_cast<float>(source_extent);
    const auto scale = static_cast<long double>(destination_single) / source_extent;
    const auto step = static_cast<float>(scale);
    const auto half_inverse = static_cast<float>(0.5L / scale);
    unsigned capacity = 16;
    for (unsigned i = 0; i < source; ++i) {
        const auto left = (unsigned_extent(i) - 0.5L) * scale;
        const auto bound = (((left + scale) - left) + static_cast<long double>(wrap)) + 1.0L;
        capacity += (area_integer(bound) << 4) + 12;
    }
    auto* axis = static_cast<AreaAxis*>(allocate(capacity));
    if (!axis) return nullptr;

    constexpr float minimum_weight = 1.0e-5f;
    auto* bytes = reinterpret_cast<unsigned char*>(axis);
    unsigned used = sizeof(AreaAxis);
    unsigned current = 0;
    for (unsigned i = 0; i < source; ++i) {
        auto* span = reinterpret_cast<AreaSpan*>(bytes + used);
        const unsigned span_start = used;
        used += sizeof(AreaSpan);
        const auto emit = [&](unsigned index, float weight) {
            *reinterpret_cast<AreaTap*>(bytes + used) = {index, weight};
            used += sizeof(AreaTap);
        };
        float accumulated = 0.0f;
        const auto source_index = static_cast<float>(unsigned_extent(i));
        for (unsigned half = 0; half != 2; ++half) {
            const auto position = (unsigned_extent(half) + source_index) - 0.5L;
            const auto position_single = static_cast<float>(position);
            auto left = position * step;
            auto left_single = static_cast<float>(left);
            auto right = static_cast<float>(static_cast<long double>(step) + left);
            if (!wrap) {
                if (left < 0.0L) {
                    left = 0.0L;
                    left_single = 0.0f;
                }
                if (right > destination_single) right = destination_single;
            }

            unsigned raw = area_integer(area_floor(static_cast<double>(left)));
            for (;; ++raw) {
                const auto index = static_cast<int>(raw);
                const auto edge = static_cast<long double>(index);
                if (!(edge < right)) break;
                const auto next = static_cast<float>(1.0L + edge);
                const auto mapped = index < 0 ? raw + destination :
                    (index < static_cast<int>(destination) ? raw : raw - destination);
                if (mapped != current) {
                    if (accumulated > minimum_weight) emit(current, accumulated);
                    current = mapped;
                    accumulated = 0.0f;
                }
                const auto low = edge < left_single ? static_cast<long double>(left_single) : edge;
                const auto high = next > right ? right : next;
                long double ramp;
                if (!wrap && position_single < 0.0f) {
                    ramp = 1.0L;
                } else if (!wrap && static_cast<long double>(position_single) + 1.0L >= source_single) {
                    ramp = 0.0L;
                } else {
                    ramp = ((static_cast<long double>(high) + low) * half_inverse) - position_single;
                }
                if (half) ramp = 1.0L - ramp;
                accumulated = static_cast<float>(((static_cast<long double>(high) - low) * ramp) + accumulated);
            }
        }
        if (accumulated > minimum_weight) emit(current, accumulated);
        span->bytes = used - span_start;
    }
    axis->bytes = used;
    return axis;
}

void add_area_row(const AreaTarget* rows, const FloatPixel* in, const AreaAxis& x, const AreaSpan& y) {
    for (auto* horizontal = x.first(); horizontal < x.end(); horizontal = horizontal->next(), ++in)
        for (const auto& tap : y)
            add_area_taps(rows[tap.index].pixels, *in, *horizontal, tap.weight);
}

void add_area_row(const AreaTarget* slices, const FloatPixel* in, const AreaAxis& x, const AreaSpan& y,
                  const AreaSpan& z, unsigned width) {
    for (auto* horizontal = x.first(); horizontal < x.end(); horizontal = horizontal->next(), ++in) {
        for (const auto& slice : z) {
            auto* base = reinterpret_cast<unsigned char*>(slices[slice.index].pixels);
            for (const auto& row : y) {
                auto* out = reinterpret_cast<FloatPixel*>(base + ((width * row.index) << 4));
                add_area_taps(out, *in, *horizontal, row.weight, slice.weight);
            }
        }
    }
}

// 1006DC84. The index uses the double position; the weights use the float position.
void fill_linear_axis(LinearTap* taps, unsigned source, unsigned destination, bool wrap) {
    const volatile auto scale = static_cast<float>(unsigned_extent(source) / unsigned_extent(destination));
    unsigned short previous;
    asm volatile("fnstcw %0" : "=m"(previous));
    const auto truncation = static_cast<unsigned short>(previous | 0x0c00);
    asm volatile("fldcw %0" :: "m"(truncation) : "memory");
    linear_control_word_100c70d4 = previous;

    for (unsigned i = 0; i < destination; ++i) {
        const auto position = unsigned_extent(i) * scale - 0.5L;
        const volatile auto single = static_cast<float>(position);
        float floor_single;
        const auto floor_index = floor_tap(static_cast<double>(position), truncation, floor_single);
        const auto second = static_cast<unsigned>(floor_index) + 1;
        auto& tap = taps[i];
        tap.first = floor_index < 0 ? (wrap ? source - 1 : 0) : static_cast<unsigned>(floor_index);
        tap.second = second < source ? second : (wrap ? 0 : source - 1);
        const auto first_weight = 1.0L - (static_cast<long double>(single) - floor_single);
        tap.first_weight = static_cast<float>(first_weight);
        tap.second_weight = static_cast<float>(1.0L - first_weight);
    }
    asm volatile("fldcw %0" :: "m"(linear_control_word_100c70d4) : "memory");
}

void write_box_row(FloatPixel* out, unsigned width, unsigned right, const FloatPixel* a, const FloatPixel* b) {
    write_box<false>(out, width, right, a, b, nullptr, nullptr);
}

void write_box_row(FloatPixel* out, unsigned width, unsigned right, const FloatPixel* a, const FloatPixel* b,
                   const FloatPixel* c, const FloatPixel* d) {
    write_box<true>(out, width, right, a, b, c, d);
}

void write_linear_row(FloatPixel* out, unsigned width, const LinearTap* x, const LinearTap& y,
                      const FloatPixel* first, const FloatPixel* second) {
    write_linear<false>(out, width, x, y, nullptr, first, second, nullptr, nullptr);
}

void write_linear_row(FloatPixel* out, unsigned width, const LinearTap* x, const LinearTap& y, const LinearTap& z,
                      const FloatPixel* first_a, const FloatPixel* second_a,
                      const FloatPixel* first_b, const FloatPixel* second_b) {
    write_linear<true>(out, width, x, y, &z, first_a, second_a, first_b, second_b);
}

int decode_dxt1_1007889b(FloatPixel* out, const void* encoded) {
    const auto* bytes = static_cast<const unsigned char*>(encoded);
    const auto first = read_block_word<unsigned short>(bytes);
    const auto second = read_block_word<unsigned short>(bytes + 2);
    FloatPixel palette[4];
    palette[0] = unpack_565(first);
    palette[1] = unpack_565(second);
    interpolate_block_colors(palette, first > second);
    auto indices = read_block_word<unsigned>(bytes + 4);
    for (unsigned i = 0; i != 16; ++i, indices >>= 2) out[i] = palette[indices & 3u];
    return 0;
}

int decode_dxt3_100789d9(FloatPixel* out, const void* encoded) {
    const auto* bytes = static_cast<const unsigned char*>(encoded);
    decode_dxt1_1007889b(out, bytes + 8);
    for (unsigned half = 0; half != 2; ++half) {
        auto indices = read_block_word<unsigned>(bytes + half * 4);
        for (unsigned i = 0; i != 8; ++i, indices >>= 4)
            out[half * 8 + i].alpha = scale_block_sample(indices & 15u, 0x1.111112p-4f);
    }
    return 0;
}

int decode_dxt5_10078a5c(FloatPixel* out, const void* encoded) {
    const auto* bytes = static_cast<const unsigned char*>(encoded);
    decode_dxt1_1007889b(out, bytes + 8);
    const auto first = bytes[0];
    const auto second = bytes[1];
    float alpha[8];
    alpha[0] = scale_block_sample(first, 0x1.010102p-8f);
    alpha[1] = scale_block_sample(second, 0x1.010102p-8f);
    const bool full = first > second;
    const unsigned parts = full ? 7 : 5;
    const float scale = full ? 0x1.24924ap-3f : 0x1.99999ap-3f;
    for (unsigned i = 1; i != parts; ++i) {
        const auto left = static_cast<long double>(parts - i) * alpha[0];
        const auto right = static_cast<long double>(i) * alpha[1];
        alpha[i + 1] = static_cast<float>((left + right) * scale);
    }
    if (!full) {
        alpha[6] = 0.0f;
        alpha[7] = 1.0f;
    }
    for (unsigned half = 0; half != 2; ++half) {
        auto indices = read_block_indices24(bytes + 2 + half * 3);
        for (unsigned i = 0; i != 8; ++i, indices >>= 3) out[half * 8 + i].alpha = alpha[indices & 7u];
    }
    return 0;
}

int decode_dxt2_10079116(FloatPixel* out, const void* encoded) {
    decode_dxt3_100789d9(out, encoded);
    unpremultiply_block(out);
    return 0;
}

int decode_dxt4_10079139(FloatPixel* out, const void* encoded) {
    decode_dxt5_10078a5c(out, encoded);
    unpremultiply_block(out);
    return 0;
}

// 10078097. Dither once for the fit and once for the final palette indices.
int encode_dxt_color_10078097(void* encoded, FloatPixel* pixels, bool cutout) {
    auto* bytes = static_cast<unsigned char*>(encoded);
    unsigned transparent_count = 0;
    if (cutout) {
        for (unsigned i = 0; i != 16; ++i) transparent_count += pixels[i].alpha < 0.5f;
        if (transparent_count == 16) {
            write_block_word(bytes, static_cast<unsigned short>(0));
            write_block_word(bytes + 2, static_cast<unsigned short>(0xffff));
            write_block_word(bytes + 4, 0xffffffffu);
            return 0;
        }
    }
    DxtRgb colors[16];
    prepare_dxt_colors(colors, pixels);
    const bool transparent = transparent_count != 0;
    const auto endpoints = fit_dxt_colors(colors, transparent ? 3u : 4u);
    auto first = pack_565(endpoints.first);
    auto second = pack_565(endpoints.last);
    if (transparent != (first <= second)) {
        const auto swap = first;
        first = second;
        second = swap;
    }
    write_block_word(bytes, first);
    write_block_word(bytes + 2, second);
    const auto indices = !transparent && first == second ? 0u
        : encode_dxt_color_indices(colors, pixels, first, second, transparent);
    write_block_word(bytes + 4, indices);
    return 0;
}

int encode_dxt1_10078b98(void* encoded, FloatPixel* pixels) {
    const auto result = encode_dxt_color_10078097(encoded, pixels, true);
    return result < 0 ? result : 0;
}

int encode_dxt3_10078bb0(void* encoded, FloatPixel* pixels) {
    auto* bytes = static_cast<unsigned char*>(encoded);
    encode_explicit_alpha(bytes, pixels);
    return encode_dxt_color_10078097(bytes + 8, pixels, false);
}

int encode_dxt5_10078cc4(void* encoded, FloatPixel* pixels) {
    auto* bytes = static_cast<unsigned char*>(encoded);
    float samples[16];
    const auto extrema = prepare_dxt5_samples(samples, pixels);
    const auto result = encode_dxt_color_10078097(bytes + 8, pixels, false);
    if (result < 0) return result;
    if (extrema.low == 1.0f) {
        write_dxt5_constant(bytes, 0xff);
        return 0;
    }
    const bool six = extrema.low == 0.0f || extrema.high == 1.0f;
    const auto fitted = fit_dxt5_endpoints(samples, six);
    begin_dxt_truncation();
    const auto low = static_cast<unsigned char>(round_dxt5_index(fitted.low * 255.0L));
    const auto high = static_cast<unsigned char>(round_dxt5_index(fitted.high * 255.0L));
    end_dxt_truncation();
    if (!six && low == high) write_dxt5_constant(bytes, low);
    else write_dxt5_indices(bytes, pixels, six ? low : high, six ? high : low, six);
    return 0;
}

int encode_dxt2_1007915c(void* encoded, FloatPixel* pixels) {
    FloatPixel block[16];
    premultiply_block(block, pixels);
    const auto result = encode_dxt3_10078bb0(encoded, block);
    return result < 0 ? result : 0;
}

int encode_dxt4_10079190(void* encoded, FloatPixel* pixels) {
    FloatPixel block[16];
    premultiply_block(block, pixels);
    const auto result = encode_dxt5_10078cc4(encoded, block);
    return result < 0 ? result : 0;
}

}
