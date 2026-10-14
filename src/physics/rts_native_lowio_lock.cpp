#include "rts_native_lowio.h"

namespace nr::physics {

// rts.dll 0x1001fba3, 95 bytes (_lock_fhandle). No original exception handler surrounds initialization.
void __cdecl rts_lock_handle_1001fba3(std::uint32_t descriptor) {
    auto* entry = rts_lowio_entry(descriptor);
    if (entry->lock_initialized == 0) {
        rts_profile_lock_1001a7ec(17);
        if (entry->lock_initialized == 0) {
            InitializeCriticalSection(&entry->lock);
            ++entry->lock_initialized;
        }
        rts_profile_unlock_1001a84d(17);
    }
    EnterCriticalSection(&rts_lowio_entry(descriptor)->lock);
}

// rts.dll 0x1001fc02, 34 bytes (_unlock_fhandle).
void __cdecl rts_unlock_handle_1001fc02(std::uint32_t descriptor) {
    LeaveCriticalSection(&rts_lowio_entry(descriptor)->lock);
}

}
