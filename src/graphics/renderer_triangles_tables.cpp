#include "renderer_triangles.h"

namespace nr2003::menus {

// Original table order. See docs/graphics.md.
void* triangle_strip_table_006f8840[7] = {
    reinterpret_cast<void*>(archive_triangle_strip_005e2660),
    reinterpret_cast<void*>(triangle_strip_name_005e4220),
    reinterpret_cast<void*>(destroy_triangle_strip_005e4230),
    reinterpret_cast<void*>(describe_triangle_strip_005de3d0),
    reinterpret_cast<void*>(query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(copy_triangle_strip_graph_005de410),
    reinterpret_cast<void*>(visit_triangle_strip_005de2e0)
};
void* triangle_fan_table_006f885c[7] = {
    reinterpret_cast<void*>(archive_triangle_fan_005e2700),
    reinterpret_cast<void*>(triangle_fan_name_005e4260),
    reinterpret_cast<void*>(destroy_triangle_fan_005e4270),
    reinterpret_cast<void*>(describe_triangle_fan_005de570),
    reinterpret_cast<void*>(query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(copy_triangle_fan_graph_005de5b0),
    reinterpret_cast<void*>(visit_triangle_fan_005de4b0)
};

static_assert(sizeof(triangle_strip_table_006f8840) == 28);
static_assert(sizeof(triangle_fan_table_006f885c) == 28);

}
