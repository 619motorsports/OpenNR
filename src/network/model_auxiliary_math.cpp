#include "../platform/msvc_alias.h"
#include "model_auxiliary_math.h"
#include "menus/audio_tick.h"

#if defined(_WIN32) && (!defined(NR2003_EXTENDED_X87))
#error Auxiliary motion requires the extended x87 rule.
#endif
#pragma STDC FENV_ACCESS ON
NR_ASSERT_X87_80();

namespace nr2003::network {
using auxiliary_fp::read_float;
using auxiliary_fp::store_float;
using auxiliary_fp::field;
using auxiliary_fp::multiply_float;
using auxiliary_fp::add_float;

// Main 005F5F10 / Server 005F5A20 rebuild the velocity and angular vectors.
void __cdecl rebuild_auxiliary_motion_005f5f10(void* object) {
    auto* const bytes = static_cast<std::uint8_t*>(object);
    const auto speed = read_float(bytes, 0x178);
    for (unsigned offset = 0; offset != 12; offset += 4) {
        store_float(bytes, 0x130 + offset, multiply_float(speed, bytes, 0x0c + offset));
    }
    float angular[3];
    for (unsigned offset = 0; offset != 12; offset += 4) {
        const auto scale = read_float(bytes, 0x17c + offset);
        store_float(angular, offset, multiply_float(scale, bytes, 0x8c + offset));
    }
    menus::transform_audio_voice_vector_005f6d20(reinterpret_cast<float*>(bytes + 0x148),
        reinterpret_cast<float*>(bytes + 0x58), angular);
}

// NR2003.exe 005F6070, 71 bytes. The copy must retain forward overlap.
void __cdecl copy_auxiliary_frame_005f6070(void* destination, const void* source) {
    auto* output = static_cast<volatile std::uint32_t*>(destination);
    auto* input = static_cast<const volatile std::uint32_t*>(source);
    for (unsigned i = 0; i < 38; ++i) output[i] = input[i];
    rebuild_auxiliary_motion_005f5f10(const_cast<std::uint32_t*>(output));
    for (unsigned i = 0x58; i < 0x5e; ++i) output[i] = 0;
}

// Main 005F7150 / Server 005F6C60 use two argument slots for scratch.
__declspec(noinline) void __cdecl auxiliary_quaternion_delta_005f7150(
    void* output_arg, const void* quaternion_arg, const void* angular_arg) {
    void* const volatile& result = output_arg;
    const void* volatile& cross_slot = quaternion_arg;
    auto* const output = result;
    auto* const quaternion = cross_slot;
    auto* const angular = static_cast<const void* volatile&>(angular_arg);

    const auto q = [quaternion](unsigned offset) { return read_float(quaternion, offset); };
    const auto a = [angular](unsigned offset) { return read_float(angular, offset); };
    const auto y_term = multiply_float(q(4), angular, 4);
    const auto x_term = multiply_float(q(0), angular, 0);
    const auto xy = y_term + x_term;
    const auto z_term = multiply_float(a(8), quaternion, 8);
    store_float(&angular_arg, 0, -(xy + z_term));

    float cross[3];
    const auto z_first = multiply_float(q(0), angular, 4);
    store_float(cross, 8, z_first - multiply_float(q(4), angular, 0));
    const auto x_first = multiply_float(q(4), angular, 8);
    store_float(cross, 0, x_first - multiply_float(q(8), angular, 4));
    const auto y_first = multiply_float(a(0), quaternion, 8);
    store_float(cross, 4, y_first - multiply_float(a(8), quaternion, 0));

    const auto w = q(12);
    store_float(output, 0, multiply_float(w, angular, 0));
    store_float(output, 4, multiply_float(w, angular, 4));
    const auto last = multiply_float(w, angular, 8);
    cross_slot = cross;
    store_float(output, 8, last);

    auto* const destination = result;
    auto* const left = result;
    auto* const right = cross_slot;
    const auto x = add_float(read_float(left, 0), right, 0);
    const auto y = add_float(read_float(left, 4), right, 4);
    const auto z = add_float(read_float(left, 8), right, 8);
    store_float(destination, 0, x);
    store_float(destination, 4, y);
    store_float(destination, 8, z);
    field<std::uint32_t>(output, 12)->value = field<std::uint32_t>(&angular_arg)->value;
}

// Main 005F6FF0 / Server 005F6B00 keep the reciprocal extended through all four stores.
void __cdecl normalize_auxiliary_quaternion_005f6ff0(void* quaternion) {
    const auto w = read_float(quaternion, 12);
    const auto z = read_float(quaternion, 8);
    const auto y = read_float(quaternion, 4);
    const auto x = read_float(quaternion);
    const auto length = __builtin_sqrtl(((x * x + y * y) + z * z) + w * w);
    const auto reciprocal = 1.0L / length;
    for (unsigned offset = 0; offset != 16; offset += 4) {
        store_float(quaternion, offset, multiply_float(reciprocal, quaternion, offset));
    }
}
}
