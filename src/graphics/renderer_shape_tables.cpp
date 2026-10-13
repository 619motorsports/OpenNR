#include "renderer_shape.h"

namespace nr2003::menus {

// Original table order. See docs/graphics.md.
void* child_node_table_006f860c[6] = {
    reinterpret_cast<void*>(archive_child_node_005e0360),
    reinterpret_cast<void*>(child_node_name_005e3b30),
    reinterpret_cast<void*>(destroy_child_node_005e3b40),
    reinterpret_cast<void*>(describe_renderer_object_005d8cc0),
    reinterpret_cast<void*>(query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(pure_call_006c4ac0)
};
void* shape_descriptor_table_006f8900[6] = {
    reinterpret_cast<void*>(archive_shape_descriptor_005e2fb0),
    reinterpret_cast<void*>(shape_descriptor_name_005e43e0),
    reinterpret_cast<void*>(destroy_shape_descriptor_005e43f0),
    reinterpret_cast<void*>(describe_shape_descriptor_005df630),
    reinterpret_cast<void*>(query_shape_descriptor_005df670),
    reinterpret_cast<void*>(copy_shape_descriptor_graph_005df6b0)
};

static_assert(sizeof(child_node_table_006f860c) == 24);
static_assert(sizeof(shape_descriptor_table_006f8900) == 24);

}
