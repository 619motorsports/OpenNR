#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "track_coordinates.h"
#include "core/x87_trig.h"

#if defined(NR2003_SERVER_TRACK_COORDINATES)
namespace nr2003::server {
using nr::physics::track_half_006ea44c;
using nr::physics::track_one_006e97d8;
using nr::physics::track_three_halves_006ea494;
using nr::physics::track_zero_006ea454;

extern float track_length_00bac988;
extern std::int32_t track_segment_count_00bac990;
extern std::uint8_t* track_segments_00bce7a4;
void __cdecl adjust_track_surface_005139ba(void*, std::uint32_t, float, float, float, float*, float*);
std::uint32_t __fastcall boundary_words(nr::physics::TrackBoundary*, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t)
    NR_MSVC_ALIAS("?track_boundary_nonnegative_005190e0@server@nr2003@@YIIPAUTrackBoundary@physics@nr@@MMMM@Z");
using nr::physics::TrackBoundary;
#else
namespace nr::physics {
std::uint32_t __fastcall boundary_words(TrackBoundary*, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t)
    NR_MSVC_ALIAS("?track_boundary_nonnegative_005195d0@physics@nr@@YIIPAUTrackBoundary@12@MMMM@Z");
#endif

namespace {
using Word = std::uint32_t;
constexpr Word segment_stride = 0x1550;
constexpr Word material_stride = 0x24;
constexpr Word band_stride = 0x48;

struct TrackRecord {
    std::uintptr_t address;
    TrackRecord operator+(Word byte_offset) const { return {address + byte_offset}; }
    Word word(Word offset) const { return *reinterpret_cast<const volatile Word*>(address + offset); }
    float real(Word offset) const { return *reinterpret_cast<const volatile float*>(address + offset); }
};

// Keep the ordered x87 comparison, including its unordered status bits.
__forceinline unsigned compare_track(long double left, float right) {
    const long double rhs = right;
    if (left < rhs) return 0x0100u;
    if (left > rhs) return 0x0000u;
    if (left == rhs) return 0x4000u;
    return 0x4500u;
}

__forceinline bool track_less(long double left, float right) {
    return (compare_track(left, right) & 0x0500u) == 0x0100u;
}

__forceinline long double band_edge(TrackRecord band, float progress) {
    const long double product = static_cast<long double>(progress) * band.real(4);
    return product + band.real(0);
}

__forceinline long double height_polynomial(TrackRecord band, Word offset, float progress) {
    long double value = static_cast<long double>(progress) * band.real(offset) + band.real(offset + 4);
    value = value * progress + band.real(offset + 8);
    return value * progress + band.real(offset + 12);
}

__forceinline long double normal_scale(float length_squared) {
    const Word estimate_bits = (0xbe7ffffdu - __builtin_bit_cast(Word, length_squared)) >> 1;
    long double estimate = __builtin_bit_cast(float, estimate_bits);
    const long double half = static_cast<long double>(length_squared) * track_half_006ea44c;
    estimate *= track_three_halves_006ea494 - (estimate * estimate) * half;
    for (int pass = 0; pass != 3; ++pass)
        estimate *= track_three_halves_006ea494 - (half * estimate) * estimate;
    return estimate;
}
}

#if defined(NR2003_SERVER_TRACK_COORDINATES)
// Server 00514C0A..005150C8. Its segment and surface state is separate from Main.
__declspec(noinline) std::uint32_t __cdecl calculate_track_coordinates_00514c0a(
    float*, float*, float*, float*, float*, float*, float*, float*, float*, float*, float*,
    Word, Word, Word) {
    const auto& length = static_cast<const volatile float&>(track_length_00bac988);
    const auto& segment_count = static_cast<const volatile int&>(track_segment_count_00bac990);
    auto* volatile& segment_base = track_segments_00bce7a4;
#else
// Main 005150FA..005155B7. The public argument words also hold scratch values.
__declspec(noinline) std::uint32_t __cdecl calculate_track_coordinates_005150fa(
    float*, float*, float*, float*, float*, float*, float*, float*, float*, float*, float*,
    float, float, std::uint32_t) {
    const auto& length = static_cast<const volatile float&>(track_length_value_00bad918);
    const auto& segment_count = static_cast<const volatile int&>(track_segment_count_00bad920);
    auto* volatile& segment_base = track_segments_00bcf734;
#endif
    auto* const home = reinterpret_cast<volatile Word*>(static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    auto* const value = reinterpret_cast<volatile float*>(home);
    const auto output = [home](int index) { return reinterpret_cast<volatile float*>(home[index]); };
    const auto& zero = static_cast<const volatile float&>(track_zero_006ea454);
    const auto& one = static_cast<const volatile float&>(track_one_006e97d8);
    auto& along = value[13];
    auto& lateral = value[12];
    auto& tangent_x = value[11];

    long double distance = tangent_x;
    const Word token = home[13];
    int segment_index = token & 0x7fff;
    int material_index = token >> 24;
    int band_index = (token >> 16) & 0xff;
    while ((compare_track(distance, length) & 0x4100u) == 0) distance -= length;
    while (track_less(distance, zero)) distance += length;

    const int segments = segment_count;
    if (segment_index >= segments) segment_index = material_index = band_index = 0;
    const Word seg_base = nr::platform::ptr_to_u32(segment_base);
    auto seg_at = [seg_base](int idx) -> TrackRecord {
        return {seg_base + static_cast<Word>(idx) * segment_stride};
    };
    TrackRecord segment = seg_at(segment_index);
    if (track_less(distance, segment.real(4))) {
        if (segment_index > 0) {
            if (!track_less(distance, seg_at(segment_index - 1).real(4))) {
                --segment_index;
            } else {
                int lo = 0;
                int hi = segment_index - 1;
                while (lo < hi) {
                    const int mid = lo + ((hi - lo + 1) >> 1);
                    if (track_less(distance, seg_at(mid).real(4))) {
                        hi = mid - 1;
                    } else {
                        lo = mid;
                    }
                }
                segment_index = lo;
            }
            segment = seg_at(segment_index);
        }
    }
    if (segment_index < segments - 1 && (compare_track(distance, segment.real(segment_stride + 4)) & 0x0100u) == 0) {
        if (segment_index + 1 == segments - 1 ||
            (compare_track(distance, seg_at(segment_index + 2).real(4)) & 0x0100u) != 0) {
            ++segment_index;
        } else {
            int lo = segment_index + 1;
            int hi = segments - 1;
            while (lo < hi) {
                const int mid = lo + ((hi - lo + 1) >> 1);
                if ((compare_track(distance, seg_at(mid).real(4)) & 0x0100u) == 0) {
                    lo = mid;
                } else {
                    hi = mid - 1;
                }
            }
            segment_index = lo;
        }
        segment = seg_at(segment_index);
    }

    const auto kind = segment.word(0);
    distance -= segment.real(4);
    auto* const x_out = output(0);
    auto* const y_out = output(1);
    volatile float tangent_y;
    if (kind == 1) {
        tangent_y = -segment.real(0x40);
        const Word basis_x = segment.word(0x44);
        const long double across_x = static_cast<long double>(lateral) * segment.real(0x40);
        home[11] = basis_x;
        *x_out = static_cast<float>(across_x + static_cast<long double>(tangent_x) * distance + segment.real(0x30));
        const long double across_y = static_cast<long double>(lateral) * segment.real(0x44);
        *y_out = static_cast<float>(across_y + static_cast<long double>(tangent_y) * distance + segment.real(0x34));
        along = static_cast<float>(distance * segment.real(0x0c));
    } else {
        const long double progress = distance * segment.real(0x0c);
        along = static_cast<float>(progress);
        tangent_x = static_cast<float>(progress * segment.real(0x50) + segment.real(0x4c));
        float cosine, sine;
        nr2003::core::binding_sincos(tangent_x, cosine, sine);
        const long double radius = static_cast<long double>(segment.real(0x44)) - lateral;
        tangent_x = cosine;
        tangent_y = sine;
        *x_out = static_cast<float>(static_cast<long double>(sine) * radius + segment.real(0x30));
        *y_out = static_cast<float>(segment.real(0x34) - static_cast<long double>(cosine) * radius);
    }
    const auto x = *reinterpret_cast<const volatile Word*>(x_out);
    const auto y = *reinterpret_cast<const volatile Word*>(y_out);
    home[0] = y;
    home[1] = x;

    const int material_hint = static_cast<int>(segment.word(0x58));
    if (material_index >= material_hint) material_index = material_hint;
    TrackRecord material = segment + (0x578 + material_index * material_stride);
    const auto material_value = [&](TrackRecord item) -> long double {
        if (item.word(8)) {
            const long double x_edge = (static_cast<long double>(value[1]) - item.real(0x14)) * item.real(0x20);
            const long double y_edge = (static_cast<long double>(value[0]) - item.real(0x18)) * item.real(0x1c);
            return x_edge - y_edge;
        }
        const long double position = static_cast<long double>(along) * item.real(0x10) + item.real(0x0c);
        return position - lateral;
    };
    while (compare_track(material_value(material), zero) & 0x0100u) {
        material = material + material_stride;
        ++material_index;
    }
    do {
        material = material + -material_stride;
        --material_index;
    } while (boundary_words(reinterpret_cast<TrackBoundary*>(material.address), 0,
        home[13], home[12], home[1], home[0]));

    const int band_hint = static_cast<int>(segment.word(0x54));
    if (band_index >= band_hint) band_index = band_hint;
    TrackRecord band = segment + (0x68 + band_index * band_stride);
    while (track_less(band_edge(band, along), lateral)) {
        band = band + band_stride;
        ++band_index;
    }
    long double selected_band_edge;
    do {
        band = band + -band_stride;
        --band_index;
        selected_band_edge = band_edge(band, along);
    } while ((compare_track(selected_band_edge, lateral) & 0x4100u) == 0);

    auto* const height = output(2);
    auto* const adjusted_height = output(3);
    const long double width = static_cast<long double>(along) * band.real(0x0c) + band.real(8);
    // Keep four x87 slots free for values already on the caller's stack.
    const volatile long double inverse_width = one / width;
    value[0] = static_cast<float>((lateral - selected_band_edge) * inverse_width);
    const long double bottom = height_polynomial(band, 0x18, along);
    const long double delta = height_polynomial(band, 0x30, along);
    const long double height_value = bottom + delta * value[0];
    *height = static_cast<float>(height_value);
    *adjusted_height = static_cast<float>(height_value);

    const volatile long double cross_slope = -(inverse_width * delta);
    const volatile long double tangent_scale = segment.word(0) == 1 ? static_cast<long double>(segment.real(0x0c)) :
        one / ((static_cast<long double>(segment.real(0x44)) - lateral) * segment.real(0x50));
    auto* const normal_x = output(4);
    auto* const normal_y = output(5);
    const long double delta_slope = (static_cast<long double>(along) * band.real(0x40) + band.real(0x44)) * along + band.real(0x38);
    const long double bottom_slope = (static_cast<long double>(along) * band.real(0x28) + band.real(0x2c)) * along + band.real(0x20);
    const long double edge_slope = static_cast<long double>(value[0]) * band.real(0x0c) + band.real(4);
    const long double along_slope = -((delta_slope * value[0] + bottom_slope + edge_slope * cross_slope) * tangent_scale);
    *normal_x = static_cast<float>(tangent_x * along_slope - cross_slope * tangent_y);
    const long double vertical = along_slope * tangent_y + cross_slope * tangent_x;
    *normal_y = static_cast<float>(vertical);
    const long double horizontal = *normal_x;
    value[1] = static_cast<float>(horizontal * horizontal + vertical * vertical + one);
    value[0] = static_cast<float>(normal_scale(value[1]));

    const float lateral_input = lateral;
    const float progress_input = along;
    const float surface_distance = static_cast<float>(static_cast<long double>(along) * segment.real(8) + segment.real(4));
#if defined(NR2003_SERVER_TRACK_COORDINATES)
    adjust_track_surface_005139ba(reinterpret_cast<void*>(segment.address), material.word(0),
        surface_distance, lateral_input, progress_input, const_cast<float*>(adjusted_height), const_cast<float*>(&lateral));
#else
    adjust_track_surface_00513eaa(reinterpret_cast<void*>(segment.address), material.word(0),
        surface_distance, lateral_input, progress_input, const_cast<float*>(adjusted_height), const_cast<float*>(&lateral));
#endif
    const long double scale = value[0];
    auto* const normal_z = output(6);
    auto* const material_out = output(9);
    auto* const secondary_out = output(10);
    *normal_x = static_cast<float>(scale * *normal_x);
    *normal_y = static_cast<float>(value[0] * *normal_y);
    *normal_z = value[0];
    *material_out = static_cast<float>(static_cast<int>(material.word(0)));
    auto* const axis_x = output(7);
    *secondary_out = static_cast<float>(static_cast<int>(material.word(4)));
    auto* const axis_y = output(8);
    *axis_x = tangent_x;
    *axis_y = tangent_y;
    return 0x8000u | static_cast<Word>(segment_index) |
        ((static_cast<Word>(material_index) << 8 | static_cast<Word>(band_index)) << 16);
}

}

