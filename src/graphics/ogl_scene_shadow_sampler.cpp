#include "ogl_frustum_planes.h"
#include "ogl_renderer_module.h"
#include "../core/x87_trig.h"

#include <cstdint>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)
#pragma clang fp exceptions(strict)

static_assert(__LDBL_MANT_DIG__ == 64);

namespace nr::graphics {
namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Index = std::int32_t;
using Wide = long double;
using nr2003::core::binding_sincos;

constexpr Index association_stride = 0x4d0;
constexpr Index row_stride = 0x40;
constexpr Index first_row = 0x50;
constexpr Index plane_limit = 10;
constexpr float one = 1.0f; // 100653D0
constexpr float zero = 0.0f; // 10065820
constexpr unsigned c0 = 0x0100;
constexpr unsigned c2 = 0x0400;
constexpr unsigned c3 = 0x4000;

float number(const Byte* record, unsigned offset) {
    return ogl_module_field<float>(record, offset);
}

float rounded(Wide value) {
    const volatile float stored = static_cast<float>(value);
    return stored;
}

unsigned compare(float left, float right) {
    std::uint16_t status;
    __asm__ volatile("flds %1; fcomps %2; fnstsw %%ax"
                     : "=a"(status) : "m"(left), "m"(right) : "st");
    return status;
}

unsigned compare(Wide left, float right) {
    std::uint16_t status;
    __asm__ volatile("fcomps %2; fnstsw %%ax"
                     : "=a"(status) : "t"(left), "m"(right) : "st");
    return status;
}

const Byte* row_at(const Byte* association, Index index) {
    return association + (first_row + index * row_stride);
}

Wide edge(const Byte* row, Wide phase) {
    return phase * number(row, 0x04) + number(row, 0x00);
}

Index select_row(const Byte* association, Index seed, Wide phase, float target) {
    const auto* row = row_at(association, seed);
    // The association contains outside edges; the walk stops on equality or unordered.
    while ((compare(edge(row, phase), target) & (c0 | c2)) == c0) {
        ++seed;
        row += row_stride;
    }
    do {
        --seed;
        row -= row_stride;
    } while ((compare(edge(row, phase), target) & (c0 | c3)) == 0);
    return seed;
}

Wide cubic(const Byte* row, unsigned offset, Wide phase) {
    return ((phase * number(row, offset) + number(row, offset + 4)) * phase +
            number(row, offset + 8)) * phase + number(row, offset + 12);
}

Wide derivative(const Byte* row, Wide phase, float fraction) {
    const Wide delta = (phase * number(row, 0x38) + number(row, 0x3c)) * phase + number(row, 0x30);
    const Wide delta_part = delta * fraction;
    const Wide base = (phase * number(row, 0x20) + number(row, 0x24)) * phase + number(row, 0x18);
    return base + delta_part;
}

Wide phase_per_distance(const Byte* association, bool straight, float across) {
    if (straight) return number(association, 0x0c);
    const Wide radial_distance = static_cast<Wide>(number(association, 0x3c)) - across;
    return one / (radial_distance * number(association, 0x48));
}

struct Basis {
    float cosine;
    float sine;
    float center_x;
    float center_y;
};

void write_clip(const Byte* association, const Byte* row, const Basis& basis, bool straight,
                float left_edge, float* clip, volatile Index* indices, volatile Index* counts, Index plane) {
    float boundary_x, boundary_y;
    if (straight) {
        boundary_x = rounded(static_cast<Wide>(left_edge) * number(association, 0x38) + basis.center_x);
        boundary_y = rounded(static_cast<Wide>(left_edge) * number(association, 0x3c) + basis.center_y);
    } else {
        const Wide radius = static_cast<Wide>(number(association, 0x3c)) - left_edge;
        boundary_x = rounded(static_cast<Wide>(basis.sine) * radius + number(association, 0x28));
        boundary_y = rounded(static_cast<Wide>(number(association, 0x2c)) - radius * basis.cosine);
    }

    const Wide scaled_edge = phase_per_distance(association, straight, left_edge) * number(row, 0x04);
    const Wide scaled_cosine = static_cast<Wide>(basis.cosine) * scaled_edge;
    volatile float* output = clip;
    output[2] = zero;
    output[0] = static_cast<float>(-scaled_cosine - basis.sine);
    output[1] = static_cast<float>(static_cast<Wide>(basis.cosine) - scaled_edge * basis.sine);
    normalize_ogl_vector_10057e50(clip);

    const Wide y_term = static_cast<Wide>(boundary_y) * output[1];
    const Wide x_term = static_cast<Wide>(boundary_x) * output[0];
    auto& previous_count = counts[plane - 1];
    indices[4 * (plane - 1) + previous_count] = -plane;
    const Index preceding = previous_count;
    auto& current_count = counts[plane];
    const Index current = current_count;
    previous_count = preceding + 1;
    const Wide distance = y_term + x_term;
    indices[4 * plane + current] = plane;
    const Index incremented = current_count + 1;
    output[3] = static_cast<float>(-distance);
    current_count = incremented;
}
} // namespace

