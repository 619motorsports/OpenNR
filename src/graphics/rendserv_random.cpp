#include "../core/random_sampling.h"

namespace nr::graphics {
namespace renderer_random = nr2003::core::random_sampling;
namespace {
// rendserv.dll 10042DDC..10042DE3. The two streams start at zero.
renderer_random::Seeds seeds;
}

// rendserv.dll 10029000..1002901F.
void __cdecl rendserv_seed_10029000(std::int32_t seed, std::uint32_t index) {
    renderer_random::seed(seeds, seed, index);
}

// rendserv.dll 10029020..10029058.
std::int32_t __cdecl rendserv_random_int_10029020(std::uint32_t index) {
    return static_cast<std::int32_t>(renderer_random::next(seeds, index));
}

// rendserv.dll 10029060..10029082. Return the odd fraction in ST0.
double __cdecl rendserv_random_uniform_10029060(std::uint32_t index) {
    return renderer_random::uniform(seeds, index);
}

// rendserv.dll 10029090. The returned sample stays in ST0.
long double __cdecl rendserv_random_normal_10029090(std::uint32_t index) {
    return renderer_random::normal(seeds, index);
}
} // namespace nr::graphics
