#include "../platform/msvc_alias.h"
#include "track_links.h"
#include "track_coordinates.h"
#include "core/x87_trig.h"

#pragma STDC FENV_ACCESS ON
NR_ASSERT_X87_80();
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

namespace nr::physics {
namespace {
using namespace nr2003::core;

template<class T>
__forceinline volatile T& field(void* base, unsigned offset) {
#ifdef _WIN32
    struct [[gnu::packed, gnu::may_alias]] Field { T value; };
#else
    struct [[gnu::may_alias]] Field { T value; };
#endif
    return reinterpret_cast<volatile Field*>(static_cast<std::uint8_t*>(base) + offset)->value;
}

__forceinline const volatile float& single(const void* base, unsigned offset) {
#ifdef _WIN32
    struct [[gnu::packed, gnu::may_alias]] Single { float value; };
#else
    struct [[gnu::may_alias]] Single { float value; };
#endif
    return reinterpret_cast<const volatile Single*>(static_cast<const std::uint8_t*>(base) + offset)->value;
}

__forceinline long double times_zero(long double value) {
    return binding_multiply_float(value, track_zero_006ea454);
}

// Each side has three quartics. The tangent has two quartics and one linear component.
// The slope and anchor are separate results, with different intermediate spills.
template<bool SecondSide>
__forceinline void start_component(const void* edge, unsigned offset, float& slope, float& anchor) {
    const auto zero_a = times_zero(binding_load_float(single(edge, offset)));
    const auto first_term = binding_add_float(zero_a, single(edge, offset + 4));
    float first_sum;
    binding_store_float(&first_sum, SecondSide ? first_term + zero_a : zero_a + first_term);
    const auto middle = binding_add_float(times_zero(first_term), single(edge, offset + 8));
    const auto slope_prefix = times_zero(binding_load_float(first_sum)) + middle;
    float rounded_linear;
    binding_store_float(&rounded_linear, binding_add_float(times_zero(middle), single(edge, offset + 12)));
    binding_store_float(&slope, binding_add_float(times_zero(slope_prefix), rounded_linear));
    binding_store_float(&anchor, binding_add_float(times_zero(binding_load_float(rounded_linear)),
                                                   single(edge, offset + 16)));
}

__forceinline void end_component(const void* edge, unsigned offset, float& slope, float& anchor) {
    const auto first_term = binding_add_float(binding_load_float(single(edge, offset + 4)),
                                             single(edge, offset));
    const auto doubled = binding_add_float(first_term, single(edge, offset));
    const auto middle = binding_add_float(first_term, single(edge, offset + 8));
    float rounded_middle;
    binding_copy_float(&rounded_middle, middle);
    const auto slope_prefix = doubled + middle;
    const auto linear = binding_add_float(binding_load_float(rounded_middle), single(edge, offset + 12));
    binding_store_float(&slope, linear + slope_prefix);
    binding_store_float(&anchor, binding_add_float(linear, single(edge, offset + 16)));
}

template<bool End>
__forceinline void tangent_quartic(const void* edge, unsigned offset, float& tangent) {
    long double value;
    if constexpr (End) {
        value = binding_add_float(binding_load_float(single(edge, offset + 4)), single(edge, offset));
    } else {
        value = binding_add_float(times_zero(binding_load_float(single(edge, offset))), single(edge, offset + 4));
    }
    if constexpr (!End) value = times_zero(value);
    value = binding_add_float(value, single(edge, offset + 8));
    if constexpr (!End) value = times_zero(value);
    value = binding_add_float(value, single(edge, offset + 12));
    if constexpr (!End) value = times_zero(value);
    binding_store_float(&tangent, binding_add_float(value, single(edge, offset + 16)));
}

template<bool End>
__forceinline void build_tangent(const void* edge, float (&tangent)[3]) {
    tangent_quartic<End>(edge, 0xd0, tangent[0]);
    tangent_quartic<End>(edge, 0xe4, tangent[1]);
    auto z = binding_load_float(single(edge, 0x104));
    if constexpr (!End) z = times_zero(z);
    binding_store_float(&tangent[2], binding_add_float(z, single(edge, 0x100)));
}

__forceinline long double product(const float& a, const volatile float& b) {
    return binding_multiply_float(binding_load_float(a), b);
}

template<bool SecondSide>
__forceinline void cross_normal(float (&slope)[3], const float (&tangent)[3]) {
    long double x, y, z;
    if constexpr (SecondSide) {
        const auto x_positive = product(slope[1], tangent[2]);
        x = x_positive - product(tangent[1], slope[2]);
        const auto y_positive = product(tangent[0], slope[2]);
        y = y_positive - product(slope[0], tangent[2]);
        const auto z_positive = product(tangent[1], slope[0]);
        z = z_positive - product(tangent[0], slope[1]);
    } else {
        const auto x_positive = product(tangent[1], slope[2]);
        x = x_positive - product(slope[1], tangent[2]);
        const auto y_positive = product(slope[0], tangent[2]);
        y = y_positive - product(tangent[0], slope[2]);
        const auto z_positive = product(tangent[0], slope[1]);
        z = z_positive - product(tangent[1], slope[0]);
    }
    binding_store_float(&slope[2], z);
    binding_store_float(&slope[0], x);
    binding_store_float(&slope[1], y);
    normalize_track_vector_005f6a70(slope);
}

__forceinline void subtract_current(float (&normal)[3], const void* current) {
    binding_store_float(&normal[0], binding_subtract_float(binding_load_float(normal[0]), single(current, 0x20)));
    binding_store_float(&normal[1], binding_subtract_float(binding_load_float(normal[1]), single(current, 0x24)));
    binding_store_float(&normal[2], binding_subtract_float(binding_load_float(normal[2]), single(current, 0x28)));
    normalize_track_vector_005f6a70(normal);
}

__forceinline void add_next(float (&normal)[3], const void* next) {
    const auto x = binding_add_float(binding_load_float(normal[0]), single(next, 0x20));
    const auto y = binding_add_float(binding_load_float(normal[1]), single(next, 0x24));
    const auto z = binding_add_float(binding_load_float(normal[2]), single(next, 0x28));
    binding_store_float(&normal[0], x);
    binding_store_float(&normal[1], y);
    binding_store_float(&normal[2], z);
    normalize_track_vector_005f6a70(normal);
}

__forceinline void write_normal_component(void* edge, unsigned offset, float value) {
    field<std::uint32_t>(edge, offset) = __builtin_bit_cast(std::uint32_t, value);
}

template<bool Last = false>
__forceinline long double write_plane(void* edge, unsigned offset, const float (&normal)[3], const float (&anchor)[3]) {
    long double distance;
    if constexpr (Last) {
        // The fourth plane loads anchor Z, then publishes all three normal words before the dot.
        const auto z = binding_load_float(anchor[2]);
        write_normal_component(edge, offset, normal[0]);
        write_normal_component(edge, offset + 4, normal[1]);
        write_normal_component(edge, offset + 8, normal[2]);
        const auto z_product = binding_multiply_float(z, normal[2]);
        const auto yz = z_product + product(anchor[1], normal[1]);
        distance = -(yz + product(anchor[0], normal[0]));
    } else {
        const auto z = product(anchor[2], normal[2]);
        const auto y = product(anchor[1], normal[1]);
        write_normal_component(edge, offset, normal[0]);
        const auto yz = z + y;
        const auto x = product(anchor[0], normal[0]);
        write_normal_component(edge, offset + 4, normal[1]);
        write_normal_component(edge, offset + 8, normal[2]);
        distance = -(yz + x);
    }
    auto* distance_word = static_cast<std::uint8_t*>(edge) + offset + 12;
    if constexpr (Last) {
        binding_copy_float(distance_word, distance);
    } else {
        binding_store_float(distance_word, distance);
    }
    return distance;
}

__forceinline long double plane_dot(const void* edge, unsigned offset, const float (&point)[3]) {
    const auto z = product(point[2], single(edge, offset + 8));
    const auto yz = z + product(point[1], single(edge, offset + 4));
    return yz + product(point[0], single(edge, offset));
}

__forceinline bool strictly_behind(long double distance) {
    return binding_compare_float(distance, track_zero_006ea454) == X87Order::less;
}

__forceinline bool strictly_behind(const void* edge, unsigned offset, const float (&point)[3]) {
    return strictly_behind(binding_add_float(plane_dot(edge, offset, point), single(edge, offset + 12)));
}

}

// NR2003 Main 0x00512DEA / Server 0x005128FA. Both bodies call only vector
// normalization (Main 0x005F6A70 / Server 0x005F6580), twice per plane.
void __cdecl build_track_edge_planes_00512dea(void* edge, const void* current, const void* next) {
    float slope[3], end_slope_a[3], tangent[3];
    float start_a[3], start_b[3], end_a[3], end_b[3];

    start_component<false>(edge, 0x58, slope[0], start_a[0]);
    start_component<false>(edge, 0x6c, slope[1], start_a[1]);
    start_component<false>(edge, 0x80, slope[2], start_a[2]);
    build_tangent<false>(edge, tangent);
    cross_normal<false>(slope, tangent);
    subtract_current(slope, current);
    write_plane(edge, 0x10, slope, start_a);

    start_component<true>(edge, 0x94, slope[0], start_b[0]);
    start_component<true>(edge, 0xa8, slope[1], start_b[1]);
    start_component<true>(edge, 0xbc, slope[2], start_b[2]);
    cross_normal<true>(slope, tangent);
    subtract_current(slope, current);
    write_plane(edge, 0x20, slope, start_b);

    end_component(edge, 0x58, end_slope_a[0], end_a[0]);
    end_component(edge, 0x6c, end_slope_a[1], end_a[1]);
    end_component(edge, 0x80, end_slope_a[2], end_a[2]);
    build_tangent<true>(edge, tangent);
    cross_normal<false>(end_slope_a, tangent);
    add_next(end_slope_a, next);
    write_plane(edge, 0x30, end_slope_a, end_a);

    end_component(edge, 0x94, slope[0], end_b[0]);
    end_component(edge, 0xa8, slope[1], end_b[1]);
    end_component(edge, 0xbc, slope[2], end_b[2]);
    cross_normal<true>(slope, tangent);
    add_next(slope, next);
    const auto last_distance = write_plane<true>(edge, 0x40, slope, end_b);

    // Each pair short-circuits on equal, greater, or unordered. The last
    // pair uses the still-extended distance rather than the stored word.
    field<std::uint8_t>(edge, 0xc) = strictly_behind(edge, 0x10, end_a) && strictly_behind(edge, 0x10, end_b);
    field<std::uint8_t>(edge, 0xd) = strictly_behind(edge, 0x20, end_a) && strictly_behind(edge, 0x20, end_b);
    field<std::uint8_t>(edge, 0xe) = strictly_behind(edge, 0x30, start_a) && strictly_behind(edge, 0x30, start_b);
    field<std::uint8_t>(edge, 0xf) = strictly_behind(plane_dot(edge, 0x40, start_a) + last_distance) &&
                                     strictly_behind(plane_dot(edge, 0x40, start_b) + last_distance);
}


}

