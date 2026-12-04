#include "random_sampling.h"
#include "random.h"

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
}

namespace nr2003::core {
namespace {
const std::uint64_t uniform_scale_006f7b68 = 0x3e00000000000000ull;

// server.exe 00F6DB54..00F6DB5B.
random_sampling::Seeds& seeds() {
    return *reinterpret_cast<random_sampling::Seeds*>(server::server_zero_state_00760000 + (0xf6db54 - 0x760000));
}
}

// server.exe rndSeed, ordinal 262 at 005F5160.
void __cdecl seed_server_random_005f5160(std::int32_t seed, std::uint32_t index) {
    random_sampling::seed(seeds(), seed, index);
}

// server.exe rndInt, ordinal 260 at 005F5180.
std::int32_t __cdecl server_random_integer_005f5180(std::uint32_t index) {
    return static_cast<std::int32_t>(random_sampling::next(seeds(), index));
}

// server.exe rndUniform, ordinal 263 at 005F51C0.
double __cdecl server_random_uniform_005f51c0(std::uint32_t index) {
    const auto value = static_cast<std::int32_t>((server_random_integer_005f5180(index) & 0x7ffffffe) | 1);
    return static_cast<double>(value) * __builtin_bit_cast(double, uniform_scale_006f7b68);
}

// server.exe rndNormal, ordinal 261 at 005F51F0.
long double __cdecl server_random_normal_005f51f0(std::uint32_t index) {
    return random_sampling::normal(seeds(), index);
}

} // namespace nr2003::core
