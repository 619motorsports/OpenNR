#include "../platform/msvc_alias.h"
#include "game_server_track_reset_startup.h"
#include "x87_trig.h"

#include <cmath>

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
NR_ASSERT_LAYOUT_32((sizeof(Descriptor) == 0x18), "");

#if defined(NR2003_SERVER_FOREGROUND)
constexpr float track_half_006e944c = 0.5F;
#endif

long double track_acos(long double value) {
    return static_cast<long double>(std::acos(static_cast<double>(value)));
}

} // namespace

// Main 005BEA40 / Server 005BE550.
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
    const auto angle = track_acos(one / static_cast<long double>(std::sqrt(static_cast<double>(scale))));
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

} // namespace
