#include "../platform/msvc_alias.h"
#include "track_links.h"
#include "core/x87_trig.h"

#pragma STDC FENV_ACCESS ON

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");
NR_ASSERT_X87_80();

namespace nr::physics {

namespace {
using namespace nr2003::core;
using Word = std::uint32_t;
typedef Word PackedWord __attribute__((aligned(1), may_alias));
#ifdef _WIN32
struct [[gnu::packed, gnu::may_alias]] PackedSingle { float value; };
#else
struct [[gnu::may_alias]] PackedSingle { float value; };
#endif

template<class T>
__forceinline T* at(T* base, Word offset) {
    return reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + offset);
}

__forceinline volatile PackedWord& word(void* base, Word offset = 0) {
    return *static_cast<volatile PackedWord*>(at(base, offset));
}

__forceinline Word word(const void* base, Word offset = 0) {
    return *static_cast<const volatile PackedWord*>(at(base, offset));
}

__forceinline const volatile float& single(const void* base, Word offset = 0) {
    return static_cast<const volatile PackedSingle*>(at(base, offset))->value;
}

__forceinline long double load(const void* base, Word offset) {
    return binding_load_float(single(base, offset));
}

__forceinline float rounded(long double value) {
    float result;
    binding_store_float(&result, value);
    return result;
}

template<bool Reverse = false>
__forceinline float edge_lateral(const void* edge, const volatile float& phase) {
    const auto sweep = binding_multiply_float(load(edge, 0x10), phase);
    if constexpr (Reverse) return rounded(binding_subtract_from_float(sweep, single(edge, 0xc)));
    return rounded(binding_add_float(sweep, single(edge, 0xc)));
}

template<bool Reverse = false>
__forceinline float curve_angle(const void* segment, const volatile float* phase) {
    auto sweep = load(segment, 0x50);
    if (phase) sweep = binding_multiply_float(sweep, *phase);
    if constexpr (Reverse) return rounded(binding_subtract_from_float(sweep, single(segment, 0x4c)));
    return rounded(binding_add_float(sweep, single(segment, 0x4c)));
}

template<bool Start = false, bool Reverse = false>
__forceinline long double straight_x(const void* segment, float lateral, const volatile float* phase) {
    if constexpr (Start) {
        auto forward = binding_multiply_float(load(segment, 8), single(segment, 0x44));
        forward = binding_multiply_float(forward, *phase);
        const auto across = binding_multiply_float(binding_load_float(lateral), single(segment, 0x40));
        return binding_add_float(forward + across, single(segment, 0x30));
    } else {
        const auto across = binding_multiply_float(binding_load_float(lateral), single(segment, 0x40));
        auto forward = binding_multiply_float(load(segment, 8), single(segment, 0x44));
        if (phase) forward = binding_multiply_float(forward, *phase);
        if constexpr (Reverse) return binding_add_float(across - forward, single(segment, 0x30));
        return binding_add_float(across + forward, single(segment, 0x30));
    }
}

__forceinline long double straight_y(const void* segment, float lateral, const volatile float* phase) {
    auto forward = binding_multiply_float(load(segment, 8), single(segment, 0x40));
    if (phase) forward = binding_multiply_float(forward, *phase);
    const auto along_y = binding_subtract_from_float(forward, single(segment, 0x34));
    const auto across = binding_multiply_float(binding_load_float(lateral), single(segment, 0x44));
    return along_y + across;
}

struct Point { float x, y; };
struct WidePoint { long double x, y; };

template<bool Start = false>
__forceinline void store_point(const void* segment, Word kind, float lateral, const volatile float* phase,
                                void* x, void* y) {
    if (kind == 1) {
        binding_store_float(x, straight_x<Start>(segment, lateral, phase));
        // With aliased buffers, X can change the source fields for Y.
        binding_store_float(y, straight_y(segment, lateral, phase));
        return;
    }
    float cosine, sine;
    binding_sincos(curve_angle(segment, phase), cosine, sine);
    const auto radius = binding_subtract_float(load(segment, 0x44), lateral);
    binding_store_float(x, binding_add_float(binding_load_float(sine) * radius, single(segment, 0x30)));
    binding_store_float(y, binding_subtract_from_float(binding_load_float(cosine) * radius, single(segment, 0x34)));
}

template<bool Reverse = false>
__forceinline WidePoint extension_point(const void* segment, Word kind, float lateral,
                                        const volatile float& phase) {
    if (kind == 1) {
        const auto x = straight_x<false, Reverse>(segment, lateral, &phase);
        if constexpr (Reverse) return {x, straight_y(segment, lateral, &single(track_link_constant_006f465c))};
        return {x, straight_y(segment, lateral, &phase)};
    }
    float cosine, sine;
    binding_sincos(curve_angle<Reverse>(segment, &phase), cosine, sine);
    // Unlike the corners and the midpoint, these samples spill radius but not X/Y.
    const float radius = rounded(binding_subtract_float(load(segment, 0x44), lateral));
    const auto x = binding_add_float(binding_multiply_float(binding_load_float(sine), radius), single(segment, 0x30));
    const auto y_delta = binding_multiply_float(binding_load_float(cosine), radius);
    return {x, binding_subtract_from_float(y_delta, single(segment, 0x34))};
}

__forceinline Point direction_from(Point start, WidePoint sample) {
    return {rounded(binding_load_float(start.x) - sample.x), rounded(binding_load_float(start.y) - sample.y)};
}

__forceinline Point direction_from(Point start, Point sample) {
    return {rounded(binding_subtract_float(binding_load_float(start.x), sample.x)),
            rounded(binding_subtract_float(binding_load_float(start.y), sample.y))};
}

__forceinline Point previous_point(const void* bounds, Word count) {
    // Native reads are raw dword moves for the intersection argument homes.
    return {__builtin_bit_cast(float, word(bounds, count * 4u)),
            __builtin_bit_cast(float, word(bounds, count * 4u + 0x20u))};
}

__forceinline void insert_intersection(void* bounds, Word count, Point origin, Point direction,
                                       Point midpoint, Point tangent) {
    if (track_line_intersection_00512d7a(
            origin.x, origin.y, direction.x, direction.y, midpoint.x, midpoint.y, tangent.x, tangent.y,
            static_cast<float*>(at(bounds, count * 4u + 4u)), static_cast<float*>(at(bounds, count * 4u + 0x24u)))) {
        word(bounds) = word(bounds) + 1u;
    }
}

template<bool Reverse = false>
__forceinline Point repeat_point(const void* segment, const void* edge, const volatile float& phase, float along) {
    Point result;
    calculate_track_point_00519540(segment, nullptr, along, edge_lateral<Reverse>(edge, phase), &result.x, &result.y);
    return result;
}

}

