#include "ogl_texture_runtime.h"
#include <Windows.h>

namespace nr::graphics {

// Original native lock storage lies in the renderer's loader-zero tail.
CRITICAL_SECTION ogl_static_lock_1017a9e0{};
CRITICAL_SECTION ogl_static_lock_1017a9f8{};
CRITICAL_SECTION ogl_static_lock_1017aa10{};
CRITICAL_SECTION ogl_static_lock_1017aa28{};
OglNewHandler ogl_new_handler_1017ab58 = nullptr;
int ogl_malloc_retry_1017ab5c = 0;

// rend_ogl.dll 0x100728a0..0x10072960. Only these four slots are nonzero.
void* ogl_lock_table_100728a0[48] = {
    nullptr, &ogl_static_lock_1017a9e0, nullptr, nullptr,
    nullptr, nullptr, nullptr, nullptr,
    nullptr, &ogl_static_lock_1017aa10, nullptr, nullptr,
    nullptr, &ogl_static_lock_1017aa28, nullptr, nullptr,
    nullptr, &ogl_static_lock_1017a9f8, nullptr, nullptr,
    nullptr, nullptr, nullptr, nullptr,
    nullptr, nullptr, nullptr, nullptr,
    nullptr, nullptr, nullptr, nullptr,
    nullptr, nullptr, nullptr, nullptr,
    nullptr, nullptr, nullptr, nullptr,
    nullptr, nullptr, nullptr, nullptr,
    nullptr, nullptr, nullptr, nullptr
};

static_assert(sizeof(CRITICAL_SECTION) == 24);
static_assert(sizeof(ogl_lock_table_100728a0) == 192);
static_assert(sizeof(OglNewHandler) == 4);
static_assert(sizeof(ogl_malloc_retry_1017ab5c) == 4);

}
