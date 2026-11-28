#include "renderer_texture_cache_startup.h"

namespace nr2003::menus {

static_assert(offsetof(ResourceTree, sentinel) == 4);
static_assert(offsetof(ResourceNodeBase, parent) == 4);
static_assert(offsetof(ResourceNodeBase, left) == 8);
static_assert(offsetof(ResourceNodeBase, right) == 12);

}
