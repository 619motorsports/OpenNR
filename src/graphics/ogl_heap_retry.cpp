#include "ogl_texture_runtime.h"

namespace nr::graphics {

// rend_ogl.dll 1005AEA9..1005AEBA, 18 bytes. Capture retry policy before the public size word.
__declspec(noinline) void* __cdecl allocate_ogl_crt_heap_1005aea9(std::uint32_t volatile size_home) {
    const auto retry = *static_cast<volatile int*>(&ogl_malloc_retry_1017ab5c);
    const auto size = size_home;
    return allocate_ogl_with_retry_1005aebb(size, retry);
}

// rend_ogl.dll 1005AEBB..1005AEE6, 44 bytes. Callback changes remain visible through both public words.
__declspec(noinline) void* __cdecl allocate_ogl_with_retry_1005aebb(
    std::uint32_t volatile size_home, int volatile retry_home) {
    if (size_home > 0xFFFFFFE0u) return nullptr;
    for (;;) {
        auto* allocated = allocate_ogl_heap_block_1005aee7(size_home);
        if (allocated) return allocated;
        if (retry_home == 0) return nullptr;
        if (call_ogl_new_handler_10061572(size_home) == 0) return nullptr;
    }
}

}
