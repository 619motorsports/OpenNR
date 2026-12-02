#include "ogl_renderer_module.h"
#include "ogl_renderer_factories.h"
#include "ogl_drawable.h"
#include "ogl_effect_textures.h"
#include "ogl_material_factory.h"
#include "ogl_named_resource_destroy.h"
#include "ogl_perspective_view.h"
#include "ogl_point_light.h"
#include "ogl_resource_hierarchy.h"
#include "ogl_resource_factory_lists.h"
#include "ogl_resource_partition_rebuild.h"
#include "ogl_resource_reader_cache.h"
#include "ogl_shader_cache.h"
#include "ogl_white_resource.h"
#include <initializer_list>
#include <intrin.h>
#include "ogl_compiled_state.h"
#include "surface_conversion.h"
#include <algorithm>

namespace nr::graphics {

// rend_ogl.dll 100146D8..100147A7; original rendererBind export.
extern "C" std::int32_t __cdecl rendererBind(void** output) {
    ogl_renderer_interface_10079e64 = nullptr;
    *output = nullptr;
    if (begin_ogl_pools_10021c60() != 1) return 0;
    auto* storage = static_cast<OglRendererStorage*>(allocate_ogl_renderer_10001000(
        0x6F7, 0x10000, ogl_allocation_name_10070f44, ogl_source_path_10070f00, 0x961));
    auto* renderer = storage ? construct_ogl_renderer_100126e0(storage) : nullptr;
    if (!renderer || !ready_ogl_renderer_10015b20(renderer)) {
        if (renderer) delete_ogl_renderer_10015b40(renderer, nullptr, 1);
        return 0;
    }
    *output = renderer;
    ogl_renderer_interface_10079e64 = renderer;
    return 1;
}

// rend_ogl.dll 100147A8..100147F3; original rendererUnbind export.
extern "C" void __cdecl rendererUnbind() {
    end_ogl_pools_10021e00();
    if (ogl_renderer_interface_10079e64) {
        delete_ogl_renderer_10015b40(static_cast<OglRendererStorage*>(ogl_renderer_interface_10079e64), nullptr, 1);
        ogl_renderer_interface_10079e64 = nullptr;
    }
}

}

