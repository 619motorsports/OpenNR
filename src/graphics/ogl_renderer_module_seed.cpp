#include "ogl_renderer_module.h"

// rend_ogl.dll 100593E0..100593FF; actual rndSeed export, not an RTS import.
void __cdecl rndSeed(int seed, unsigned int index) {
    nr::graphics::ogl_random_seeds_1017a970[index < 2 ? index : 0] = static_cast<std::uint32_t>(seed);
}
