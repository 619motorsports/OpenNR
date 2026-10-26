#include "ogl_texture_interface.h"

namespace nr::graphics {

// rend_ogl.dll 10037200..10037228, 41 bytes. Publish the guard before registration.
void* __cdecl get_ogl_cache_allocator_10037200() {
    auto& guard = *reinterpret_cast<volatile unsigned char*>(&ogl_cache_allocator_guard_1018ee5d);
    const auto observed = guard;
    if ((observed & 1u) == 0) {
        guard = static_cast<unsigned char>(observed | 1u);
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
    }
    return &ogl_cache_allocator_anchor_1018ee40;
}

// rend_ogl.dll 100595D3..100595E4, 18 bytes. Preserve the complete zero/minus-one result.
__declspec(noinline) int __cdecl register_ogl_exit_callback_100595d3(void (__cdecl* callback)()) {
    return append_ogl_exit_callback_10059555(callback) != nullptr ? 0 : -1;
}

}
