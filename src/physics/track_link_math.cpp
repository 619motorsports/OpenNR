#include "track_links.h"
#include "track_coordinates.h"
#include "core/x87_vector_normalize.h"

#pragma STDC FENV_ACCESS ON

namespace nr::physics {
std::uint8_t __cdecl track_segments_intersect_words_005124ea(std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t)
    __asm__("?track_segments_intersect_005124ea@physics@nr@@YAEMMMMMMMM@Z");

namespace {
using namespace nr2003::core;

__forceinline std::uint16_t compare_ordered(long double left, long double right) {
    std::uint16_t status;
    __asm__ volatile("fcompp; fnstsw %%ax" : "=a"(status) : "t"(left), "u"(right) : "st", "st(1)");
    return status;
}

template<class T> const volatile T& field(const void* data, unsigned offset) {
    struct [[gnu::packed, gnu::may_alias]] Field { T value; };
    return reinterpret_cast<const volatile Field*>(static_cast<const std::uint8_t*>(data) + offset)->value;
}
}

// Main 00519540 / Server 00519050. Straight sections reload the arguments after writing X.
void __fastcall calculate_track_point_00519540(const void* row, void*, float along_arg, float across_arg,
                                              float* x_arg, float* y_arg) {
    __asm__ volatile("" : : "m"(along_arg), "m"(across_arg), "m"(x_arg), "m"(y_arg));
    auto* homes = static_cast<std::uint8_t*>(__builtin_frame_address(0)) + 8;
    const auto kind = field<std::uint32_t>(row, 0);
    const auto along = binding_load_float(field<float>(homes, 0));
    if (kind == 1) {
        auto forward = binding_multiply_float(along, field<float>(row, 0x44));
        auto* x = field<float*>(homes, 8);
        forward = binding_multiply_float(forward, field<float>(row, 8));
        auto lateral = binding_multiply_float(binding_load_float(field<float>(homes, 4)), field<float>(row, 0x40));
        binding_store_float(x, binding_add_float(forward + lateral, field<float>(row, 0x30)));

        forward = binding_multiply_float(binding_load_float(field<float>(homes, 0)), field<float>(row, 0x40));
        forward = binding_multiply_float(forward, field<float>(row, 8));
        const auto base_y = binding_subtract_from_float(forward, field<float>(row, 0x34));
        lateral = binding_multiply_float(binding_load_float(field<float>(homes, 4)), field<float>(row, 0x44));
        auto* y = field<float*>(homes, 12);
        binding_store_float(y, base_y + lateral);
        return;
    }

    const auto turn = binding_multiply_float(along, field<float>(row, 0x50));
    binding_store_float(homes, binding_add_float(turn, field<float>(row, 0x4c)));
    float cosine, sine;
    binding_sincos(field<float>(homes, 0), cosine, sine);
    const auto radius = binding_subtract_float(binding_load_float(field<float>(row, 0x44)), field<float>(homes, 4));
    auto* x = field<float*>(homes, 8);
    auto* y = field<float*>(homes, 12);
    const auto x_delta = binding_load_float(sine) * radius;
    binding_store_float(x, binding_add_float(x_delta, field<float>(row, 0x30)));
    const auto y_delta = binding_load_float(cosine) * radius;
    binding_store_float(y, binding_subtract_from_float(y_delta, field<float>(row, 0x34)));
}

// Main 005F6A70 / Server 005F6580.
__declspec(noinline) void __cdecl normalize_track_vector_005f6a70(float* vector_arg) {
    __asm__ volatile("" : : "m"(vector_arg));
    auto* home = static_cast<std::uint8_t*>(__builtin_frame_address(0)) + 8;
    normalize_vector_x87(field<float*>(home, 0), *reinterpret_cast<const volatile float*>(track_link_constant_006f8b88),
                         track_one_006e97d8);
}

// Main 005123CA / Server 00511EDA. Reuse the bounds argument word for edge Y.
__declspec(noinline) std::uint8_t __cdecl track_line_bounds_overlap_005123ca(float, float, float, float, const void*) {
    using Word = std::uint32_t;
    auto* home = reinterpret_cast<volatile Word*>(static_cast<std::uint8_t*>(__builtin_frame_address(0)) + 8u);
    auto* values = reinterpret_cast<volatile float*>(home);
    const long double end_x = values[2];
    const long double start_x = values[0];
    volatile long double line_x = end_x - start_x;
    const Word bounds = home[4];
    volatile float delta_x = static_cast<float>(line_x);
    const long double end_y = values[3];
    const long double start_y = values[1];
    volatile long double line_y = end_y - start_y;
    auto count = *reinterpret_cast<const volatile std::int32_t*>(bounds);
    bool first_inside = true;
    bool second_inside = true;
    volatile float delta_y = static_cast<float>(line_y);
    if (count <= 0) return 1;
    Word index = 0;
    Word cursor = bounds + 0x24u;
    do {
        const Word next = index + 1u;
        const Word wrapped = static_cast<Word>(static_cast<std::int32_t>(next) % count);
        const long double next_x = *reinterpret_cast<const volatile float*>(bounds + wrapped * 4u + 4u);
        const long double current_x = *reinterpret_cast<const volatile float*>(cursor - 0x20u);
        volatile float edge_x = static_cast<float>(next_x - current_x);
        const long double next_y = *reinterpret_cast<const volatile float*>(bounds + wrapped * 4u + 0x24u);
        const long double current_y = *reinterpret_cast<const volatile float*>(cursor);
        volatile long double edge_y = next_y - current_y;
        const Word edge_x_word = *reinterpret_cast<const volatile Word*>(&edge_x);
        const Word origin_y_word = *reinterpret_cast<const volatile Word*>(cursor);
        values[4] = static_cast<float>(edge_y);
        const Word edge_y_word = home[4];
        const Word origin_x_word = *reinterpret_cast<const volatile Word*>(cursor - 0x20u);
        const Word delta_y_word = *reinterpret_cast<const volatile Word*>(&delta_y);
        const Word delta_x_word = *reinterpret_cast<const volatile Word*>(&delta_x);
        const Word start_y_word = home[1];
        const Word start_x_word = home[0];
        if (track_segments_intersect_words_005124ea(
            start_x_word, start_y_word, delta_x_word, delta_y_word,
            origin_x_word, origin_y_word, edge_x_word, edge_y_word)) return 1;
        if (first_inside) {
            const long double x = values[0];
            const long double origin_x = *reinterpret_cast<const volatile float*>(cursor - 0x20u);
            volatile long double dx = x - origin_x;
            const long double dy_edge = values[4];
            volatile long double first = dx * dy_edge;
            const long double y = values[1];
            const long double origin_y = *reinterpret_cast<const volatile float*>(cursor);
            volatile long double dy = y - origin_y;
            const long double dx_edge = edge_x;
            volatile long double second = dy * dx_edge;
            volatile long double cross = first - second;
            const long double zero = *static_cast<const volatile float*>(&track_zero_006ea454);
            const auto pair = compare_ordered(cross, zero) & 0x4100u;
            if (pair == 0 || pair == 0x4100u) first_inside = false;
        }
        if (second_inside) {
            const long double x = values[2];
            const long double origin_x = *reinterpret_cast<const volatile float*>(cursor - 0x20u);
            volatile long double dx = x - origin_x;
            const long double dy_edge = values[4];
            volatile long double first = dx * dy_edge;
            const long double y = values[3];
            const long double origin_y = *reinterpret_cast<const volatile float*>(cursor);
            volatile long double dy = y - origin_y;
            const long double dx_edge = edge_x;
            volatile long double second = dy * dx_edge;
            volatile long double cross = first - second;
            const long double zero = *static_cast<const volatile float*>(&track_zero_006ea454);
            const auto pair = compare_ordered(cross, zero) & 0x4100u;
            if (pair == 0 || pair == 0x4100u) second_inside = false;
        }
        count = *reinterpret_cast<const volatile std::int32_t*>(bounds);
        index = next;
        cursor += 4u;
    } while (static_cast<std::int32_t>(index) < count);
    return first_inside || second_inside;
}

// Main 005124EA / Server 00511FFA. Compare before rounding the divisor to float.
__declspec(noinline) std::uint8_t __cdecl track_segments_intersect_005124ea(float, float, float, float, float, float, float, float) {
    auto* values = reinterpret_cast<volatile float*>(static_cast<std::uint8_t*>(__builtin_frame_address(0)) + 8u);
    const long double dx = values[2];
    const long double other_dy = values[7];
    volatile long double first_product = dx * other_dy;
    const long double dy = values[3];
    const long double other_dx = values[6];
    volatile long double second_product = dy * other_dx;
    volatile long double determinant = first_product - second_product;
    volatile float rounded_determinant = static_cast<float>(determinant);
    const long double initial_zero = *static_cast<const volatile float*>(&track_zero_006ea454);
    if ((compare_ordered(determinant, initial_zero) & 0x4400u) == 0x4000u) return 0;
    const long double x = values[0];
    const long double other_x = values[4];
    volatile long double delta_x = x - other_x;
    const long double y = values[1];
    const long double other_y = values[5];
    volatile long double delta_y = y - other_y;
    const long double one = *static_cast<const volatile float*>(&track_one_006e97d8);
    const long double divisor = rounded_determinant;
    volatile long double reciprocal = one / divisor;
    const long double first_y = delta_y;
    const long double first_dx = values[6];
    volatile long double numerator_y = first_y * first_dx;
    const long double first_x = delta_x;
    const long double first_dy = values[7];
    volatile long double numerator_x = first_x * first_dy;
    volatile long double numerator = numerator_y - numerator_x;
    volatile long double parameter = numerator * reciprocal;
    values[6] = static_cast<float>(parameter);
    const long double second_y = delta_y;
    const long double second_dx = values[2];
    volatile long double other_numerator_y = second_y * second_dx;
    const long double second_x = delta_x;
    const long double second_dy = values[3];
    volatile long double other_numerator_x = second_x * second_dy;
    volatile long double other_numerator = other_numerator_y - other_numerator_x;
    volatile long double other_parameter = other_numerator * reciprocal;
    values[7] = static_cast<float>(other_parameter);
    const long double lower_first = values[6];
    const long double first_zero = *static_cast<const volatile float*>(&track_zero_006ea454);
    if (compare_ordered(lower_first, first_zero) & 0x100u) return 0;
    const long double upper_first = values[6];
    const long double first_one = *static_cast<const volatile float*>(&track_one_006e97d8);
    const auto first_pair = compare_ordered(upper_first, first_one) & 0x4100u;
    if (first_pair == 0 || first_pair == 0x4100u) return 0;
    const long double lower_second = values[7];
    const long double second_zero = *static_cast<const volatile float*>(&track_zero_006ea454);
    if (compare_ordered(lower_second, second_zero) & 0x100u) return 0;
    const long double upper_second = values[7];
    const long double second_one = *static_cast<const volatile float*>(&track_one_006e97d8);
    const auto second_pair = compare_ordered(upper_second, second_one) & 0x4100u;
    return second_pair != 0 && second_pair != 0x4100u;
}

// Main 00512D7A / Server 0051288A. Read both output pointers before writing X.
__declspec(noinline) std::uint8_t __cdecl track_line_intersection_00512d7a(
    float, float, float, float, float, float, float, float, float*, float*) {
    using Word = std::uint32_t;
    auto* home = reinterpret_cast<volatile Word*>(static_cast<std::uint8_t*>(__builtin_frame_address(0)) + 8u);
    auto* values = reinterpret_cast<volatile float*>(home);
    const long double dx = values[2];
    const long double other_dy = values[7];
    volatile long double first_product = dx * other_dy;
    const long double dy = values[3];
    const long double other_dx = values[6];
    volatile long double second_product = dy * other_dx;
    volatile long double determinant = first_product - second_product;
    const long double zero = *static_cast<const volatile float*>(&track_zero_006ea454);
    if ((compare_ordered(determinant, zero) & 0x4400u) == 0x4000u) return 0;
    const long double y = values[1];
    const long double other_y = values[5];
    volatile long double delta_y = y - other_y;
    const Word output_x = home[8];
    const Word output_y = home[9];
    const long double numerator_dx = values[6];
    volatile long double numerator_y = delta_y * numerator_dx;
    const long double x = values[0];
    const long double other_x = values[4];
    volatile long double delta_x = x - other_x;
    const long double numerator_dy = values[7];
    volatile long double numerator_x = delta_x * numerator_dy;
    volatile long double numerator = numerator_y - numerator_x;
    volatile long double parameter = numerator / determinant;
    const long double x_direction = values[2];
    volatile long double x_offset = x_direction * parameter;
    const long double x_origin = values[0];
    volatile long double result_x = x_offset + x_origin;
    *reinterpret_cast<volatile float*>(output_x) = static_cast<float>(result_x);
    const long double y_direction = values[3];
    volatile long double y_offset = parameter * y_direction;
    const long double y_origin = values[1];
    volatile long double result_y = y_offset + y_origin;
    *reinterpret_cast<volatile float*>(output_y) = static_cast<float>(result_y);
    return 1;
}
}