// Main 005125BA..00512D6C / Server 005120CA..0051287C.
void __cdecl build_track_bounds_005125ba(const void* segment, void* bounds) {
    const auto selected_index = word(segment, 0x58);
    word(bounds) = 0;
    const auto* selected_edge = at(segment, 0x578u + (selected_index * 9u) * 4u);
    const auto* fixed_edge = at(segment, 0x59c);
    const auto& zero = track_zero_006ea454;
    const auto& half = track_half_006ea44c;
    const auto& ahead = single(track_link_constant_006ec6d8);
    const auto& before = single(track_link_constant_006ea508);
    const auto& behind_mid = single(track_link_constant_006f4658);
    const auto& after = single(track_link_constant_006efad8);
    const auto start_width = binding_multiply_float(load(selected_edge, 0x10), zero);
    auto kind = word(segment);
    store_point<true>(segment, kind, rounded(binding_add_float(start_width, single(selected_edge, 0xc))),
                      &zero, at(bounds, 4), at(bounds, 0x24));
    Word count = word(bounds) + 1u;
    word(bounds) = count;
    kind = word(segment);
    store_point<true>(segment, kind, edge_lateral(fixed_edge, zero), &zero,
                      at(bounds, count * 4u + 4u), at(bounds, count * 4u + 0x24u));
    word(bounds) = word(bounds) + 1u;

    Point fixed_end;
    kind = word(segment);
    const auto fixed_end_width = rounded(binding_add_float(load(fixed_edge, 0x10), single(fixed_edge, 0xc)));
    store_point(segment, kind, fixed_end_width, nullptr, &fixed_end.x, &fixed_end.y);

    // Main 00512791 / Server 005122A1: strict positive radius, not unordered.
    if (word(segment) == 2 && binding_compare_float(load(segment, 0x44), zero) == X87Order::greater) {
        Point midpoint;
        store_point(segment, 2, edge_lateral(fixed_edge, half), &half, &midpoint.x, &midpoint.y);
        kind = word(segment);
        auto sample = extension_point(segment, kind, edge_lateral(fixed_edge, ahead), ahead);
        auto tangent = direction_from(midpoint, sample);
        kind = word(segment);
        sample = extension_point<true>(segment, kind, edge_lateral<true>(fixed_edge, before), before);
        count = word(bounds);
        const auto previous = previous_point(bounds, count);
        insert_intersection(bounds, count, previous, direction_from(previous, sample), midpoint, tangent);

        kind = word(segment);
        sample = extension_point(segment, kind, edge_lateral(fixed_edge, behind_mid), behind_mid);
        tangent = direction_from(midpoint, sample);
        kind = word(segment);
        sample = extension_point(segment, kind, edge_lateral(fixed_edge, after), after);
        count = word(bounds);
        insert_intersection(bounds, count, fixed_end, direction_from(fixed_end, sample), midpoint, tangent);
    }

    count = word(bounds);
    binding_store_float(at(bounds, count * 4u + 4u), binding_load_float(fixed_end.x));
    count = word(bounds);
    binding_store_float(at(bounds, count * 4u + 0x24u), binding_load_float(fixed_end.y));
    count = word(bounds) + 1u;
    word(bounds) = count;
    kind = word(segment);
    const auto selected_end_width = rounded(binding_add_float(load(selected_edge, 0x10), single(selected_edge, 0xc)));
    store_point(segment, kind, selected_end_width, nullptr, at(bounds, count * 4u + 4u), at(bounds, count * 4u + 0x24u));
    word(bounds) = word(bounds) + 1u;

    // Main 00512BA6 / Server 005126B6: the parity test accepts only strict negative radius.
    if (word(segment) == 2 && binding_compare_float(load(segment, 0x44), zero) == X87Order::less) {
        const auto midpoint = repeat_point(segment, selected_edge, half, 0.5F);
        auto neighbor = repeat_point(segment, selected_edge, behind_mid, __builtin_bit_cast(float, 0x3ee66666u));
        // The FLD [ESP+0x20] at 00512C2F / 0051273F follows three pushes;
        // it reads the midpoint Y home at +0x14, as does 00512CEB / 005127FB.
        auto tangent = direction_from(midpoint, neighbor);
        auto target = repeat_point(segment, selected_edge, after, __builtin_bit_cast(float, 0x3f866666u));
        count = word(bounds);
        auto origin = previous_point(bounds, count);
        insert_intersection(bounds, count, origin, direction_from(origin, target), midpoint, tangent);

        neighbor = repeat_point(segment, selected_edge, ahead, __builtin_bit_cast(float, 0x3f0ccccdu));
        tangent = direction_from(midpoint, neighbor);
        target = repeat_point<true>(segment, selected_edge, before, __builtin_bit_cast(float, 0xbd4ccccdu));
        count = word(bounds);
        origin = previous_point(bounds, 1);
        insert_intersection(bounds, count, origin, direction_from(origin, target), midpoint, tangent);
    }
}

}

