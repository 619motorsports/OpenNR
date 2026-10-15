#include "renderer_texture_callers.h"
#include "../core/car_resources.h"

#include <cassert>

namespace nr2003::menus {

void check_renderer_texture_references() {
    struct GuardedResource {
        std::uint32_t before;
        core::ReferenceResource resource;
        void* name;
        std::uint32_t after;
    } guarded{0x13579bdf, {nullptr, 2}, nullptr, 0x2468ace0};
    auto& object = guarded.resource;
    retain_graphics_object_005d3e50(&object);
    assert(object.references == 3);
    assert(!core::release_resource_005d3e60(&object));
    assert(object.references == 2);
    assert(!core::release_resource_005d3e60(&object));
    assert(object.references == 1);

    retain_graphics_object_005d3e80(&object);
    assert(object.references == 2);
    assert(!core::release_resource_005d3e90(&object));
    assert(object.references == 1);
    assert(object.table == nullptr);
    assert(guarded.name == nullptr);

    object.references = -1;
    retain_graphics_object_005d3e50(&object);
    assert(object.references == 0);
    object.references = -1;
    retain_graphics_object_005d3e80(&object);
    assert(object.references == 0);

    object.references = static_cast<std::int32_t>(0x80000000u);
    assert(!core::release_resource_005d3e60(&object));
    assert(object.references == 0x7fffffff);
    object.references = static_cast<std::int32_t>(0x80000000u);
    assert(!core::release_resource_005d3e90(&object));
    assert(object.references == 0x7fffffff);
    assert(object.table == nullptr && guarded.name == nullptr);
    assert(guarded.before == 0x13579bdf && guarded.after == 0x2468ace0);
}

}
