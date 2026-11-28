#include "track_path_geometry_dependencies.h"

#include "core/server_material_state.h"
#include "core/x87_trig.h"
#include <intrin.h>

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64 && sizeof(void*) == 4);

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern float track_model_coefficients_007484d0[9];
void __cdecl normalize_track_vector_005f6580(float*);
void* __cdecl build_track_reset_axes_005f57f0(void*, void*, const void*);
#else
namespace nr::physics {
#endif

namespace {
using nr2003::core::binding_add_float;
using nr2003::core::binding_compare_float;
using nr2003::core::binding_load_float;
using nr2003::core::binding_store_float;
using nr2003::core::binding_subtract_float;
using nr2003::core::X87Order;

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto* lateral_profile = server_zero_state_00760000 + (0x00b8eb30 - 0x00760000);
constexpr auto* load_profile = server_zero_state_00760000 + (0x00b8eb2c - 0x00760000);
constexpr auto* lift_force = track_model_coefficients_007484d0 + 4;
constexpr auto* side_force = track_model_coefficients_007484d0 + 1;
constexpr auto* aero_force = track_model_coefficients_007484d0 + 5;
constexpr auto* response_scale = track_model_coefficients_007484d0 + 8;
constexpr auto& coefficients = coefficient_records_00749ad8;
constexpr auto read_model_scale = model_frame_scale_00579a00;
constexpr auto read_model_offset = model_frame_offset_005799f0;
constexpr auto normalize = normalize_track_vector_005f6580;
constexpr auto build_axes = build_track_reset_axes_005f57f0;
constexpr auto lift_response = evaluate_track_path_lift_0050afd0;
constexpr auto read_grip = track_material_grip_0050fbd0;
#else
constexpr auto* lateral_profile = track_path_field_00b8fac0;
constexpr auto* load_profile = track_path_field_00b8fabc;
constexpr auto* lift_force = track_path_field_00749478;
constexpr auto* side_force = track_path_field_0074946c;
constexpr auto* aero_force = track_path_field_0074947c;
constexpr auto* response_scale = track_path_field_00749488;
constexpr auto& coefficients = coefficient_records_0074aa70;
constexpr auto read_model_scale = nr2003::core::model_frame_scale_00579ef0;
constexpr auto read_model_offset = nr2003::core::model_frame_offset_00579ee0;
constexpr auto normalize = normalize_track_vector_005f6a70;
constexpr auto build_axes = nr2003::core::build_track_reset_axes_005f5ce0;
constexpr auto lift_response = evaluate_track_path_lift_0050b4c0;
constexpr auto read_grip = track_material_grip_005100c0;
#endif

constexpr float one = 1.0f, half = 0.5f, quarter = 0.25f;
constexpr float search_limit = 1000.0f, minimum_step = 0.05f;
constexpr float gravity = -0x1.39999ap+3f;
constexpr float forward_scale = 36.0f;
constexpr float line_force_scale = __builtin_bit_cast(float, 0x3a4a4588u);

struct Vector { float x, y, z; };
struct Frame {
    Vector position;
    std::uint32_t motion[6];
    Vector normal;
    std::uint32_t rotation;
    float axis_x, axis_y;
    std::uint32_t track[4];
    std::uint32_t surface;
};
static_assert(offsetof(Frame, normal) == 0x24 && offsetof(Frame, axis_x) == 0x34 &&
              offsetof(Frame, surface) == 0x4c);

const volatile float& cell(const void* address) {
    return *static_cast<const volatile float*>(address);
}

long double multiply(long double value, const volatile float& factor) {
    __asm__ volatile("fmuls %1" : "+t"(value) : "m"(factor));
    return value;
}

long double reciprocal(long double value) {
    __asm__ volatile("fdivrs %1" : "+t"(value) : "m"(one));
    return value;
}

long double square_root(long double value) {
    __asm__ volatile("fsqrt" : "+t"(value));
    return value;
}

bool less_or_unordered(long double left, long double right) {
    unsigned short status;
    __asm__ volatile("fcom %%st(1); fnstsw %%ax" : "=a"(status) : "t"(left), "u"(right));
    return (status & 0x100u) != 0;
}

long double product(const volatile float& a, const volatile float& b) {
    return multiply(binding_load_float(a), b);
}

long double difference(const volatile float& a, const volatile float& b) {
    return binding_subtract_float(binding_load_float(a), b);
}

float rounded(long double value) {
    float word;
    binding_store_float(&word, value);
    return word;
}

void publish(const void* slot, std::int32_t station, long double value) {
    auto* const profile = *static_cast<float* const volatile*>(slot);
    binding_store_float(profile + station, value);
}

long double divide(long double value, const volatile float& divisor) {
    __asm__ volatile("fdivs %1" : "+t"(value) : "m"(divisor));
    return value;
}

long double subtract_from(long double value, const volatile float& left) {
    __asm__ volatile("fsubrs %1" : "+t"(value) : "m"(left));
    return value;
}

X87Order compare(long double left, long double right) {
    unsigned short status;
    __asm__ volatile("fcom %%st(1); fnstsw %%ax" : "=a"(status) : "t"(left), "u"(right));
    return static_cast<X87Order>(status & 0x4500u);
}

long double dot(const Vector& left, const Vector& right) {
    return (product(left.z, right.z) + product(left.y, right.y)) + product(left.x, right.x);
}
}

// Main 0050B200 / Server 0050AD10: eight cdecl words and one ST0 result.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) long double __cdecl solve_track_path_primary_0050ad10(
#else
__declspec(noinline) long double __cdecl solve_track_path_primary_0050b200(
#endif
    std::uint32_t mode, const float* first, const void* frame, const float* next,
    const float* incoming, float* row_speed, std::int32_t station, float* direction) {
    // Native code reuses its caller-owned argument words as Float32 scratch.
    __asm__ volatile("" : : "m"(mode), "m"(first), "m"(next), "m"(frame), "m"(incoming),
                     "m"(row_speed), "m"(station), "m"(direction));
    auto* const homes = static_cast<float*>(_AddressOfReturnAddress()) + 1;
    auto& grip = static_cast<volatile float&>(homes[0]);
    auto& step = static_cast<volatile float&>(homes[1]);
    auto& load = static_cast<volatile float&>(homes[2]);
    auto& speed = static_cast<volatile float&>(homes[3]);
    auto& speed_squared = static_cast<volatile float&>(homes[4]);
    auto& supported = static_cast<volatile float&>(homes[6]);
    auto& lateral = static_cast<volatile float&>(homes[7]);

    binding_store_float(direction, difference(next[0], first[0]));
    binding_store_float(direction + 1, difference(next[1], first[1]));
    binding_store_float(direction + 2, difference(next[2], first[2]));
    normalize(direction);

    const auto& current = *static_cast<const volatile Frame*>(frame);
    const auto& normal = current.normal;
    const float normal_z = normal.z;
    const auto cross_z = rounded(product(normal.x, direction[1]) - product(normal.y, direction[0]));
    const auto cross_x = product(direction[2], normal.y) - product(normal.z, direction[1]);
    const auto cross_y = rounded(product(normal.z, direction[0]) - product(direction[2], normal.x));
    const auto delta_x = difference(incoming[0], direction[0]);
    const auto delta_y = difference(incoming[1], direction[1]);
    const auto delta_z = rounded(difference(incoming[2], direction[2]));
    const auto dx = difference(next[0], current.position.x);
    const auto dy = difference(next[1], current.position.y);
    const auto dz = difference(next[2], current.position.z);
    binding_store_float(homes + 3, reciprocal(square_root((dz * dz + dy * dy) + dx * dx)));

    const auto scaled_x = rounded(multiply(delta_x, speed));
    const auto scaled_y = multiply(delta_y, speed);
    const auto scaled_z = product(delta_z, speed);
    const auto turn = (multiply(scaled_y, cross_y) + binding_load_float(scaled_x) * cross_x) +
                      multiply(scaled_z, cross_z);
    binding_store_float(homes + 7, turn);
    publish(lateral_profile, station, binding_load_float(lateral));
    const auto vertical = (multiply(scaled_z, normal.z) + multiply(scaled_y, normal.y)) +
                          product(scaled_x, normal.x);
    binding_store_float(homes + 2, vertical);
    publish(load_profile, station, vertical);
    binding_store_float(homes + 3, product(search_limit, half));
    binding_store_float(homes + 1, product(search_limit, quarter));

    if (mode == 11) {
        Vector axis{current.axis_x, current.axis_y, 0.0f};
        Vector across;
        // Flat normals leave across untouched. Only Y and Z had prior stack writes.
        __asm__ volatile("" : "=m"(across.x));
        across.y = cross_y;
        across.z = cross_z;
        const auto scaled_speed = product(row_speed[0], forward_scale);
        binding_store_float(homes + 3, scaled_speed);
        const auto magnitude = multiply(multiply(multiply(scaled_speed, speed), lateral), line_force_scale);
        const Vector force{rounded(magnitude * cross_x), rounded(multiply(magnitude, cross_y)),
                           rounded(multiply(magnitude, cross_z))};
        build_axes(&axis, &across, const_cast<const Vector*>(&normal));
        const auto projection = (product(force.z, across.z) + product(force.y, across.y)) +
                                product(across.x, force.x);
        binding_store_float(row_speed + 2, projection);
        return binding_load_float(speed);
    }

    auto bank = product(gravity, normal_z);
    const auto normal_force = [&]() {
        const auto aerodynamic = multiply(multiply(binding_load_float(cell(lift_force)), speed), speed);
        return (binding_load_float(supported) - bank) - aerodynamic;
    };
    long double next_step;
    do {
        const auto square = product(speed, speed);
        binding_store_float(homes + 4, square);
        binding_store_float(homes + 6, multiply(square, load));
        const auto force = rounded(normal_force());
        binding_store_float(homes, lift_response(force, speed));
        binding_store_float(homes, multiply(read_grip(current.surface), grip));
        bank = product(gravity, normal_z);

        const auto required = __builtin_fabsl(product(speed_squared, lateral) - product(gravity, cross_z));
        const auto available = multiply(normal_force(), grip);
        const auto adjusted_speed = less_or_unordered(available, required)
            ? difference(speed, step)
            : binding_add_float(binding_load_float(step), speed);
        binding_store_float(homes + 3, adjusted_speed);
        next_step = product(step, half);
        binding_store_float(homes + 1, next_step);
    } while (binding_compare_float(next_step, minimum_step) == X87Order::greater);
    return binding_load_float(speed);
}

// Main 0050B530 / Server 0050B040: ten cdecl words and one ST0 result.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) long double __cdecl solve_track_path_secondary_0050b040(
#else
__declspec(noinline) long double __cdecl solve_track_path_secondary_0050b530(
#endif
    std::uint32_t mode, const float* first, const void* frame, const float* next,
    const float* incoming, float* row_speed_or_output, std::int32_t station, float* direction,
    float speed_cap, float speed) {
    // These words are Float32 scratch, visible to the assembly callers after RET.
    __asm__ volatile("" : : "m"(mode), "m"(first), "m"(frame), "m"(next), "m"(incoming),
        "m"(row_speed_or_output), "m"(station), "m"(direction), "m"(speed_cap), "m"(speed));
    const void* volatile saved_frame = frame;
    float* volatile saved_direction = direction;
    auto* const homes = static_cast<float*>(_AddressOfReturnAddress()) + 1;
    const auto* const live = static_cast<volatile float*>(homes);
    const auto& lateral = live[1];
    const auto& distance = live[2];
    const auto& load = live[3];
    const auto& lift_or_model_scale = live[4];
    const auto& aero_load = live[6];
    const auto& height_or_force = live[7];
    const auto& cap = live[8];
    const auto& input_speed = live[9];

    binding_store_float(direction, difference(next[0], first[0]));
    binding_store_float(direction + 1, difference(next[1], first[1]));
    binding_store_float(direction + 2, difference(next[2], first[2]));
    normalize(direction);

    const auto& current = *static_cast<const volatile Frame*>(saved_frame);
    const auto& normal = current.normal;
    reinterpret_cast<volatile std::uint32_t*>(homes)[7] =
        reinterpret_cast<const volatile std::uint32_t&>(normal.z);
    const auto* const normalized = saved_direction;
    const auto direction_z = normalized[2];
    const auto cross_z = rounded(product(normal.x, normalized[1]) - product(normalized[0], normal.y));
    const auto cross_x = rounded(product(normalized[2], normal.y) - product(normal.z, normalized[1]));
    const auto cross_y = rounded(product(normalized[0], normal.z) - product(normalized[2], normal.x));
    const auto delta_x = difference(incoming[0], normalized[0]);
    const auto delta_y = difference(incoming[1], normalized[1]);
    const auto delta_z = rounded(difference(incoming[2], normalized[2]));
    const auto dx = difference(next[0], current.position.x);
    const auto dy = difference(next[1], current.position.y);
    const auto dz = difference(next[2], current.position.z);
    binding_store_float(homes + 2, square_root((dz * dz + dy * dy) + dx * dx));
    binding_store_float(homes + 3, divide(binding_load_float(one), distance));
    const auto scaled_x = rounded(multiply(delta_x, load));
    const auto scaled_y = multiply(delta_y, load);
    const auto scaled_z = product(delta_z, load);

    const auto turn = (multiply(scaled_y, cross_y) + product(scaled_x, cross_x)) +
        multiply(scaled_z, cross_z);
    binding_store_float(homes + 1, turn);
    publish(lateral_profile, station, binding_load_float(lateral));
    const auto vertical = (multiply(scaled_z, normal.z) + multiply(scaled_y, normal.y)) +
        product(scaled_x, normal.x);
    binding_store_float(homes + 3, vertical);
    publish(load_profile, station, vertical);

    if (mode == 11)
        return product(row_speed_or_output[0], forward_scale);

    constexpr float zero = 0.0f, coast = -0x1.47ae14p-4f;
    constexpr float grade_bias = 0x1.1eb852p-5f, time_scale = 0x1.c71c72p-6f;
    const auto at_speed = [&](long double value) { return multiply(multiply(value, input_speed), input_speed); };
    if (binding_compare_float(binding_load_float(input_speed), zero) == X87Order::greater) {
        const auto normal_force = [&] {
            const auto weighted = subtract_from(product(gravity, height_or_force), load);
            return weighted - at_speed(binding_load_float(cell(lift_force)));
        };
        binding_store_float(homes + 3, at_speed(binding_load_float(load)));
        const auto force = rounded(normal_force());
        binding_store_float(homes + 4, lift_response(force, input_speed));
        const auto grip = multiply(read_grip(current.surface), lift_or_model_scale);
        binding_store_float(homes + 7, normal_force());
        const auto available = grip * product(coefficients[66].value, height_or_force);
        const auto required = __builtin_fabsl(at_speed(binding_load_float(lateral)) - product(cross_z, gravity));
        binding_store_float(homes + 3, binding_load_float(coast) * required);
        if (compare(available, required) == X87Order::greater) {
            const auto ratio = required / available;
            const auto excess = multiply(subtract_from(ratio * ratio, one), cell(side_force)) * available;
            binding_store_float(homes + 3, subtract_from(excess, load));
        }

        const auto aero = (at_speed(binding_load_float(cell(aero_force))) + product(gravity, direction_z)) +
            product(gravity, grade_bias);
        binding_store_float(homes + 6, aero);
        binding_store_float(homes + 4, at_speed(read_model_scale(current.surface)));
        const auto adjusted = binding_add_float(read_model_offset(current.surface), lift_or_model_scale);
        const auto resistance = binding_add_float(
            subtract_from(multiply(divide(adjusted, cell(response_scale)), height_or_force), aero_load), load);
        const auto candidate = subtract_from(resistance * divide(binding_load_float(distance), input_speed),
            input_speed);
        if (compare(binding_load_float(cap), candidate) != X87Order::less)
            binding_store_float(homes + 8, candidate);
    }

    const auto forward_speed = product(cap, time_scale);
    const auto& output_frame = *static_cast<const volatile Frame*>(saved_frame);
    Vector axis{output_frame.axis_x, output_frame.axis_y, 0.0f};
    Vector across;
    // Flat normals leave across untouched. Unlike primary, secondary had no prior writes to it.
    __asm__ volatile("" : "=m"(across));
    const auto* const unit_direction = saved_direction;
    const Vector forward{rounded(multiply(forward_speed, unit_direction[0])),
        rounded(multiply(forward_speed, unit_direction[1])),
        rounded(multiply(forward_speed, unit_direction[2]))};
    const auto force_scale = multiply(multiply(product(lateral, cap), cap), line_force_scale);
    const Vector force{rounded(binding_load_float(cross_x) * force_scale),
        rounded(binding_load_float(cross_y) * force_scale), rounded(multiply(force_scale, cross_z))};
    build_axes(&axis, &across, const_cast<const Vector*>(&output_frame.normal));
    binding_store_float(row_speed_or_output, dot(forward, axis));
    binding_store_float(row_speed_or_output + 1, dot(forward, across));
    binding_store_float(row_speed_or_output + 2, dot(across, force));
    return binding_load_float(cap);
}
}
