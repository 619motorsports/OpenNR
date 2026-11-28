#include "track_edges.h"
#include "../core/x87_trig.h"

namespace nr::physics {

namespace {
using namespace nr2003::core;

__attribute__((always_inline)) inline long double subtract_double(long double lhs, const void* rhs) {
    __asm__ volatile("fsubl %1" : "+t"(lhs) : "m"(*static_cast<const X87DoubleBytes*>(rhs)));
    return lhs;
}

__attribute__((always_inline)) inline long double multiply_double(long double lhs, const void* rhs) {
    __asm__ volatile("fmull %1" : "+t"(lhs) : "m"(*static_cast<const X87DoubleBytes*>(rhs)));
    return lhs;
}

__attribute__((always_inline)) inline bool greater_than_half_turn(long double& sweep) {
    unsigned short status;
    __asm__ volatile("fcoml %2; fnstsw %%ax"
                     : "=a"(status), "+t"(sweep)
                     : "m"(*reinterpret_cast<const X87DoubleBytes*>(track_constant_006e97f8)));
    return (status & 0x4100u) == 0;
}

__attribute__((always_inline)) inline long double tangent_scale(
    long double dx, long double dy, const double& correction, long double denominator) {
    const auto length = __builtin_sqrtl(dy * dy + dx * dx);
    const auto corrected = multiply_double(length, &correction);
    return (corrected + corrected) / denominator;
}
}

// Main 0x005F65A0 / Server 0x005F60B0.
void __cdecl build_track_curve_005f65a0(
    const void* descriptor, double first_offset, double second_offset, std::uint32_t mode,
    TrackCurveCoefficients* x, TrackCurveCoefficients* y) {
    const auto* bytes = static_cast<const unsigned char*>(descriptor);
    float start_angle, end_angle, start_cos, start_sin, end_cos, end_sin;
    binding_store_float(&start_angle, binding_load_double(bytes + 0x20));
    binding_sincos(start_angle, start_cos, start_sin);
    binding_store_float(&end_angle, binding_load_double(bytes + 0x38));
    binding_sincos(end_angle, end_cos, end_sin);

    const volatile float start_origin_x = static_cast<float>(binding_load_double(bytes + 0x10));
    const volatile float start_origin_y = static_cast<float>(binding_load_double(bytes + 0x18));
    const volatile float end_origin_x = static_cast<float>(binding_load_double(bytes + 0x28));
    const volatile float end_origin_y = static_cast<float>(binding_load_double(bytes + 0x30));
    const long double first = binding_load_double(&first_offset);
    const long double second = binding_load_double(&second_offset);
    const volatile float first_rounded = static_cast<float>(first);
    const auto start_normal_x = -binding_load_float(start_sin);
    const auto end_normal_x = -binding_load_float(end_sin);

    // Only the first start X remains extended; the start and end Y products spill asymmetrically.
    const volatile float first_start_dx = static_cast<float>(start_normal_x * first);
    const volatile float first_start_dy = static_cast<float>(binding_multiply_float(first, start_cos));
    const auto x0 = binding_add_float(binding_load_float(start_origin_x), first_start_dx);
    const volatile float y0 = static_cast<float>(binding_add_float(binding_load_float(start_origin_y), first_start_dy));
    const volatile float second_start_dy = static_cast<float>(binding_multiply_float(second, start_cos));
    const volatile float x1 = static_cast<float>(binding_load_float(start_origin_x) + start_normal_x * second);
    const volatile float y1 = static_cast<float>(binding_add_float(binding_load_float(second_start_dy), start_origin_y));

    const auto* kind = reinterpret_cast<const volatile std::uint32_t*>(bytes + 0xc);
    const bool linear = *kind == 0 || static_cast<unsigned char>(mode) != 0;
    const auto rounded_first = binding_load_float(first_rounded);
    const volatile float first_end_dy = static_cast<float>(binding_multiply_float(rounded_first, end_cos));
    const volatile float xe0 = static_cast<float>(binding_load_float(end_origin_x) + end_normal_x * rounded_first);
    const volatile float ye0 = static_cast<float>(binding_add_float(binding_load_float(end_origin_y), first_end_dy));
    const volatile float second_end_dy = static_cast<float>(binding_multiply_float(second, end_cos));
    const volatile float xe1 = static_cast<float>(binding_load_float(end_origin_x) + end_normal_x * second);
    const volatile float ye1 = static_cast<float>(binding_add_float(binding_load_float(second_end_dy), end_origin_y));

    auto* const out_x = static_cast<volatile float*>(x->values);
    auto* const out_y = static_cast<volatile float*>(y->values);
    if (linear) {
        out_x[2] = 0.0f;
        out_x[1] = 0.0f;
        out_x[0] = 0.0f;
        out_x[3] = static_cast<float>(binding_load_float(xe1) - x0);
        out_x[4] = static_cast<float>(x0);
        out_y[2] = 0.0f;
        out_y[1] = 0.0f;
        out_y[0] = 0.0f;
        out_y[3] = static_cast<float>(binding_subtract_float(binding_load_float(ye1), y0));
        out_y[4] = y0;
        return;
    }

    auto sweep = __builtin_fabsl(subtract_double(binding_load_double(bytes + 0x38), bytes + 0x20));
    if (greater_than_half_turn(sweep))
        sweep = binding_subtract_from_double(sweep, track_constant_006efb78);
    const auto half = multiply_double(sweep, track_edge_constant_006ea668);
    const auto sine = __builtin_fabsl(binding_sin(half));
    const auto cosine = __builtin_fabsl(binding_cos(half));
    double dx0, dy0, dx1, dy1, correction;
    binding_store_double(&dx0, binding_load_float(xe0) - x0);
    binding_store_double(&dy0, binding_subtract_float(binding_load_float(ye0), y0));
    binding_store_double(&dx1, binding_subtract_float(binding_load_float(xe1), x1));
    binding_store_double(&dy1, binding_subtract_float(binding_load_float(ye1), y1));
    binding_store_double(&correction, binding_subtract_from_double(cosine, track_constant_006e9808));
    const auto denominator = multiply_double(sine * sine, track_edge_constant_006e9838);
    const auto& three = *reinterpret_cast<const float*>(&track_field_three_006ea62c);
    const auto& six = *reinterpret_cast<const float*>(track_edge_constant_006f3e2c);

    const auto scale0 = tangent_scale(binding_load_double(&dx0), binding_load_double(&dy0), correction, denominator);
    const volatile float xa0 = static_cast<float>(x0 + binding_multiply_float(scale0, start_cos));
    const auto ya0 = binding_add_float(binding_multiply_float(scale0, start_sin), y0);
    const volatile float xb0 = static_cast<float>(binding_load_float(xe0) - binding_multiply_float(scale0, end_cos));
    const volatile float yb0 = static_cast<float>(binding_load_float(ye0) - binding_multiply_float(scale0, end_sin));

    const auto xa0_3 = binding_multiply_float(binding_load_float(xa0), three);
    const auto xb0_3 = binding_multiply_float(binding_load_float(xb0), three);
    const volatile float cx0 = static_cast<float>(binding_add_float((xa0_3 - x0) - xb0_3, xe0));
    const volatile float x0_3 = static_cast<float>(binding_multiply_float(x0, three));
    const volatile float qx0 = static_cast<float>(
        binding_subtract_from_float(binding_multiply_float(binding_load_float(xa0), six), x0_3) + xb0_3);
    const volatile float lx0 = static_cast<float>(binding_subtract_float(xa0_3, x0_3));
    const volatile float ya0_3 = static_cast<float>(binding_multiply_float(ya0, three));
    const auto yb0_3 = binding_multiply_float(binding_load_float(yb0), three);
    const volatile float cy0 = static_cast<float>(binding_add_float(
        binding_subtract_from_float(binding_load_float(y0), ya0_3) - yb0_3, ye0));
    const volatile float y0_3 = static_cast<float>(binding_multiply_float(binding_load_float(y0), three));
    const volatile float qy0 = static_cast<float>(
        binding_subtract_from_float(binding_multiply_float(ya0, six), y0_3) + yb0_3);
    const volatile float ly0 = static_cast<float>(binding_subtract_float(binding_load_float(ya0_3), y0_3));

    const auto scale1 = tangent_scale(binding_load_double(&dx1), binding_load_double(&dy1), correction, denominator);
    const volatile float xa1 = static_cast<float>(binding_load_float(x1) + binding_multiply_float(scale1, start_cos));
    const auto ya1 = binding_add_float(binding_multiply_float(scale1, start_sin), y1);
    const volatile float xb1 = static_cast<float>(binding_load_float(xe1) - binding_multiply_float(scale1, end_cos));
    const auto yb1 = binding_load_float(ye1) - binding_multiply_float(scale1, end_sin);

    // The second end Y control is not spilled, unlike the first.
    const auto xa1_3 = binding_multiply_float(binding_load_float(xa1), three);
    const auto xb1_3 = binding_multiply_float(binding_load_float(xb1), three);
    const volatile float cx1 = static_cast<float>(binding_add_float(binding_subtract_float(xa1_3, x1) - xb1_3, xe1));
    const volatile float x1_3 = static_cast<float>(binding_multiply_float(binding_load_float(x1), three));
    const volatile float qx1 = static_cast<float>(
        binding_subtract_from_float(binding_multiply_float(binding_load_float(xa1), six), x1_3) + xb1_3);
    const volatile float lx1 = static_cast<float>(binding_subtract_float(xa1_3, x1_3));
    const volatile float ya1_3 = static_cast<float>(binding_multiply_float(ya1, three));
    const auto yb1_3 = binding_multiply_float(yb1, three);
    const volatile float cy1 = static_cast<float>(binding_add_float(
        binding_subtract_from_float(binding_load_float(y1), ya1_3) - yb1_3, ye1));
    const volatile float y1_3 = static_cast<float>(binding_multiply_float(binding_load_float(y1), three));
    const volatile float qy1 = static_cast<float>(
        binding_subtract_from_float(binding_multiply_float(ya1, six), y1_3) + yb1_3);
    const volatile float ly1 = static_cast<float>(binding_subtract_float(binding_load_float(ya1_3), y1_3));

    out_x[0] = static_cast<float>(binding_subtract_float(binding_load_float(cx1), cx0));
    out_x[1] = static_cast<float>(binding_subtract_float(binding_add_float(binding_load_float(qx1), cx0), qx0));
    out_x[2] = static_cast<float>(binding_subtract_float(binding_add_float(binding_load_float(lx1), qx0), lx0));
    out_x[3] = static_cast<float>(binding_add_float(binding_load_float(x1), lx0) - x0);
    out_x[4] = static_cast<float>(x0);
    out_y[0] = static_cast<float>(binding_subtract_float(binding_load_float(cy1), cy0));
    const auto y_cubic_sum = binding_add_float(binding_load_float(qy1), cy0);
    out_y[4] = y0;
    out_y[1] = static_cast<float>(binding_subtract_float(y_cubic_sum, qy0));
    out_y[2] = static_cast<float>(binding_subtract_float(binding_add_float(binding_load_float(ly1), qy0), ly0));
    out_y[3] = static_cast<float>(binding_subtract_float(binding_add_float(binding_load_float(y1), ly0), y0));
}

}