// rend_ogl.dll 10042010. The output clip at index zero is never written.
std::int32_t __fastcall sample_ogl_instance_shadow_planes_10042010(
    void* track, void*, float* planes, float* clip_planes, std::int32_t* clip_indices,
    std::int32_t* clip_counts, std::int32_t* skip_planes, float along, float across,
    float radius, float x, float y, std::uint32_t* track_location) {
    const auto count = ogl_module_field<Index>(track, 0x1c);
    const auto saved = *track_location;
    Index segment = static_cast<Index>(saved & 0x7fffu);
    if (segment >= count) segment = 0;
    const auto* association = ogl_module_field<const Byte*>(track, 0x30) + segment * association_stride;

    auto status = compare(along, number(association, 0x04));
    while ((status & (c0 | c2)) == c0 && segment > 0) {
        association -= association_stride;
        --segment;
        status = compare(along, number(association, 0x04));
    }
    const auto last = static_cast<Index>(static_cast<Word>(count) - 1u);
    while (segment < last && !(compare(along, number(association, association_stride + 0x04)) & c0)) {
        association += association_stride;
        ++segment;
    }

    const bool straight = ogl_module_field<Word>(association, 0) == 1;
    const Wide local_station = static_cast<Wide>(along) - number(association, 0x04);
    Basis basis;
    if (straight) basis.sine = rounded(-static_cast<Wide>(number(association, 0x38)));
    const Wide normalized = local_station * number(association, 0x0c);
    const float phase = rounded(normalized);
    if (straight) {
        basis.cosine = number(association, 0x3c);
        basis.center_x = rounded(local_station * basis.cosine + number(association, 0x28));
        basis.center_y = rounded(static_cast<Wide>(number(association, 0x2c)) -
                                 local_station * number(association, 0x38));
    } else {
        // The heading uses the unrounded phase, but FSINCOS receives a float angle.
        const float heading = rounded(normalized * number(association, 0x48) + number(association, 0x44));
        binding_sincos(heading, basis.cosine, basis.sine);
    }

    const auto row_count = ogl_module_field<Index>(association, 0x4c);
    const auto cached_row = static_cast<Index>((saved >> 16) & 0xffu);
    const auto seed = cached_row <= row_count ? cached_row : row_count;
    const Index first = select_row(association, seed, phase, rounded(static_cast<Wide>(across) - radius));
    const Index end = select_row(association, seed, phase, rounded(static_cast<Wide>(across) + radius));

    Index used = 0;
    for (Index row_index = first; row_index <= end && used < plane_limit; ++row_index, ++used) {
        const auto* row = row_at(association, row_index);
        const float left_edge = rounded(edge(row, phase));
        const Wide inverse_width = one / (static_cast<Wide>(phase) * number(row, 0x0c) + number(row, 0x08));
        const float fraction = rounded((static_cast<Wide>(across) - left_edge) * inverse_width);
        const Wide height_delta = cubic(row, 0x28, phase);
        const Wide base_height = cubic(row, 0x10, phase);
        const float height = rounded(base_height + height_delta * fraction);
        const float across_slope = rounded(-(height_delta * inverse_width));
        const float right_edge = rounded(edge(row + row_stride, phase));

        const Byte* tangent_row = row;
        float tangent_across, tangent_fraction;
        if (!(compare(across, right_edge) & c0)) {
            tangent_row += row_stride;
            tangent_across = right_edge;
            tangent_fraction = zero;
        } else {
            const unsigned left = compare(across, left_edge) & (c0 | c3);
            // This parity branch chooses the interior on greater or unordered, not equality.
            const bool interior = left == 0 || left == (c0 | c3);
            tangent_across = interior ? across : left_edge;
            tangent_fraction = interior ? fraction : zero;
        }
        const Wide scale = phase_per_distance(association, straight, tangent_across);
        const Wide height_tangent = derivative(tangent_row, phase, tangent_fraction);
        const Wide edge_tangent = static_cast<Wide>(number(tangent_row, 0x0c)) * tangent_fraction +
                                  number(tangent_row, 0x04);
        const Wide coupled_slope = edge_tangent * across_slope;
        volatile float* output = planes + 4 * used;
        output[2] = one;
        static_cast<volatile Index*>(clip_counts)[used] = 0;
        const Wide combined_slope = height_tangent + coupled_slope;
        static_cast<volatile Index*>(skip_planes)[used] = 0;
        const Wide along_slope = -(scale * combined_slope);
        const Wide normal_x = static_cast<Wide>(basis.cosine) * along_slope -
                              static_cast<Wide>(across_slope) * basis.sine;
        output[0] = static_cast<float>(normal_x);
        const Wide normal_y = along_slope * basis.sine + static_cast<Wide>(across_slope) * basis.cosine;
        output[1] = static_cast<float>(normal_y);
        const Wide y_term = normal_y * y;
        const Wide x_term = normal_x * x;
        output[3] = static_cast<float>(-((y_term + x_term) + height));

        if (used) write_clip(association, row, basis, straight, left_edge, clip_planes + 4 * used,
                             clip_indices, clip_counts, used);
    }
    *track_location = (static_cast<Word>(first) << 16) | static_cast<Word>(segment);
    return used;
}
} // namespace nr::graphics
