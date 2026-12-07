#include "../platform/msvc_alias.h"
#include "game_server_frame_decode.h"
#include "short_model_decode.h"
#include "x87_trig.h"
#include <atomic>

#if defined(_WIN32) && (!defined(NR2003_EXTENDED_X87))
#error The frame quaternion writer requires the extended x87 rule.
#endif
#pragma STDC FENV_ACCESS ON
NR_ASSERT_X87_80();

namespace nr2003::core {
namespace {
template<class T>
struct [[gnu::packed, gnu::may_alias]] Word { T value; };

template<class T>
volatile Word<T>* word(std::uintptr_t base, unsigned offset = 0) {
    return reinterpret_cast<volatile Word<T>*>(base + offset);
}

// 005F6E40 / Server 005F6950 keep four products in extended precision.
void* write_matrix(void* const volatile& output, const void* volatile& input) {
    const auto source = reinterpret_cast<std::uintptr_t>(input);
    const auto read = [source](unsigned offset) -> long double { return word<float>(source, offset)->value; };
    const auto w = read(12);
    const auto twice_w = w + w;
    const auto wx = twice_w * read(0);
    const auto wy = twice_w * read(4);
    const auto wz = twice_w * read(8);
    auto* const ww = word<float>(reinterpret_cast<std::uintptr_t>(&input));
    ww->value = static_cast<float>(twice_w * read(12));

    const auto x = read(0);
    const auto twice_x = x + x;
    const volatile float xy = static_cast<float>(twice_x * read(4));
    const volatile float xz = static_cast<float>(twice_x * read(8));
    const auto y = read(4);
    const auto twice_y = y + y;
    const volatile float yz = static_cast<float>(twice_y * read(8));
    const volatile float yy = static_cast<float>(twice_y * read(4));
    const auto z = read(8);
    const auto zz_once = z * z;
    const volatile float zz = static_cast<float>(zz_once + zz_once);
    const auto xx = twice_x * read(0);

    auto* const matrix = output;
    const auto target = reinterpret_cast<std::uintptr_t>(matrix);
    word<float>(target, 0x00)->value = static_cast<float>(xx + ww->value - 1.0L);
    word<float>(target, 0x04)->value = static_cast<float>(xy - wz);
    word<float>(target, 0x08)->value = static_cast<float>(xz + wy);
    word<float>(target, 0x0c)->value = static_cast<float>(xy + wz);
    word<float>(target, 0x10)->value = static_cast<float>(static_cast<long double>(yy) + ww->value - 1.0L);
    word<float>(target, 0x14)->value = static_cast<float>(yz - wx);
    word<float>(target, 0x18)->value = static_cast<float>(xz - wy);
    word<float>(target, 0x1c)->value = static_cast<float>(yz + wx);
    word<float>(target, 0x20)->value = static_cast<float>(static_cast<long double>(zz) + ww->value - 1.0L);
    return matrix;
}
}

// 005F5A60 / Server 005F5570 pass the same argument slots to the matrix writer.
__declspec(noinline) void* __cdecl write_track_quaternion_005f5a60(void* output_arg, const void* input_arg) {
    void* volatile& output = output_arg;
    const void* volatile& input = input_arg;
    const auto source = reinterpret_cast<std::uintptr_t>(input);
    const auto target = reinterpret_cast<std::uintptr_t>(output) + 0x58;
    input = reinterpret_cast<const void*>(source);
    const auto first = word<std::uint32_t>(source)->value;
    output = reinterpret_cast<void*>(target);
    word<std::uint32_t>(target, 0x24)->value = first;
    for (unsigned offset = 4; offset != 16; offset += 4) {
        word<std::uint32_t>(target, 0x24 + offset)->value = word<std::uint32_t>(source, offset)->value;
    }
    return write_matrix(output, input);
}

// Main 005F5A90 / Server 005F55A0 reread the frame after building the quaternion.
__declspec(noinline) std::uint32_t __cdecl write_track_angles_005f5a90(
    void*, std::uint32_t, std::uint32_t, std::uint32_t) {
    const auto* const homes = reinterpret_cast<const volatile std::uint32_t*>(
        static_cast<const unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto roll = homes[3];
    const auto yaw = homes[1];
    const auto pitch = homes[2];
    std::uint32_t quaternion[4];
    build_track_quaternion_005f7200(quaternion, yaw, pitch, roll);
    return reinterpret_cast<std::uintptr_t>(
        write_track_quaternion_005f5a60(reinterpret_cast<void*>(homes[0]), quaternion));
}

__declspec(noinline) void* __cdecl write_track_quaternion_matrix_005f6e40(void* output, const void* input) {
    return write_matrix(output, input);
}

// Main 005F59F0 / Server 005F5500 rotate the planar pair after copying it.
__declspec(noinline) void* __cdecl write_track_velocity_005f59f0(void* output, const void* input) {
    auto* words = static_cast<volatile std::uint32_t*>(output);
    const auto* source = static_cast<const volatile std::uint32_t*>(input);
    words[3] = source[0];
    words[4] = source[1];
    words[5] = source[2];

    auto* values = static_cast<float*>(output);
    long double lateral = values[4];
    lateral *= values[14];
    long double forward = values[13];
    forward *= values[3];
    auto* bytes = static_cast<unsigned char*>(output);
    binding_store_float(bytes + 0x44, lateral + forward);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    lateral = values[4];
    lateral *= values[13];
    forward = values[14];
    forward *= values[3];
    binding_store_float(bytes + 0x48, lateral - forward);
    return output;
}

// Main 005F5AC0 / Server 005F55D0 reload the second vector after the first write.
__declspec(noinline) std::uint32_t __cdecl set_track_velocity_005f5ac0(std::uint32_t, const void*, const void*) {
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(
        static_cast<const unsigned char*>(__builtin_frame_address(0)) + 8);
    const Word first = homes[1];
    const Word output = homes[0];
    write_track_velocity_005f59f0(reinterpret_cast<void*>(output), reinterpret_cast<const void*>(first));
    const Word second = homes[2];
    const Word x = *reinterpret_cast<const volatile Word*>(second);
    *reinterpret_cast<volatile Word*>(output + 0x8cu) = x;
    const Word y = *reinterpret_cast<const volatile Word*>(second + 4u);
    *reinterpret_cast<volatile Word*>(output + 0x90u) = y;
    const Word z = *reinterpret_cast<const volatile Word*>(second + 8u);
    *reinterpret_cast<volatile Word*>(output + 0x94u) = z;
    return z;
}
}
