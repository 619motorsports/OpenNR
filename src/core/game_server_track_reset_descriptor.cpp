#include "game_server_track_reset_startup.h"
#include "x87_trig.h"

#pragma STDC FENV_ACCESS ON

namespace nr2003::core {
namespace {

struct Descriptor {
    float encode, limit, inverse_limit, decode;
    std::uint32_t minimum, maximum;
};
static_assert(sizeof(Descriptor) == 0x18);

// The CRT entry takes and returns its value in ST0.
long double track_acos(long double angle) {
    __asm__ volatile("call %P[entry]" : "+t"(angle)
        : [entry] "i"(&crt_x87_acos_006c72b0) : "eax", "ecx", "edx", "cc", "memory");
    return angle;
}

}

// Main 005BEA40.
void __cdecl initialize_track_reset_descriptor_005bea40(void* output, float scale, float span,
    std::uint32_t bits, std::uint32_t sign) {
    auto& descriptor = *static_cast<volatile Descriptor*>(output);
    const auto one = *reinterpret_cast<const volatile double*>(nr::physics::track_constant_006e9808);
    const auto angle = track_acos(one / __builtin_sqrtl(static_cast<long double>(scale)));
    const auto tangent = binding_tan(angle);
    const auto signed_range = static_cast<std::uint8_t>(sign) != 0;
    const auto maximum = (std::uint32_t{1} << ((bits - signed_range) & 31)) - 1;
    descriptor.maximum = maximum;

    const auto encode = tangent / static_cast<long double>(span);
    descriptor.minimum = signed_range ? 0u - maximum : 0u;
    descriptor.encode = static_cast<float>(encode);
    const auto count = static_cast<long double>(static_cast<std::int32_t>(maximum));
    const auto half = static_cast<const volatile float&>(nr::physics::track_half_006ea44c);
    descriptor.limit = static_cast<float>((half + count) / angle);
    descriptor.inverse_limit = static_cast<float>(angle / count);
    descriptor.decode = static_cast<float>(span / tangent);
}
}
