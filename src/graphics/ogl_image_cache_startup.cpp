#include "ogl_image_cache_lifecycle.h"

namespace nr::graphics {
alignas(4) std::uint8_t ogl_image_cache_10079e40[0x15]{};

// rend_ogl.dll 10010430, 10 bytes. Initialize the cache before registering cleanup.
std::int32_t __cdecl initialize_ogl_image_cache_10010430() {
    reset_ogl_image_cache_10010440();
    return register_ogl_image_cache_exit_10010470();
}

// rend_ogl.dll 10010440, 33 bytes.
void __cdecl reset_ogl_image_cache_10010440() {
    ogl_frame_field<void*>(ogl_image_cache_10079e40, 8) = ogl_image_cache_10079e40 + 4;
    ogl_frame_field<std::uint32_t>(ogl_image_cache_10079e40, 0) = 0;
    ogl_frame_field<std::uint32_t>(ogl_image_cache_10079e40, 4) = 0;
    ogl_frame_field<std::uint32_t>(ogl_image_cache_10079e40, 0xC) = 0;
    ogl_frame_field<std::uint32_t>(ogl_image_cache_10079e40, 0x10) = 0;
}

// rend_ogl.dll 10010470, 12 bytes.
std::int32_t __cdecl register_ogl_image_cache_exit_10010470() {
    return register_ogl_exit_callback_100595d3(destroy_ogl_image_cache_10010480);
}
}
