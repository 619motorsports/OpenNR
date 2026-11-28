#include "ogl_shader_cache.h"
namespace nr::graphics {
alignas(4) std::uint8_t ogl_shader_allocator_1018efa0[0x36]{};

// rend_ogl.dll 100234C0, 41 bytes; set the guard before registering the callback.
void* __cdecl get_ogl_shader_allocator_100234c0() {
    const auto guard = ogl_frame_field<std::uint8_t>(ogl_shader_allocator_1018efa0, ogl_shader_allocator_guard_offset);
    if ((guard & 1u) == 0) {
        ogl_frame_field<std::uint8_t>(ogl_shader_allocator_1018efa0, ogl_shader_allocator_guard_offset) = guard | 1u;
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
    }
    return ogl_shader_allocator_1018efa0;
}
}
