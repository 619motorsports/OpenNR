#include "game_server_track_extended.h"

#include "x87_trig.h"
#include "../physics/track_frame.h"

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64);

#if defined(NR2003_SERVER_FRAME_ANGLES)
namespace nr2003::server {
void __cdecl normalize_track_vector_005f6580(float*);
#else
namespace nr2003::core {
#endif

namespace {
using nr2003::core::binding_atan;
using nr2003::core::binding_load_float;
using nr2003::core::binding_store_float;
using nr2003::core::binding_sincos;
constexpr double vertical_threshold = 0.01;
constexpr float zero = 0.f, one = 1.f, opposite_heading = 0x1.921fb6p+1f;

const volatile float& matrix_word(const void* matrix, unsigned offset) {
    return *reinterpret_cast<const volatile float*>(static_cast<const unsigned char*>(matrix) + offset);
}

volatile std::uint32_t& basis_word(float* words, unsigned index) {
    return reinterpret_cast<volatile std::uint32_t*>(words)[index];
}

long double multiply(long double value, const volatile float& operand) {
    __asm__ volatile("fmuls %1" : "+t"(value) : "m"(operand));
    return value;
}

long double reverse_subtract(long double value, const volatile float& operand) {
    __asm__ volatile("fsubrs %1" : "+t"(value) : "m"(operand));
    return value;
}

long double reciprocal(long double value) {
    __asm__ volatile("fdivrs %1" : "+t"(value) : "m"(one));
    return value;
}
}

// Main 005F5E50..005F5F0D / Server 005F5960..005F5A1D.
__declspec(noinline) float* __cdecl
#if defined(NR2003_SERVER_FRAME_ANGLES)
build_track_normal_basis_005f5960(
#else
build_track_normal_basis_005f5e50(
#endif
    float* output, float* tangent, float* normal) {
    unsigned short status;
    __asm__ volatile("flds %1; fcomps %2; fnstsw %%ax"
        : "=a"(status) : "m"(normal[2]), "m"(zero) : "st");

    // TEST AH,44/JNP takes odd parity. Unordered sets both bits, not one.
    if (((status & 0x4000u) != 0) != ((status & 0x0400u) != 0)) {
        constexpr std::uint32_t one_word = 0x3f800000u;
        basis_word(normal, 2) = 0;
        basis_word(output, 4) = one_word;
        basis_word(output, 0) = one_word;
        basis_word(output, 7) = 0;
        basis_word(output, 6) = 0;
        basis_word(output, 5) = 0;
        basis_word(output, 3) = 0;
        basis_word(output, 2) = 0;
        basis_word(output, 1) = 0;
        basis_word(output, 8) = one_word;
        return output;
    }

    // Solve tangent Z before normalization, with the sign change after division.
    __asm__ volatile(
        "flds (%[t]); fmuls (%[n]); flds 4(%[n]); fmuls 4(%[t]);\n\t"
        "faddp %%st, %%st(1); fdivs 8(%[n]); fchs; fstps 8(%[t])"
        : : [t] "r"(tangent), [n] "r"(normal) : "memory", "st", "st(1)");
#if defined(NR2003_SERVER_FRAME_ANGLES)
    normalize_track_vector_005f6580(tangent);
#else
    nr::physics::normalize_track_vector_005f6a70(tangent);
#endif

    // The second column is normal cross tangent. Keep the products and raw
    // tangent copies in native order when the output overlaps either input.
    std::uint32_t word;
    __asm__ volatile(
        // Cross Z, then cross X.
        "flds (%[n]); fmuls 4(%[t]); flds 4(%[n]); fmuls (%[t]);\n\t"
        "movl (%[t]), %[word]; fsubrp %%st, %%st(1);\n\t"
        "flds 8(%[t]); fmuls 4(%[n]); flds 4(%[t]); fmuls 8(%[n]);\n\t"
        "fsubrp %%st, %%st(1);\n\t"
        // Load the cross Y products before any output store.
        "flds (%[t]); fmuls 8(%[n]); flds 8(%[t]); fmuls (%[n]);\n\t"
        "movl %[word], (%[out]); movl 4(%[t]), %[word]; movl %[word], 12(%[out]);\n\t"
        "movl 8(%[t]), %[word]; fsubrp %%st, %%st(1); fxch %%st(1);\n\t"
        "fstps 4(%[out]); movl %[word], 24(%[out]); fstps 16(%[out]); fstps 28(%[out])"
        : [word] "=&r"(word)
        : [out] "r"(output), [t] "r"(tangent), [n] "r"(normal)
        : "memory", "st", "st(1)", "st(2)", "st(3)");

    basis_word(output, 2) = basis_word(normal, 0);
    basis_word(output, 5) = basis_word(normal, 1);
    basis_word(output, 8) = basis_word(normal, 2);
    return output;
}

__declspec(noinline) void __cdecl
#if defined(NR2003_SERVER_FRAME_ANGLES)
compose_replay_basis_005f6660(
#else
compose_replay_basis_005f6b50(
#endif
    float* output, const float* left, const float* right) {
    // Only an exact input alias selects the temporary; otherwise stores are
    // visible to subsequent components, including for partially overlapping bases.
    float scratch[9];
    float* const target = output == left || output == right ? scratch : output;
    for (unsigned row = 0; row != 9; row += 3) {
        for (unsigned column = 0; column != 3; ++column) {
            const auto third = multiply(binding_load_float(left[row + 2]), right[6 + column]);
            const auto second = multiply(binding_load_float(left[row + 1]), right[3 + column]);
            const auto tail = third + second;
            const auto first = multiply(binding_load_float(left[row]), right[column]);
            binding_store_float(target + row + column, tail + first);
        }
    }
    if (target == scratch) __builtin_memcpy(output, scratch, sizeof(scratch));
}

__declspec(noinline) void __cdecl
#if defined(NR2003_SERVER_FRAME_ANGLES)
build_replay_basis_005f6a30(
#else
build_replay_basis_005f6f20(
#endif
    float* output, float yaw, float pitch, float roll) {
    float cos_yaw, sin_yaw, cos_pitch, sin_pitch, cos_roll, sin_roll;
    binding_sincos(yaw, cos_yaw, sin_yaw);
    binding_sincos(pitch, cos_pitch, sin_pitch);
    binding_sincos(roll, cos_roll, sin_roll);

    binding_store_float(output, multiply(binding_load_float(cos_pitch), cos_yaw));

    const auto sin_roll_pitch = multiply(binding_load_float(sin_roll), sin_pitch);
    const auto yaw_sin_roll_pitch = binding_load_float(cos_yaw) * sin_roll_pitch;
    const auto cos_roll_sin_yaw = multiply(binding_load_float(cos_roll), sin_yaw);
    binding_store_float(output + 1, yaw_sin_roll_pitch - cos_roll_sin_yaw);

    const auto cos_roll_pitch = multiply(binding_load_float(cos_roll), sin_pitch);
    const auto yaw_cos_roll_pitch = binding_load_float(cos_yaw) * cos_roll_pitch;
    const auto sin_roll_sin_yaw = multiply(binding_load_float(sin_roll), sin_yaw);
    binding_store_float(output + 2, yaw_cos_roll_pitch + sin_roll_sin_yaw);

    binding_store_float(output + 3, multiply(binding_load_float(cos_pitch), sin_yaw));

    const auto sin_yaw_sin_roll_pitch = multiply(sin_roll_pitch, sin_yaw);
    const auto cos_roll_cos_yaw = multiply(binding_load_float(cos_roll), cos_yaw);
    binding_store_float(output + 4, sin_yaw_sin_roll_pitch + cos_roll_cos_yaw);

    const auto sin_yaw_cos_roll_pitch = multiply(cos_roll_pitch, sin_yaw);
    const auto sin_roll_cos_yaw = multiply(binding_load_float(sin_roll), cos_yaw);
    binding_store_float(output + 5, sin_yaw_cos_roll_pitch - sin_roll_cos_yaw);

    binding_store_float(output + 6, -binding_load_float(sin_pitch));
    binding_store_float(output + 7, multiply(binding_load_float(sin_roll), cos_pitch));
    binding_store_float(output + 8, multiply(binding_load_float(cos_roll), cos_pitch));
}

// Main 005F74C0 / Server 005F6FD0 use a separate roll formula near vertical.
__declspec(noinline) std::uint32_t __cdecl
#if defined(NR2003_SERVER_FRAME_ANGLES)
extract_track_frame_angles_005f6fd0(
#else
extract_track_frame_angles_005f74c0(
#endif
    void* yaw, void* pitch, void* roll_arg, const void* matrix) {
    void* volatile& roll_slot = roll_arg;
    const auto value = [matrix](unsigned offset) -> const volatile float& { return matrix_word(matrix, offset); };
    const auto yaw_y = binding_load_float(value(0xc));
    const auto yaw_x = binding_load_float(value(0));
    binding_store_float(yaw, binding_atan(yaw_y, yaw_x));

    const auto y = binding_load_float(value(0xc));
    const auto x = binding_load_float(value(0));
    auto radius = __builtin_sqrtl(x * x + y * y);
    binding_store_float(pitch, binding_atan(-binding_load_float(value(0x18)), radius));
    unsigned short status;
    __asm__ volatile("fcoml %2; fnstsw %%ax" : "=a"(status), "+t"(radius) : "m"(vertical_threshold));
    if ((status & 0x500u) == 0x100u) {
        const auto sine = binding_load_float(value(0x14));
        const auto cosine = binding_load_float(value(8));
        const auto roll = reverse_subtract(binding_atan(sine, cosine), matrix_word(yaw, 0));
        auto* const target = roll_slot;
        binding_store_float(target, roll);
        __asm__ volatile("fcomps %2; fnstsw %%ax" : "=a"(status)
            : "t"(binding_load_float(value(0x18))), "m"(zero) : "st");
        if ((status & 0x4100u) == 0) binding_store_float(target, opposite_heading - roll);
        return status & 0x4100u;
    }

    const auto inverse = reciprocal(radius);
    const auto b = -multiply(inverse, value(0xc));
    const auto a = multiply(inverse, value(0));
    const auto s = -(multiply(a, value(0x14)) + multiply(b, value(8)));
    const auto c = multiply(a, value(0x10)) + multiply(b, value(4));
    auto* const roll = roll_slot;
    binding_store_float(roll, binding_atan(s, c));
    return (reinterpret_cast<std::uintptr_t>(pitch) & 0xffff0000u) | status;
}
}

#if !defined(NR2003_SERVER_FRAME_ANGLES)
namespace nr::physics::track_camera {
using nr2003::core::binding_atan;
using nr2003::core::binding_compare_float;
using nr2003::core::binding_load_float;
using nr2003::core::binding_store_float;
using nr2003::core::binding_subtract_float;
using nr2003::core::X87Order;
namespace {
constexpr float radians = 0x1.1df472p-6f;
constexpr float degrees = 0x1.ca5dc2p+5f;
}

// Main 00567D10 / Server 00567820. Compare the upper bound before narrowing.
void clamp_cockpit_angle(volatile float& angle, const volatile float& upper, const volatile float& lower) {
    const long double converted = binding_load_float(angle) * radians;
    float rounded;
    binding_store_float(&rounded, converted);
    const volatile float* selected = &rounded;
    if (binding_compare_float(converted, upper) == X87Order::greater) selected = &upper;
    else if (binding_compare_float(binding_load_float(rounded), lower) == X87Order::less) selected = &lower;
    binding_store_float(const_cast<float*>(&angle), degrees * binding_load_float(*selected));
}

// Main 00567CE0 / Server 005677F0.
void initialize_lens(volatile CameraTriple& lens) {
    const volatile static float units = 33.0f;
    const long double value = radians * binding_load_float(units);
    lens.y = 0;
    lens.z = 0;
    binding_store_float(const_cast<CameraWord*>(&lens.x), value);
}

// The camera defaults at Main 00567E10 / Server 00567920 use two sample points.
void set_sample_pose(CameraPose& pose, float distance, CameraSample sample) {
    sample(pose.xyz, distance, 10.0f);
    binding_store_float(&pose.xyz[2], 5.0f + binding_load_float(pose.xyz[2]));
    float target[3];
    sample(target, 0.0f, 0.0f);
    const auto x = binding_subtract_float(binding_load_float(target[0]), pose.xyz[0]);
    const auto y = binding_subtract_float(binding_load_float(target[1]), pose.xyz[1]);
    const auto z = binding_subtract_float(binding_load_float(target[2]), pose.xyz[2]);
    pose.mode = 0;
    binding_store_float(&pose.yaw, binding_atan(y, x));
    const auto y_squared = y * y;
    const auto x_squared = x * x;
    binding_store_float(&pose.pitch, binding_atan(-z, __builtin_sqrtl(y_squared + x_squared)));
    pose.lens = default_camera_lens;
}

void initialize_markers(CameraMarkerBank (&banks)[3], const volatile float& length,
                        const volatile CameraTriple& base) {
    float spacing = 500.0f;
    if (length < 2001.0f) binding_store_float(&spacing, binding_load_float(length) * 0x1.069068p-2f);
    float position = 0.0f;
    std::int32_t count = 0;
    while (binding_load_float(length) - spacing > position) {
        CameraWord offset;
        binding_store_float(&offset, binding_load_float(spacing) * -0x1.333334p-1f);
        const auto distance = __builtin_bit_cast(CameraWord, position);
        const auto base_z = base.z;
        const auto base_x = base.x;
        const CameraTriple marker_position{base_x, base.y, base_z};
        for (auto& bank : banks) {
            auto& marker = bank.markers[count];
            marker.reserved = 0;
            marker.distance = distance;
            marker.parameter_04 = 0xc1700000;
            marker.parameter_08 = 0x41900000;
            marker.offset = offset;
            marker.parameter_14 = 0x3dcccccd;
            marker.parameter_18 = 0x3e99999a;
            marker.parameter_1c = 0x3d8f5c29;
            marker.position = marker_position;
            marker.lens = default_camera_lens;
            marker.terminator = 0;
        }
        ++count;
        binding_store_float(&position, binding_load_float(position) + spacing);
        if (count == 64) break;
    }
    for (auto& bank : banks) bank.count = count;
}
}
#endif
