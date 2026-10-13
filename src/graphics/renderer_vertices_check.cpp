#include "renderer_vertices.h"

#include <cassert>
#include <cstring>

namespace nr2003::menus {

void check_renderer_vertices_access() {
    assert(std::strcmp(vertex_list_name_005e3da0(nullptr), "VertexListDescriptor") == 0);
    assert(std::strcmp(plain_vertices_name_005e3e10(nullptr), "PlainVertexListDescriptor") == 0);
    assert(vertex_list_count_005e3d90(nullptr) == 0);
    assert(copy_vertex_list_coordinates_005e3d70(nullptr, nullptr, nullptr) == nullptr);

    double x[] = {1.5, 2.5};
    double y[] = {-3.0, 4.0};
    double z[] = {5.0, 6.0};
    RendererPlainVertices object{};
    object.count = 2;
    object.x = x;
    object.y = y;
    object.z = z;
    float output[3]{};
    plain_vertices_coordinates_005dad30(&object, nullptr, 1, output);
    assert(output[0] == 2.5f && output[1] == 4.0f && output[2] == 6.0f);
    assert(plain_vertices_count_005dad20(&object) == 2);
    vertex_list_coordinates_005e3d80(nullptr, nullptr, 0, output);
    assert(output[0] == 2.5f && output[1] == 4.0f && output[2] == 6.0f);

    float zero[3]{};
    normalize_vertex_normal_005f6a70(zero);
    assert(zero[0] == 1.0f && zero[1] == 0.0f && zero[2] == 0.0f);
    float normal[3] = {3.0f, 4.0f, 0.0f};
    normalize_vertex_normal_005f6a70(normal);
    assert(normal[0] > 0.5999f && normal[0] < 0.6001f);
    assert(normal[1] > 0.7999f && normal[1] < 0.8001f);
    assert(normal[2] == 0.0f);
}

}
