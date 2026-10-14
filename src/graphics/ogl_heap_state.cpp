#include "ogl_heap_runtime.h"

namespace nr::graphics {

// Original writable loader-zero DWORD fields, not a larger heap-state object.
std::uint32_t ogl_small_heap_limit_101943e0 = 0;
HANDLE ogl_heap_handle_101943e4 = nullptr;
int ogl_heap_mode_101943e8 = 0;

// rend_ogl.dll 0x10074f24, an original writable DWORD value.
std::uint32_t ogl_legacy_small_limit_10074f24 = 0x1e0;

static_assert(sizeof(ogl_small_heap_limit_101943e0) == 4);
static_assert(sizeof(ogl_heap_handle_101943e4) == 4);
static_assert(sizeof(ogl_heap_mode_101943e8) == 4);
static_assert(sizeof(ogl_legacy_small_limit_10074f24) == 4);

}
