#include "renderer_texture_cache_startup.h"

namespace nr2003::menus {

// The original five-word tree and guard bytes occupy zero-filled PE storage.
ResourceTree texture_cache_state_00f6e468{};
std::uint8_t texture_cache_dispose_guard_00f6e47c = 0;
std::uint8_t texture_image_cache_guard_00fae600 = 0;

static_assert(offsetof(ResourceTree, sentinel) == 4);
static_assert(offsetof(ResourceNodeBase, parent) == 4);
static_assert(offsetof(ResourceNodeBase, left) == 8);
static_assert(offsetof(ResourceNodeBase, right) == 12);

}
