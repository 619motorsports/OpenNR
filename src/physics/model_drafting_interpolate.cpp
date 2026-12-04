#include "model_drafting.h"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
#define DRAFTING_NAMESPACE nr2003::server
#define DRAFTING_INTERPOLATE interpolate_model_drafting_00567328
#define DRAFTING_COEFFICIENT model_drafting_coefficient_005afd40
#define DRAFTING_TABLE drafting_table_006f6228
#define DRAFTING_BANDS drafting_bands_006f6334
#define DRAFTING_SAMPLES drafting_samples_00e7c2e4
#else
#define DRAFTING_NAMESPACE nr::physics
#define DRAFTING_INTERPOLATE interpolate_model_drafting_00567818
#define DRAFTING_COEFFICIENT model_drafting_coefficient_005b0230
#define DRAFTING_TABLE drafting_table_006f7228
#define DRAFTING_BANDS drafting_bands_006f7334
#define DRAFTING_SAMPLES drafting_samples_00e7d274
#endif

namespace DRAFTING_NAMESPACE {
namespace drafting_interpolation {

inline float bits_to_float(std::uint32_t bits) {
    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

inline float load_float(const void* ptr) {
    float value = 0.0f;
    std::memcpy(&value, ptr, sizeof(value));
    return value;
}

inline void store_float(void* ptr, float value) {
    std::memcpy(ptr, &value, sizeof(value));
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server 006F4350 comparison threshold (3.5f), separate from the band origins.
constexpr std::uint32_t coefficient_threshold_006f4350 = 0x40600000u;
#endif
// 1 / 3.5f (~0.2857143f) lateral band interpolation scale.
constexpr std::uint32_t coefficient_scale = 0x3e924925u;

} // namespace drafting_interpolation

// Main 00567818 / Server 00567328, 113 bytes.
// Linearly interpolates columns of a uniformly spaced 1D float table:
//   scaled = (input - table.origin) * table.inv_step
//   index  = clamp(lrint(scaled), 0, table.maximum)
//   frac   = scaled - index
//   out[c] = row[index][c] + (row[index + 1][c] - row[index][c]) * frac
void __cdecl DRAFTING_INTERPOLATE(void* output_ptr, const void* table_ptr, std::uint32_t input_bits) {
    using namespace drafting_interpolation;
    const auto* table = static_cast<const std::uint8_t*>(table_ptr);
    const double origin = static_cast<double>(load_float(table + 0));
    const double inv_step = static_cast<double>(load_float(table + 4));
    const std::uint16_t maximum = *reinterpret_cast<const volatile std::uint16_t*>(table + 8);
    const std::uint16_t columns = *reinterpret_cast<const volatile std::uint16_t*>(table + 10);

    const double input = static_cast<double>(bits_to_float(input_bits));
    const double scaled = (input - origin) * inv_step;
    // Matches x87 FIST rounding (round-to-nearest-even under default FPU CW).
    std::int32_t index = static_cast<std::int32_t>(std::lrint(scaled));

    double base_index = 0.0;
    if (index < 0) {
        base_index = 0.0;
        index = 0;
    } else if (index > static_cast<std::int32_t>(maximum)) {
        base_index = static_cast<double>(static_cast<std::int16_t>(maximum));
        index = static_cast<std::int32_t>(maximum);
    } else {
        base_index = static_cast<double>(index);
    }

    const double fraction = scaled - base_index;
    const std::size_t stride = static_cast<std::size_t>(columns) * sizeof(float);
    const std::uint8_t* row = table + 12u + static_cast<std::size_t>(index) * stride;
    auto* output = static_cast<std::uint8_t*>(output_ptr);

    for (std::uint16_t col = 0; col < columns; ++col) {
        const double current = static_cast<double>(load_float(row));
        const double next = static_cast<double>(load_float(row + stride));
        const double interpolated = (next - current) * fraction + current;
        store_float(output, static_cast<float>(interpolated));
        row += sizeof(float);
        output += sizeof(float);
    }
}

// Main 005B0230 / Server 005AFD40, 90 bytes.
// Interpolates longitudinal drafting samples then linearly blends across the
// inner or outer lateral band.
double __cdecl DRAFTING_COEFFICIENT(std::uint32_t distance_bits,
                                    std::uint32_t lateral_bits) {
    using namespace drafting_interpolation;

    DRAFTING_INTERPOLATE(DRAFTING_SAMPLES, DRAFTING_TABLE, distance_bits);

    const double lateral = static_cast<double>(bits_to_float(lateral_bits));
#if defined(NR2003_SERVER_FOREGROUND)
    const double threshold = static_cast<double>(bits_to_float(coefficient_threshold_006f4350));
#else
    const double threshold = static_cast<double>(bits_to_float(DRAFTING_BANDS[1]));
#endif
    // Ordered less selects inner band 0; greater, equal, or NaN selects outer band 1.
    const std::size_t band = (lateral < threshold) ? 0u : 1u;

    const double band_origin = static_cast<double>(bits_to_float(DRAFTING_BANDS[band]));
    const double sample0 = static_cast<double>(load_float(DRAFTING_SAMPLES + band * sizeof(float)));
    const double sample1 = static_cast<double>(load_float(DRAFTING_SAMPLES + (band + 1u) * sizeof(float)));
    const double scale = static_cast<double>(bits_to_float(coefficient_scale));

    return (lateral - band_origin) * (sample1 - sample0) * scale + sample0;
}

} // namespace DRAFTING_NAMESPACE
