#include "track_path_geometry_dependencies.h"

#include "core/x87_trig.h"
#include "core/server_material_state.h"
#include "track_frame.h"
#include <intrin.h>

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64);

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern float track_model_coefficients_007484d0[9];
long double __cdecl crt_power_006c5750(long double, long double);
struct TrackRangeFrame;
void __cdecl calculate_track_range_frame_005f5470(TrackRangeFrame*, std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl normalize_track_vector_005f6580(float*);
void* __cdecl build_track_reset_axes_005f57f0(void*, void*, const void*);
#else
namespace nr::physics {

long double __cdecl evaluate_track_path_power(long double base, long double exponent) {
    // The Main CRT entry takes base in ST1 and exponent in ST0.
    __asm__ volatile("call *%[entry]" : "+t"(exponent)
                     : "u"(base), [entry] "r"(&nr2003::core::crt_x87_pow_006c5c40)
                     : "st(1)", "eax", "ecx", "edx", "cc", "memory");
    return exponent;
}
#endif

namespace {
using nr2003::core::binding_add_float;
using nr2003::core::binding_compare_float;
using nr2003::core::binding_load_float;
using nr2003::core::binding_store_float;
using nr2003::core::X87Order;
using nr2003::core::binding_subtract_float;

struct ResponseCells {
    const void* slope;
    const void* intercept;
    const void* exponent;
};

#if defined(NR2003_SERVER_FOREGROUND)
template<unsigned Address>
constexpr auto bss = server_zero_state_00760000 + (Address - 0x00760000);
constexpr ResponseCells rear{bss<0x00b8eafc>, bss<0x00b8e274>, bss<0x00b8e3d8>};
constexpr ResponseCells front{bss<0x00b8e990>, bss<0x00b8eac8>, bss<0x00b8e2c4>};
constexpr auto* mix = track_model_coefficients_007484d0;
constexpr auto* blend = track_model_coefficients_007484d0 + 6;
constexpr auto* ratio = track_model_coefficients_007484d0 + 7;
constexpr auto& coefficients = coefficient_records_00749ad8;
constexpr auto power = crt_power_006c5750;
constexpr auto evaluate_front = evaluate_track_path_front_00509d00;
constexpr auto evaluate_rear = evaluate_track_path_rear_00509cc0;
constexpr auto* aero_force = track_model_coefficients_007484d0 + 5;
constexpr auto* lift_force = track_model_coefficients_007484d0 + 4;
constexpr auto* side_force = track_model_coefficients_007484d0 + 1;
constexpr auto* response_scale = track_model_coefficients_007484d0 + 8;
constexpr auto* peak_load = bss<0x00b8e2c8>;
constexpr auto* max_drive = bss<0x00b8e878>;
constexpr auto* row_count = bss<0x00b8eb10>;
constexpr auto* lateral_profile = bss<0x00b8eb30>;
constexpr auto* load_profile = bss<0x00b8eb2c>;
constexpr auto read_material_grip = track_material_grip_0050fbd0;
constexpr auto read_model_scale = model_frame_scale_00579a00;
constexpr auto read_model_offset = model_frame_offset_005799f0;
constexpr auto normalize_axis = normalize_track_vector_005f6580;
constexpr auto build_path_axes = build_track_reset_axes_005f57f0;
constexpr auto drag_response = evaluate_track_path_drag_00509c80;
constexpr auto lift_response = evaluate_track_path_lift_0050afd0;
#else
constexpr ResponseCells rear{track_path_field_00b8fa8c, track_path_field_00b8f204, track_path_field_00b8f368};
constexpr ResponseCells front{track_path_field_00b8f920, track_path_field_00b8fa58, track_path_field_00b8f254};
constexpr auto* mix = track_path_field_00749468;
constexpr auto* blend = track_path_field_00749480;
constexpr auto* ratio = track_path_field_00749484;
constexpr auto& coefficients = coefficient_records_0074aa70;
constexpr auto power = evaluate_track_path_power;
constexpr auto evaluate_front = evaluate_track_path_front_0050a1f0;
constexpr auto evaluate_rear = evaluate_track_path_rear_0050a1b0;
constexpr auto* aero_force = track_path_field_0074947c;
constexpr auto* lift_force = track_path_field_00749478;
constexpr auto* side_force = track_path_field_0074946c;
constexpr auto* response_scale = track_path_field_00749488;
constexpr auto* peak_load = nr2003::core::model_prepare_scalar_00b8f258;
constexpr auto* max_drive = track_path_field_00b8f808;
constexpr auto* row_count = nr2003::core::track_frame_row_00b8faa0;
constexpr auto* lateral_profile = track_path_field_00b8fac0;
constexpr auto* load_profile = track_path_field_00b8fabc;
constexpr auto read_material_grip = track_material_grip_005100c0;
constexpr auto read_model_scale = nr2003::core::model_frame_scale_00579ef0;
constexpr auto read_model_offset = nr2003::core::model_frame_offset_00579ee0;
constexpr auto normalize_axis = normalize_track_vector_005f6a70;
constexpr auto build_path_axes = nr2003::core::build_track_reset_axes_005f5ce0;
constexpr auto drag_response = evaluate_track_path_drag_0050a170;
constexpr auto lift_response = evaluate_track_path_lift_0050b4c0;
#endif

const volatile float& cell(const void* address) {
    return *static_cast<const volatile float*>(address);
}

long double multiply(long double value, const volatile float& factor) {
    __asm__ volatile("fmuls %1" : "+t"(value) : "m"(factor));
    return value;
}

long double curve(const ResponseCells& fields, const float& input) {
    constexpr float threshold = 0.75f;
    if (binding_compare_float(binding_load_float(input), threshold) == X87Order::less)
        return binding_add_float(multiply(binding_load_float(cell(fields.slope)), input), cell(fields.intercept));
    const auto base = binding_load_float(input);
    const auto exponent = binding_load_float(cell(fields.exponent));
    return power(base, exponent);
}

long double divide(long double value, const volatile float& divisor) {
    __asm__ volatile("fdivs %1" : "+t"(value) : "m"(divisor));
    return value;
}

long double difference(const volatile float& left, long double right) {
    __asm__ volatile("fsubrs %1" : "+t"(right) : "m"(left));
    return right;
}

long double square_root(long double value) {
    __asm__ volatile("fsqrt" : "+t"(value));
    return value;
}

bool greater(long double left, long double right) {
    unsigned short status;
    __asm__ volatile("fcom %%st(1); fnstsw %%ax" : "=a"(status) : "t"(left), "u"(right));
    return (status & 0x4100u) == 0;
}

float rounded(long double value) {
    float result;
    binding_store_float(&result, value);
    return result;
}

struct ResponseVector { float x, y, z; };
struct ResponseRow { std::uint32_t fields[5]; float lateral; std::uint32_t tail; };
struct ResponseFrame {
    ResponseVector position;
    std::uint32_t motion[6];
    ResponseVector normal;
    std::uint32_t rotation;
    float axis_x, axis_y;
    std::uint32_t track[4];
    std::uint32_t surface, kind, hint;
};
static_assert(sizeof(ResponseRow) == 0x1c && offsetof(ResponseRow, lateral) == 0x14);
static_assert(sizeof(ResponseFrame) == 0x58 && offsetof(ResponseFrame, normal) == 0x24 &&
    offsetof(ResponseFrame, axis_x) == 0x34 && offsetof(ResponseFrame, surface) == 0x4c &&
    offsetof(ResponseFrame, hint) == 0x54);

__forceinline void* build_axes(void* const volatile* words) {
    const auto* const basis = static_cast<const volatile ResponseVector*>(words[2]);
    constexpr float zero = 0.0f;
    const bool flat = binding_compare_float(binding_load_float(basis->z), zero) == X87Order::equal;
    auto* const axis = static_cast<ResponseVector*>(words[0]);
    auto& live_axis = *static_cast<volatile ResponseVector*>(axis);
    if (flat) {
        reinterpret_cast<volatile std::uint32_t&>(live_axis.z) = 0;
        return axis;
    }
    const auto horizontal_x = multiply(binding_load_float(live_axis.x), basis->x);
    const auto horizontal_y = multiply(binding_load_float(basis->y), live_axis.y);
    binding_store_float(&axis->z, -divide(horizontal_x + horizontal_y, basis->z));
    normalize_axis(&axis->x);

    const auto x_left = multiply(binding_load_float(live_axis.z), basis->y);
    const auto x_right = multiply(binding_load_float(live_axis.y), basis->z);
    auto* const across = static_cast<ResponseVector*>(words[1]);
    const auto x = x_left - x_right;
    const auto y_left = multiply(binding_load_float(live_axis.x), basis->z);
    const auto y_right = multiply(binding_load_float(live_axis.z), basis->x);
    const auto y = y_left - y_right;
    const auto z_left = multiply(binding_load_float(basis->x), live_axis.y);
    const auto z_right = multiply(binding_load_float(live_axis.x), basis->y);
    binding_store_float(&across->z, z_left - z_right);
    binding_store_float(&across->x, x);
    binding_store_float(&across->y, y);
    return across;
}

void sample(ResponseFrame& frame, const volatile ResponseRow* rows, std::int32_t index) {
    const auto lateral = rounded(binding_load_float(rows[index].lateral));
    const auto position = rounded(static_cast<long double>(index) * 3.0L);
    __asm__ volatile("" : "=m"(frame.hint));
#if defined(NR2003_SERVER_FOREGROUND)
    calculate_track_range_frame_005f5470(reinterpret_cast<TrackRangeFrame*>(&frame),
        __builtin_bit_cast(std::uint32_t, position), __builtin_bit_cast(std::uint32_t, lateral), 0);
#else
    calculate_track_frame_005f5960(&frame, position, lateral, 0.0f);
#endif
}

const volatile float& profile(const void* pointer_cell, std::int32_t index) {
    return (*static_cast<const volatile float* const volatile*>(pointer_cell))[index];
}

long double evaluate_response(std::uint32_t rows_word, std::uint32_t station, const float& speed) {
    constexpr float gravity = -0x1.39999ap+3f, coast = -0x1.47ae14p-4f;
    constexpr float grade_bias = 0x1.1eb852p-5f, time_scale = 0x1.c71c72p-6f;
    const auto index = static_cast<std::int32_t>(station);
    const auto* const rows = reinterpret_cast<const volatile ResponseRow*>(rows_word);
    const auto at_speed = [&speed](long double value) { return multiply(multiply(value, speed), speed); };
    const auto drag = rounded(at_speed(binding_load_float(cell(aero_force))));

    ResponseFrame current;
    sample(current, rows, index);
    ResponseVector axis{current.axis_x, current.axis_y, 0.0f}, across;
    __asm__ volatile("" : "=m"(across));
    build_path_axes(&axis, &across, &current.normal);
    const auto lateral = rounded(binding_load_float(profile(lateral_profile, index)));
    const auto load = rounded(at_speed(binding_load_float(profile(load_profile, index))));
    const auto normal_force = [&]() {
        const auto supported = difference(load, multiply(binding_load_float(gravity), current.normal.z));
        return supported - at_speed(binding_load_float(cell(lift_force)));
    };

    const auto lift = rounded(lift_response(rounded(normal_force()), speed));
    const auto grip = rounded(multiply(read_material_grip(current.surface), lift));
    const auto normal = normal_force();
    const auto normal_word = rounded(normal);
    if (binding_compare_float(normal, cell(peak_load)) == X87Order::greater) {
        auto& bits = *reinterpret_cast<volatile std::uint32_t*>(peak_load);
        bits = __builtin_bit_cast(std::uint32_t, normal_word);
    }
    const auto grip_limit = rounded(multiply(binding_load_float(normal_word), grip));
    const auto cornering = at_speed(binding_load_float(lateral));
    const auto bank = multiply(binding_load_float(gravity), across.z);
    const auto required = __builtin_fabsl(cornering - bank);
    auto drive = rounded(binding_load_float(coast) * required);
    if (greater(binding_load_float(grip_limit), required)) {
        const auto share = divide(required, grip_limit);
        const auto straight = square_root(1.0L - share * share);
        const auto side = multiply(multiply(straight, cell(side_force)), grip_limit);
        const auto combined = binding_add_float(side, drive);
        const auto& model = static_cast<const volatile nr::physics::CoefficientRecord&>(coefficients[10]).value;
        drive = rounded(combined - multiply(binding_load_float(drag) + combined, model));
        const auto traction = multiply(drag_response(grip), grip_limit);
        if (greater(binding_load_float(drive), traction)) drive = rounded(traction);
        const auto cap = divide(binding_load_float(cell(max_drive)), speed) * -binding_load_float(gravity);
        if (greater(binding_load_float(drive), cap)) drive = rounded(cap);
    }

    ResponseFrame next;
    const auto following = static_cast<std::int32_t>(station + 1u) %
                           *reinterpret_cast<const volatile std::int32_t*>(row_count);
    sample(next, rows, following);
    const auto dx = rounded(binding_subtract_float(binding_load_float(next.position.x), current.position.x));
    const auto dy = rounded(binding_subtract_float(binding_load_float(next.position.y), current.position.y));
    const auto dz = rounded(binding_subtract_float(binding_load_float(next.position.z), current.position.z));
    const auto grade = rounded(binding_add_float(
        multiply(binding_add_float(binding_load_float(axis.z), grade_bias), gravity), drag));
    const auto resistance_at_speed = rounded(at_speed(read_model_scale(current.surface)));
    const auto resistance = divide(binding_add_float(read_model_offset(current.surface), resistance_at_speed),
                                   cell(response_scale));
    const auto available = binding_add_float(difference(grade, multiply(resistance, normal_word)), drive);
    const auto square = [](const float& v) { return multiply(binding_load_float(v), v); };
    const auto interval = divide(square_root((square(dz) + square(dy)) + square(dx)), speed);
    return multiply(available * interval, time_scale);
}
}

// Main 0050A170 / Server 00509C80.
#if defined(NR2003_SERVER_FOREGROUND)
long double __cdecl evaluate_track_path_drag_00509c80(float input) {
#else
long double __cdecl evaluate_track_path_drag_0050a170(float input) {
#endif
    constexpr float minimum = 0.1f;
    const auto& drag = static_cast<const volatile nr::physics::CoefficientRecord&>(coefficients[65]).value;
    const auto product = multiply(binding_load_float(drag), input);
    auto divider = 1.0L - binding_load_float(cell(ratio)) * product;
    if (binding_compare_float(divider, minimum) == X87Order::less) divider = minimum;
    return multiply(product / divider, cell(blend));
}

// Main 0050A1B0 / Server 00509CC0.
#if defined(NR2003_SERVER_FOREGROUND)
long double __cdecl evaluate_track_path_rear_00509cc0(float input) {
#else
long double __cdecl evaluate_track_path_rear_0050a1b0(float input) {
#endif
    return curve(rear, input);
}

// Main 0050A1F0 / Server 00509D00.
#if defined(NR2003_SERVER_FOREGROUND)
long double __cdecl evaluate_track_path_front_00509d00(float input) {
#else
long double __cdecl evaluate_track_path_front_0050a1f0(float input) {
#endif
    return curve(front, input);
}

// Main 0050B4C0 / Server 0050AFD0. Both rounded values reuse the first argument word.
#if defined(NR2003_SERVER_FOREGROUND)
long double __cdecl evaluate_track_path_lift_0050afd0(float force, float load) {
#else
long double __cdecl evaluate_track_path_lift_0050b4c0(float force, float load) {
#endif
    constexpr float divisor = -0x1.39999ap+3f, decay = -0x1.4bd3eep-12f, gain = 0x1.e147aep-1f;
    __asm__ volatile("" : : "m"(force), "m"(load));
    auto* const homes = static_cast<volatile float*>(_AddressOfReturnAddress()) + 1;
    auto scaled = binding_load_float(homes[0]);
    __asm__ volatile("fdivs %1; fchs" : "+t"(scaled) : "m"(divisor));
    auto* const first = const_cast<float*>(homes);
    binding_store_float(first, scaled);
    const float input = homes[0];
    binding_store_float(first, evaluate_front(input));
    const auto rear_value = evaluate_rear(input);
    const auto sum = binding_add_float(rear_value, homes[0]);
    const auto response = multiply(sum, cell(mix)) * 0.5L;
    const auto bias = nr2003::core::binding_exp(multiply(binding_load_float(homes[1]), decay));
    return multiply(response * bias, gain);
}
#if defined(NR2003_SERVER_FOREGROUND)
// Server 0050B600 and 005F57F0.
long double __cdecl evaluate_track_path_response_0050b600(std::uint32_t rows, std::uint32_t station, float speed) {
    return evaluate_response(rows, station, speed);
}
void* __cdecl build_track_reset_axes_005f57f0(void* axis, void* across, const void* basis) {
    __asm__ volatile("" : : "m"(axis), "m"(across), "m"(basis));
    return build_axes(static_cast<void* const volatile*>(_AddressOfReturnAddress()) + 1);
}
}
#else
// Main 0050BAF0.
long double __cdecl evaluate_track_path_response_0050baf0(std::uint32_t rows, std::uint32_t station, float speed) {
    return evaluate_response(rows, station, speed);
}
}

namespace nr2003::core {
// Main 005F5CE0.
void* __cdecl build_track_reset_axes_005f5ce0(void* axis, void* across, const void* basis) {
    __asm__ volatile("" : : "m"(axis), "m"(across), "m"(basis));
    return nr::physics::build_axes(static_cast<void* const volatile*>(_AddressOfReturnAddress()) + 1);
}
}
#endif
