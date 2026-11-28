#include "game_server_track_convert.h"
#include "x87_trig.h"

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64);

#if defined(NR2003_SERVER_TRACK_SEARCH)
namespace nr2003::server {
extern std::int32_t track_segment_count_00bac990;
extern std::uint8_t* track_segments_00bce7a4;
void __cdecl select_linked_track_surface_00513c4a(
    void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*,
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
long double __cdecl track_position_wrap_00516b1a(std::uint32_t);
#else
namespace nr2003::core {
#endif

namespace search_abi {
using Word = std::uint32_t;

// The stock calls push the float arguments as words, without loading them into x87.
// The extra fastcall argument occupies EDX, leaving the four float words on the stack.
#if defined(NR2003_SERVER_TRACK_SEARCH)
Word __fastcall boundary_nonnegative(nr::physics::TrackBoundary*, Word, Word, Word, Word, Word)
    __asm__("?track_boundary_nonnegative_005190e0@server@nr2003@@YIIPAUTrackBoundary@physics@nr@@MMMM@Z");
void __cdecl adjust_surface(void*, Word, Word, Word, Word, float*, float*)
    __asm__("?adjust_track_surface_005139ba@server@nr2003@@YAXPAXIMMMPAM1@Z");
#else
Word __fastcall boundary_nonnegative(nr::physics::TrackBoundary*, Word, Word, Word, Word, Word)
    __asm__("?track_boundary_nonnegative_005195d0@physics@nr@@YIIPAUTrackBoundary@12@MMMM@Z");
void __cdecl adjust_surface(void*, Word, Word, Word, Word, float*, float*)
    __asm__("?adjust_track_surface_00513eaa@physics@nr@@YAXPAXIMMMPAM1@Z");
long double __cdecl wrap_position(Word) __asm__("?track_position_wrap_0051700a@core@nr2003@@YAXI@Z");
#endif
}

namespace {
using Word = std::uint32_t;
using Signed = std::int32_t;
using nr2003::core::binding_atan;
using nr2003::core::binding_load_float;
using nr2003::core::binding_store_float;
static_assert(sizeof(void*) == sizeof(Word));

#if defined(NR2003_SERVER_TRACK_SEARCH)
const volatile Signed& segment_count = track_segment_count_00bac990;
auto* volatile& segment_base = track_segments_00bce7a4;
const float zero = 0.0f, half = 0.5f, one = 1.0f, three_halves = 1.5f;
constexpr auto select_linked = select_linked_track_surface_00513c4a;
constexpr auto wrap_position = track_position_wrap_00516b1a;
#else
const volatile Signed& segment_count = nr::physics::track_segment_count_00bad920;
auto* volatile& segment_base = nr::physics::track_segments_00bcf734;
const float& zero = nr::physics::track_zero_006ea454;
const float& half = nr::physics::track_half_006ea44c;
const float& one = nr::physics::track_one_006e97d8;
const float& three_halves = nr::physics::track_three_halves_006ea494;
constexpr auto select_linked = select_linked_track_surface_0051413a;
constexpr auto wrap_position = search_abi::wrap_position;
#endif

constexpr Word segment_stride = 0x1550;
constexpr Word boundary_stride = 0x24;
constexpr Word strip_stride = 0x48;
constexpr unsigned c0 = 0x0100, c2 = 0x0400, c3 = 0x4000;

struct Record {
    Word address;
    Record operator+(Word offset) const { return {address + offset}; }
    template<class T = Word> const volatile T& field(Word offset) const {
        return *reinterpret_cast<const volatile T*>(address + offset);
    }
    const volatile float& real(Word offset) const { return field<float>(offset); }
};

enum Home : Word {
    position_out, lateral_out, x_out, y_out, height_out, surface_out,
    normal_x_out, normal_y_out, normal_z_out, direction_x_out, direction_y_out,
    material_out, secondary_out,
    x_word, y_word, z_word, start_segment, step_or_strip, score_or_fraction,
    best_or_inverse_width, boundary_hint, strip_hint
};

struct Homes {
    volatile Word* words;
    volatile Word& operator[](Home slot) const { return words[slot]; }
    volatile float& real(Home slot) const { return reinterpret_cast<volatile float*>(words)[slot]; }
    float* output(Home slot) const { return reinterpret_cast<float*>(words[slot]); }
    Word* pointer(Home slot) const { return const_cast<Word*>(words + slot); }
};

struct Projection {
    volatile float along, lateral;
    volatile Word direction_x;
    volatile float direction_y;
    volatile float& axis_x() {
        return reinterpret_cast<volatile float&>(direction_x);
    }
};

__forceinline unsigned compare(long double left, const volatile float& right) {
    unsigned short status;
    __asm__ volatile("fcomps %2; fnstsw %%ax" : "=a"(status) : "t"(left), "m"(right) : "st");
    return status;
}

__forceinline bool less(unsigned status) { return (status & (c0 | c2)) == c0; }
__forceinline bool greater(unsigned status) { return (status & (c0 | c3)) == 0; }
__forceinline bool within_end(unsigned status) {
    const auto side = status & (c0 | c3);
    return side == c0 || side == c3;
}

__forceinline long double add(long double value, const volatile float& operand) {
    __asm__ volatile("fadds %1" : "+t"(value) : "m"(operand));
    return value;
}

__forceinline long double subtract(long double value, const volatile float& operand) {
    __asm__ volatile("fsubs %1" : "+t"(value) : "m"(operand));
    return value;
}

__forceinline long double multiply(long double value, const volatile float& operand) {
    __asm__ volatile("fmuls %1" : "+t"(value) : "m"(operand));
    return value;
}

__forceinline long double subtract_from(long double value, const volatile float& operand) {
    __asm__ volatile("fsubrs %1" : "+t"(value) : "m"(operand));
    return value;
}

__forceinline long double reciprocal(long double value) {
    __asm__ volatile("fdivrs %1" : "+t"(value) : "m"(one));
    return value;
}

__forceinline void store(volatile float& output, long double value) {
    binding_store_float(const_cast<float*>(&output), value);
}

__forceinline long double signed_value(const volatile Signed& word) {
    long double value;
    __asm__ volatile("fildl %1" : "=t"(value) : "m"(word));
    return value;
}

__forceinline Word wrap_segment(Word index) {
    const Signed count = segment_count;
    if (static_cast<Signed>(index) < 0) index += static_cast<Word>(count);
    if (static_cast<Signed>(index) >= count) index -= static_cast<Word>(count);
    return index;
}

__forceinline Word cap_hint(Word hint, Word limit) {
    return static_cast<Signed>(hint) < static_cast<Signed>(limit) ? hint : limit;
}

__forceinline long double inverse_seed(Homes home, Home slot, Word squared, long double half_squared) {
    home[slot] = (0xbe7ffffdu - squared) >> 1;
    const auto& seed = home.real(slot);
    const long double seed_squared = multiply(binding_load_float(seed), seed);
    return multiply(subtract_from(seed_squared * half_squared, three_halves), seed);
}

__forceinline void project(Record row, Homes home, Projection& point) {
    const long double dx = subtract(binding_load_float(home.real(x_word)), row.real(0x30));
    const long double dy = subtract(binding_load_float(home.real(y_word)), row.real(0x34));
    if (row.field(0) == 1) {
        const long double along_y = multiply(dy, row.real(0x3c));
        const long double along_x = multiply(dx, row.real(0x38));
        point.direction_x = row.field(0x44);
        store(point.along, along_y + along_x);
        const long double lateral_y = multiply(dy, row.real(0x44));
        const long double lateral_x = multiply(dx, row.real(0x40));
        store(point.lateral, lateral_y + lateral_x);
        store(point.direction_y, -binding_load_float(row.real(0x40)));
        return;
    }

    const long double squared_radius = dy * dy + dx * dx;
    store(home.real(boundary_hint), squared_radius);
    const Word squared_word = home[boundary_hint];
    const long double half_squared = binding_load_float(half) * squared_radius;
    long double inverse = inverse_seed(home, boundary_hint, squared_word, half_squared);
    for (int pass = 0; pass != 3; ++pass)
        inverse *= subtract_from((inverse * inverse) * half_squared, three_halves);

    const long double cross_y = multiply(dy, row.real(0x38));
    const long double cross = cross_y - multiply(dx, row.real(0x3c));
    const long double dot_y = multiply(dy, row.real(0x3c));
    const long double dot = dot_y + multiply(dx, row.real(0x38));
    store(point.along, multiply(binding_atan(cross, dot), row.real(0x48)));
    store(point.lateral, multiply(subtract_from(squared_radius * inverse, row.real(0x40)), row.real(0x10)));
    store(home.real(boundary_hint), multiply(inverse, row.real(0x10)));
    store(point.axis_x(), -multiply(dy, home.real(boundary_hint)));
    store(point.direction_y, multiply(dx, home.real(boundary_hint)));
}

__forceinline long double boundary_value(Record boundary, Homes home, const Projection& point) {
    if (boundary.field(8) != 0) {
        const long double x_term = multiply(subtract(binding_load_float(home.real(x_word)), boundary.real(0x14)),
            boundary.real(0x20));
        const long double y_term = multiply(subtract(binding_load_float(home.real(y_word)), boundary.real(0x18)),
            boundary.real(0x1c));
        return x_term - y_term;
    }
    return subtract(add(multiply(binding_load_float(point.along), boundary.real(0x10)),
        boundary.real(0x0c)), point.lateral);
}

__forceinline bool previous_boundary_nonnegative(Record boundary, Homes home, const Projection& point) {
    const Word along = __builtin_bit_cast(Word, point.along);
    const Word lateral = __builtin_bit_cast(Word, point.lateral);
    const Word x = home[x_word];
    const Word y = home[y_word];
    return static_cast<std::uint8_t>(search_abi::boundary_nonnegative(
        reinterpret_cast<nr::physics::TrackBoundary*>(boundary.address), 0, along, lateral, x, y)) != 0;
}

__forceinline long double linear(Record record, Word slope, Word intercept, const volatile float& input) {
    return add(multiply(binding_load_float(input), record.real(slope)), record.real(intercept));
}

__forceinline long double cubic(Record strip, Word offset, const volatile float& along) {
    const auto first = linear(strip, offset, offset + 4, along);
    const auto second = add(multiply(first, along), strip.real(offset + 8));
    return add(multiply(second, along), strip.real(offset + 12));
}

__forceinline long double quadratic(Record strip, Word high, Word low, const volatile float& along) {
    return add(multiply(linear(strip, high, high + 4, along), along), strip.real(low));
}

template<bool Clamped>
__forceinline Word write_candidate(Homes home, Record row, Word segment_index, Projection& point,
    Record strip, Word strip_index, Record boundary, Word boundary_index) {
    const long double width_product = multiply(binding_load_float(point.along), strip.real(0x0c));
    auto* const x_destination = home.output(x_out);
    if constexpr (!Clamped)
        home[step_or_strip] = strip.address;
    const long double inverse_width = reciprocal(add(width_product, strip.real(8)));
    if constexpr (!Clamped)
        store(home.real(best_or_inverse_width), inverse_width);
    const long double from_edge = subtract_from(linear(strip, 4, 0, point.along), point.lateral);
    if constexpr (Clamped)
        store(home.real(score_or_fraction), from_edge * inverse_width);
    else
        store(home.real(score_or_fraction), multiply(from_edge, home.real(best_or_inverse_width)));
    binding_store_float(x_destination, binding_load_float(home.real(x_word)));
    binding_store_float(home.output(y_out), binding_load_float(home.real(y_word)));

    // The two exits evaluate the height terms in opposite orders.
    float* clamped_surface = nullptr;
    if constexpr (Clamped) {
        const long double base = cubic(strip, 0x18, point.along);
        const long double rise = multiply(cubic(strip, 0x30, point.along), home.real(score_or_fraction));
        const long double height = base + rise;
        binding_store_float(home.output(height_out), height);
        clamped_surface = home.output(surface_out);
        binding_store_float(clamped_surface, height);
    } else {
        const long double rise = multiply(cubic(strip, 0x30, point.along), home.real(score_or_fraction));
        const long double base = cubic(strip, 0x18, point.along);
        const long double height = rise + base;
        auto* const surface = home.output(surface_out);
        auto* const base_height = home.output(height_out);
        binding_store_float(base_height, height);
        binding_store_float(surface, height);

        if (row.field(0x1c) != 0) {
            const Word raw_z = home[z_word];
            const Word raw_y = home[y_word];
            const Word raw_x = home[x_word];
            select_linked(&row.address, &segment_index, const_cast<float*>(&point.along),
                home.pointer(score_or_fraction), home.pointer(best_or_inverse_width),
                const_cast<float*>(&point.lateral), const_cast<Word*>(&point.direction_x),
                const_cast<float*>(&point.direction_y), home.pointer(step_or_strip), home.pointer(strip_hint),
                &boundary.address, home.pointer(boundary_hint), base_height, surface,
                raw_x, raw_y, raw_z);
            boundary_index = home[boundary_hint];
            strip = {home[step_or_strip]};
        }
    }

    const long double rise = cubic(strip, 0x30, point.along);
    const long double cross_slope = Clamped ? -(inverse_width * rise) :
        -multiply(rise, home.real(best_or_inverse_width));
    const long double along_scale = row.field(0) == 1 ? binding_load_float(row.real(0x0c)) :
        reciprocal(multiply(subtract(binding_load_float(row.real(0x44)), point.lateral), row.real(0x50)));
    auto* const normal_x = home.output(normal_x_out);
    auto* const normal_y = home.output(normal_y_out);
    const auto& fraction = home.real(score_or_fraction);
    const long double rise_slope = multiply(quadratic(strip, 0x40, 0x38, point.along), fraction);
    const long double base_slope = quadratic(strip, 0x28, 0x20, point.along);
    const long double total_slope = rise_slope + base_slope;
    const long double edge_slope = linear(strip, 0x0c, 4, fraction);
    const long double along_slope = -((total_slope + edge_slope * cross_slope) * along_scale);
    const long double x_along = binding_load_float(point.axis_x()) * along_slope;
    binding_store_float(normal_x, x_along - multiply(cross_slope, point.direction_y));
    const long double y_cross = multiply(cross_slope, point.axis_x());
    const long double y = y_cross + multiply(along_slope, point.direction_y);
    binding_store_float(normal_y, y);

    // Stock reloads horizontal after both stores but leaves vertical extended.
    const long double x = binding_load_float(*normal_x);
    const long double squared = Clamped ? y * y + x * x : x * x + y * y;
    store(home.real(y_word), add(squared, one));
    const Word squared_word = home[y_word];
    const long double half_squared = multiply(binding_load_float(home.real(y_word)), half);
    long double normal_scale = inverse_seed(home, x_word, squared_word, half_squared);
    for (int pass = 0; pass != 3; ++pass)
        normal_scale *= subtract_from((half_squared * normal_scale) * normal_scale, three_halves);
    store(home.real(y_word), normal_scale);

    // Only the unclamped exit uses lateral in the distance handed to the material leaf.
    const auto& distance_input = Clamped ? point.along : point.lateral;
    const long double unwrapped = linear(row, 8, 4, distance_input);
    const Word material = boundary.field(0);
    const Word raw_lateral = __builtin_bit_cast(Word, point.lateral);
    const Word raw_along = __builtin_bit_cast(Word, point.along);
    store(home.real(x_word), unwrapped);
    search_abi::adjust_surface(reinterpret_cast<void*>(row.address), material, home[x_word],
        raw_lateral, raw_along, Clamped ? clamped_surface : home.output(surface_out),
        reinterpret_cast<float*>(home.pointer(x_word)));

    auto* const normal_z = home.output(normal_z_out);
    auto* const material_output = home.output(material_out);
    auto* const secondary = home.output(secondary_out);
    binding_store_float(normal_x, multiply(binding_load_float(home.real(y_word)), *normal_x));
    binding_store_float(normal_y, multiply(binding_load_float(home.real(y_word)), *normal_y));
    binding_store_float(normal_z, binding_load_float(home.real(y_word)));
    const long double first_id = signed_value(boundary.field<Signed>(0));
    float* axis_x;
    if constexpr (Clamped) axis_x = home.output(direction_x_out);
    binding_store_float(material_output, first_id);
    const long double second_id = signed_value(boundary.field<Signed>(4));
    if constexpr (!Clamped) axis_x = home.output(direction_x_out);
    auto* const axis_y = home.output(direction_y_out);
    binding_store_float(secondary, second_id);
    binding_store_float(axis_x, binding_load_float(point.axis_x()));
    const Word raw_position = home[x_word];
    binding_store_float(axis_y, binding_load_float(point.direction_y));
    const long double wrapped = wrap_position(raw_position);

    auto* const position_output = home.output(position_out);
    auto* const lateral_output = home.output(lateral_out);
    if constexpr (Clamped)
        segment_index = home[best_or_inverse_width];
    else
        strip_index = home[strip_hint];
    binding_store_float(position_output, wrapped);
    binding_store_float(lateral_output, binding_load_float(point.lateral));
    if constexpr (Clamped)
        boundary_index = home[boundary_hint];
    return ((boundary_index << 8 | strip_index) << 16) | segment_index | (Clamped ? 0u : 0x8000u);
}
}

// Server 0051400A and Main 005144FA share the search and its two output paths.
#if defined(NR2003_SERVER_TRACK_SEARCH)
__declspec(noinline) Word __cdecl search_track_position_0051400a(
#else
__declspec(noinline) Word __cdecl search_track_position_005144fa(
#endif
    void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*,
    Word, Word, Word, Word, Word, Word, Word, Word, Word) {
    // The final words are mutable argument homes, including the slots passed to the linked selector.
    const Homes home{reinterpret_cast<volatile Word*>(static_cast<unsigned char*>(__builtin_frame_address(0)) + 8)};
    const Word start = home[start_segment];
    Word segment_index = wrap_segment(home[step_or_strip] + start);
    Word boundary_index = home[boundary_hint];
    bool clamped = segment_index == start;
    if (clamped) segment_index = home[best_or_inverse_width];

    for (;;) {
        const Record row{reinterpret_cast<Word>(segment_base) + segment_index * segment_stride};
        Projection point;
        project(row, home, point);
        const unsigned start_side = compare(binding_load_float(point.along), zero);
        bool inside = clamped;
        if (clamped) {
            if (less(start_side)) {
                point.along = 0.0f;
            } else if (greater(compare(binding_load_float(point.along), row.real(0x14)))) {
                reinterpret_cast<volatile Word&>(point.along) = row.field(0x14);
            }
        } else if ((start_side & c0) == 0) {
            inside = within_end(compare(binding_load_float(point.along), row.real(0x14)));
        }

        if (inside) {
            boundary_index = cap_hint(boundary_index, row.field(0x58));
            Record boundary = row + (0x578 + boundary_index * boundary_stride);
            while ((compare(boundary_value(boundary, home, point), zero) & c0) != 0) {
                ++boundary_index;
                boundary = boundary + boundary_stride;
            }

            --boundary_index;
            boundary = boundary + -boundary_stride;
            if (clamped) {
                home[boundary_hint] = boundary_index;
                while ((compare(boundary_value(boundary, home, point), zero) & c0) == 0) {
                    --boundary_index;
                    boundary = boundary + -boundary_stride;
                }
            } else if (previous_boundary_nonnegative(boundary, home, point)) {
                do {
                    --boundary_index;
                    boundary = boundary + -boundary_stride;
                } while (previous_boundary_nonnegative(boundary, home, point));
            }

            if (clamped || (static_cast<Signed>(boundary_index) > 0 &&
                static_cast<Signed>(boundary_index) < row.field<Signed>(0x58))) {
                Word strip_index = cap_hint(home[strip_hint], row.field(0x54));
                home[boundary_hint] = boundary_index;
                Record strip = row + (0x68 + strip_index * strip_stride);
                while (less(compare(linear(strip, 4, 0, point.along), point.lateral))) {
                    ++strip_index;
                    strip = strip + strip_stride;
                }

                --strip_index;
                strip = strip + -strip_stride;
                if (!clamped) home[strip_hint] = strip_index;
                if (greater(compare(linear(strip, 4, 0, point.along), point.lateral))) {
                    do {
                        --strip_index;
                        strip = strip + -strip_stride;
                    } while (greater(compare(linear(strip, 4, 0, point.along), point.lateral)));
                    if (!clamped) home[strip_hint] = strip_index;
                }

                if (clamped)
                    return write_candidate<true>(home, row, segment_index, point, strip, strip_index,
                        boundary, boundary_index);
                return write_candidate<false>(home, row, segment_index, point, strip, strip_index,
                    boundary, boundary_index);
            }
        }

        const Word absolute_word = __builtin_bit_cast(Word, point.lateral) & 0x7fffffffu;
        const float magnitude = __builtin_bit_cast(float, absolute_word);
        if (inside) {
            if (less(compare(binding_load_float(magnitude), home.real(score_or_fraction)))) {
                home[score_or_fraction] = absolute_word;
                home[best_or_inverse_width] = segment_index;
            }
        } else {
            long double score;
            if (less(compare(binding_load_float(point.along), zero))) {
                const long double absolute = binding_load_float(magnitude);
                score = absolute - multiply(binding_load_float(point.along), row.real(8));
            } else {
                const long double past_end = subtract(binding_load_float(point.along), one);
                score = add(multiply(past_end, row.real(8)), magnitude);
            }
            unsigned short status;
            __asm__ volatile("fcoms %2; fnstsw %%ax" : "=a"(status), "+t"(score)
                : "m"(home.real(score_or_fraction)));
            if (less(status)) {
                store(home.real(score_or_fraction), score);
                home[best_or_inverse_width] = segment_index;
            }
        }

        segment_index = wrap_segment(segment_index + home[step_or_strip]);
        if (segment_index == home[start_segment]) {
            home[boundary_hint] = boundary_index;
            segment_index = home[best_or_inverse_width];
            clamped = true;
        }
    }
}
}
