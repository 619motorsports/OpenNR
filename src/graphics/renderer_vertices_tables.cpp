#include "renderer_vertices.h"

namespace nr2003::menus {

// Original table order. See docs/graphics.md.
void* vertex_list_table_006f86ec[9] = {
    reinterpret_cast<void*>(archive_vertex_list_005e0be0),
    reinterpret_cast<void*>(vertex_list_name_005e3da0),
    reinterpret_cast<void*>(destroy_vertex_list_005e3db0),
    reinterpret_cast<void*>(describe_renderer_object_005d8cc0),
    reinterpret_cast<void*>(query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(copy_vertex_list_coordinates_005e3d70),
    reinterpret_cast<void*>(vertex_list_coordinates_005e3d80),
    reinterpret_cast<void*>(vertex_list_count_005e3d90)
};
void* vertex_channels_table_006f8710[1] = {
    reinterpret_cast<void*>(destroy_vertex_channels_005e3de0)
};
void* plain_channels_table_006f8714[1] = {
    reinterpret_cast<void*>(destroy_plain_channels_005e4a10)
};
void* plain_vertices_table_006f8718[9] = {
    reinterpret_cast<void*>(archive_plain_vertices_005e11f0),
    reinterpret_cast<void*>(plain_vertices_name_005e3e10),
    reinterpret_cast<void*>(destroy_plain_vertices_005e3e20),
    reinterpret_cast<void*>(describe_plain_vertices_005dafa0),
    reinterpret_cast<void*>(query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(copy_plain_vertices_graph_005dafe0),
    reinterpret_cast<void*>(build_plain_vertices_005dac80),
    reinterpret_cast<void*>(plain_vertices_coordinates_005dad30),
    reinterpret_cast<void*>(plain_vertices_count_005dad20)
};
void* plain_vertex_visitor_table_006f873c[1] = {
    reinterpret_cast<void*>(collect_plain_vertices_005dab40)
};

static_assert(sizeof(vertex_list_table_006f86ec) == 36);
static_assert(sizeof(vertex_channels_table_006f8710) == 4);
static_assert(sizeof(plain_channels_table_006f8714) == 4);
static_assert(sizeof(plain_vertices_table_006f8718) == 36);
static_assert(sizeof(plain_vertex_visitor_table_006f873c) == 4);

}
