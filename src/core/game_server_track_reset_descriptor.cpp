#include "game_server_track_reset_startup.h"
#include "x87_trig.h"

#pragma STDC FENV_ACCESS ON

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern const double track_constant_006e8808;
#else
namespace nr2003::core {
#endif
namespace {

struct Descriptor {
    float encode, limit, inverse_limit, decode;
    std::uint32_t minimum, maximum;
};
static_assert(sizeof(Descriptor) == 0x18);

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto acos_entry = &crt_x87_acos_006c6dc0;
constexpr float track_half_006e944c = 0.5F;
#else
constexpr auto acos_entry = &crt_x87_acos_006c72b0;
#endif

// ABI: MSVC _CIacos CRT intrinsic takes its input argument in x87 ST(0) and returns in ST(0);
// no C++ calling convention passes arguments in ST(0), so this minimal call wrapper must remain.
long double track_acos(long double angle) {
    __asm__ volatile("call %P[entry]" : "+t"(angle)
        : [entry] "i"(acos_entry) : "eax", "ecx", "edx", "cc", "memory");
    return angle;
}

}

// Main 005BEA40 / Server 005BE550 use their own CRT arccosine.
#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl initialize_track_reset_descriptor_005be550(void* output, float scale, float span,
#else
void __cdecl initialize_track_reset_descriptor_005bea40(void* output, float scale, float span,
#endif
    std::uint32_t bits, std::uint32_t sign) {
    auto& descriptor = *static_cast<volatile Descriptor*>(output);
#if defined(NR2003_SERVER_FOREGROUND)
    const auto one = static_cast<const volatile double&>(track_constant_006e8808);
#else
    const auto one = *reinterpret_cast<const volatile double*>(nr::physics::track_constant_006e9808);
#endif
    const auto angle = track_acos(one / __builtin_sqrtl(static_cast<long double>(scale)));
    const auto tangent = core::binding_tan(angle);
    const auto signed_range = static_cast<std::uint8_t>(sign) != 0;
    const auto maximum = (std::uint32_t{1} << ((bits - signed_range) & 31)) - 1;
    descriptor.maximum = maximum;

    const auto encode = tangent / static_cast<long double>(span);
    descriptor.minimum = signed_range ? 0u - maximum : 0u;
    descriptor.encode = static_cast<float>(encode);
    const auto count = static_cast<long double>(static_cast<std::int32_t>(maximum));
#if defined(NR2003_SERVER_FOREGROUND)
    const auto half = track_half_006e944c;
#else
    const auto half = static_cast<const volatile float&>(nr::physics::track_half_006ea44c);
#endif
    descriptor.limit = static_cast<float>((half + count) / angle);
    descriptor.inverse_limit = static_cast<float>(angle / count);
    descriptor.decode = static_cast<float>(span / tangent);
}
}
