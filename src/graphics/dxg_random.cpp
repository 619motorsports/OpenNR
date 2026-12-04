#include "../core/random_sampling.h"

namespace nr::graphics {
namespace renderer_random = nr2003::core::random_sampling;
namespace {
// rend_dxg.dll 100C5908..100C590F: two loader-zero streams.
renderer_random::Seeds dxg_random_seeds_100c5908;
}

// rend_dxg.dll 10061AA0
void __cdecl seed_dxg_random_10061aa0(std::int32_t seed, std::uint32_t stream) {
    renderer_random::seed(dxg_random_seeds_100c5908, seed, stream);
}

// rend_dxg.dll 10061AC0
std::int32_t __cdecl next_dxg_random_10061ac0(std::uint32_t stream) {
    return static_cast<std::int32_t>(renderer_random::next(dxg_random_seeds_100c5908, stream));
}

// rend_dxg.dll 10061B00
double __cdecl uniform_dxg_random_10061b00(std::uint32_t stream) {
    return renderer_random::uniform(dxg_random_seeds_100c5908, stream);
}

// rend_dxg.dll 10061B30: return the extended result in ST(0).
long double __cdecl normal_dxg_random_10061b30(std::uint32_t stream) {
    return renderer_random::normal(dxg_random_seeds_100c5908, stream);
}
} // namespace nr::graphics
