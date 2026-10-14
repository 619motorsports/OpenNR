#include "ogl_renderer_module.h"

#include <cassert>

namespace nr::graphics {

void check_ogl_renderer_module_primitives() {
    const auto first = ogl_random_seeds_1017a970[0];
    const auto second = ogl_random_seeds_1017a970[1];
    rndSeed(-1, 0);
    assert(ogl_random_seeds_1017a970[0] == 0xFFFFFFFF && ogl_random_seeds_1017a970[1] == second);
    rndSeed(42, 1);
    assert(ogl_random_seeds_1017a970[1] == 42 && ogl_random_seeds_1017a970[0] == 0xFFFFFFFF);
    rndSeed(7, 2);
    assert(ogl_random_seeds_1017a970[0] == 7 && ogl_random_seeds_1017a970[1] == 42);
    rndSeed(8, 0xFFFFFFFFu);
    assert(ogl_random_seeds_1017a970[0] == 8 && ogl_random_seeds_1017a970[1] == 42);
    ogl_random_seeds_1017a970[0] = first;
    ogl_random_seeds_1017a970[1] = second;
    std::uint8_t guarded[27];
    std::memset(guarded, 0xA5, sizeof(guarded));
    initialize_ogl_pool_state_10015920(reinterpret_cast<OglPoolInitialState*>(guarded + 1));
    assert(guarded[0] == 0xA5 && guarded[26] == 0xA5);
    for (int i = 1; i <= 25; ++i) assert(guarded[i] == 0);
    assert(release_ogl_object_100060a0(nullptr));
    struct ReferencePrefix { void** table; std::uint32_t references; } prefix{nullptr, 2};
    assert(!release_ogl_object_100060a0(&prefix) && prefix.references == 1);
    prefix.references = 0x80000000;
    assert(!release_ogl_object_100060a0(&prefix) && prefix.references == 0x7FFFFFFF);
}

}
