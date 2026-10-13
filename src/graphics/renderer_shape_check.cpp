#include "renderer_shape.h"

#include <cassert>
#include <cstring>

namespace nr2003::menus {

void check_renderer_shape_names() {
    assert(std::strcmp(child_node_name_005e3b30(nullptr), "ChildNodeDescriptor") == 0);
    assert(std::strcmp(shape_descriptor_name_005e43e0(nullptr), "ShapeDescriptor") == 0);
}

}
