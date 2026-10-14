#include "ogl_renderer_module.h"

namespace nr::graphics {

// rend_ogl.dll 10001000..1000101C; the original body ignores all trailing arguments.
void* __cdecl allocate_ogl_renderer_10001000(std::uint32_t size, ...) {
    void* result = reinterpret_cast<void*>(size);
    return ogl_mem_allocate_10057d0e(&result, size) ? result : nullptr;
}

}
