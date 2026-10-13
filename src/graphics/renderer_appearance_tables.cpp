#include "renderer_appearance.h"

namespace nr2003::menus {

// Original table order. See docs/graphics.md.
void* appearance_table_006f88e8[6] = {
    reinterpret_cast<void*>(archive_appearance_005e2df0),
    reinterpret_cast<void*>(appearance_name_005e43a0),
    reinterpret_cast<void*>(destroy_appearance_005e43b0),
    reinterpret_cast<void*>(describe_appearance_005df260),
    reinterpret_cast<void*>(query_appearance_005df4a0),
    reinterpret_cast<void*>(copy_appearance_graph_005df530)
};

static_assert(sizeof(appearance_table_006f88e8) == 24);

}
