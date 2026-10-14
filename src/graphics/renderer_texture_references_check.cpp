#include "renderer_texture_callers.h"

#include <cassert>

namespace nr2003::menus {

void check_renderer_texture_references() {
    RendererCloneHeader object{nullptr, 2, nullptr};
    retain_graphics_object_005d3e50(&object);
    assert(object.references == 3);
    assert(!release_graphics_object_005d3e60(&object));
    assert(object.references == 2);
    assert(!release_graphics_object_005d3e60(&object));
    assert(object.references == 1);

    retain_graphics_object_005d3e80(&object);
    assert(object.references == 2);
    assert(!release_graphics_object_005d3e90(&object));
    assert(object.references == 1);
    assert(object.table == nullptr);
    assert(object.name == nullptr);

    object.references = 0xffffffff;
    retain_graphics_object_005d3e50(&object);
    assert(object.references == 0);
    object.references = 0xffffffff;
    retain_graphics_object_005d3e80(&object);
    assert(object.references == 0);
}

}
