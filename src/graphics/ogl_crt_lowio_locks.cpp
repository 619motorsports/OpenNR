#include "ogl_crt_lowio.h"

namespace nr::graphics {

// rend_ogl.dll 10063A83, 95 bytes.
void __cdecl ogl_lock_descriptor_10063a83(std::uint32_t descriptor) {
    auto entry = ogl_descriptor_entry(descriptor);
    if (!entry->lock_initialized) {
        lock_ogl_locale_1005b7e6(17);
        if (!entry->lock_initialized) {
            InitializeCriticalSection(&entry->lock);
            ++entry->lock_initialized;
        }
        unlock_ogl_locale_1005b847(17);
    }
    EnterCriticalSection(&ogl_descriptor_entry(descriptor)->lock);
}

// rend_ogl.dll 10063AE2, 34 bytes.
void __cdecl ogl_unlock_descriptor_10063ae2(std::uint32_t descriptor) {
    LeaveCriticalSection(&ogl_descriptor_entry(descriptor)->lock);
}

}
