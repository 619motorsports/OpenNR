#include "ogl_image_cache_lifecycle.h"

namespace nr::graphics {
alignas(4) std::uint8_t ogl_image_allocator_1018efe0[0x116]{};

// rend_ogl.dll 10011D70, 41 bytes.
void* __cdecl get_ogl_image_allocator_10011d70() {
    const auto guard = ogl_frame_field<std::uint8_t>(ogl_image_allocator_1018efe0, ogl_image_allocator_guard_offset);
    if (!(guard & 1)) {
        ogl_frame_field<std::uint8_t>(ogl_image_allocator_1018efe0, ogl_image_allocator_guard_offset) = guard | 1;
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
    }
    return ogl_image_allocator_1018efe0;
}
}
