#include "renderer_triangles.h"

#include <cassert>
#include <cstring>

namespace nr2003::menus {

void check_renderer_triangle_branches() {
    assert(std::strcmp(triangle_strip_name_005e4220(nullptr), "TriStripDescriptor") == 0);
    assert(std::strcmp(triangle_fan_name_005e4260(nullptr), "TriFanDescriptor") == 0);

    RendererCloneNode node{};
    const std::int32_t empty_counts[] = {-1, 0, 1, 2};
    for (auto count : empty_counts) {
        node.count = static_cast<std::uint32_t>(count);
        visit_triangle_strip_005de2e0(&node, nullptr, nullptr);
        visit_triangle_fan_005de4b0(&node, nullptr, nullptr);
    }

    std::uint32_t duplicate_indices[][3] = {{1, 1, 2}, {1, 2, 1}, {1, 2, 2}};
    node.count = 3;
    for (auto& indices : duplicate_indices) {
        node.coordinates = indices;
        visit_triangle_strip_005de2e0(&node, nullptr, nullptr);
    }
    std::uint32_t repeated_indices[] = {7, 7, 7, 7};
    node.count = 4;
    node.coordinates = repeated_indices;
    visit_triangle_strip_005de2e0(&node, nullptr, nullptr);
}

}
