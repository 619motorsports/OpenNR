#include "renderer_clone_methods.h"

namespace nr2003::menus {

// Original table order. See docs/graphics.md.
void* renderer_object_table_006f85f4[6] = {
    reinterpret_cast<void*>(archive_renderer_object_005e0300),
    reinterpret_cast<void*>(renderer_object_name_005e3af0),
    reinterpret_cast<void*>(destroy_renderer_object_005e3b00),
    reinterpret_cast<void*>(describe_renderer_object_005d8cc0),
    reinterpret_cast<void*>(query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(pure_call_006c4ac0)
};
void* renderer_node_base_table_006f8824[7] = {
    reinterpret_cast<void*>(archive_renderer_node_base_005e25f0),
    reinterpret_cast<void*>(renderer_node_base_name_005e41e0),
    reinterpret_cast<void*>(destroy_renderer_node_base_005e41f0),
    reinterpret_cast<void*>(describe_renderer_object_005d8cc0),
    reinterpret_cast<void*>(query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(renderer_node_base_visit_005e41d0)
};
void* renderer_node_table_006f8878[7] = {
    reinterpret_cast<void*>(archive_renderer_node_005e27a0),
    reinterpret_cast<void*>(renderer_node_name_005e42a0),
    reinterpret_cast<void*>(destroy_renderer_node_005e42b0),
    reinterpret_cast<void*>(describe_renderer_node_005de790),
    reinterpret_cast<void*>(query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(copy_renderer_node_graph_005de7d0),
    reinterpret_cast<void*>(visit_renderer_node_005de650)
};
void* renderer_clone_table_006f88b0[6] = {
    reinterpret_cast<void*>(archive_renderer_clone_005e2960),
    reinterpret_cast<void*>(renderer_clone_name_005e4320),
    reinterpret_cast<void*>(destroy_renderer_clone_005e4330),
    reinterpret_cast<void*>(describe_renderer_clone_005de9d0),
    reinterpret_cast<void*>(query_renderer_clone_005dea20),
    reinterpret_cast<void*>(copy_renderer_clone_graph_005dea70)
};

static_assert(sizeof(renderer_object_table_006f85f4) == 24);
static_assert(sizeof(renderer_node_base_table_006f8824) == 28);
static_assert(sizeof(renderer_node_table_006f8878) == 28);
static_assert(sizeof(renderer_clone_table_006f88b0) == 24);

}
