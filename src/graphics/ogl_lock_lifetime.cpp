#include "ogl_texture_runtime.h"
#include <Windows.h>

namespace nr::graphics {

// rend_ogl.dll 1005B751..1005B779, 41 bytes. Capture the API before any table callback.
void __cdecl initialize_ogl_locks_1005b751() {
    const auto volatile initialize = &InitializeCriticalSection;
    auto* slots = reinterpret_cast<void* volatile*>(ogl_lock_table_100728a0);
    initialize(static_cast<CRITICAL_SECTION*>(slots[17]));
    initialize(static_cast<CRITICAL_SECTION*>(slots[13]));
    initialize(static_cast<CRITICAL_SECTION*>(slots[9]));
    initialize(static_cast<CRITICAL_SECTION*>(slots[1]));
}

// rend_ogl.dll 1005B77A..1005B7E5, 108 bytes. Free the live slot after deletion; do not clear it.
void __cdecl destroy_ogl_locks_1005b77a() {
    const auto remove = &DeleteCriticalSection;
    const auto base = reinterpret_cast<std::uintptr_t>(ogl_lock_table_100728a0);
    auto cursor = base;
    do {
        auto* slot = reinterpret_cast<void* volatile*>(cursor);
        const auto lock = *slot;
        if (lock && cursor != base + 0x44u && cursor != base + 0x34u
            && cursor != base + 0x24u && cursor != base + 4u) {
            remove(static_cast<CRITICAL_SECTION*>(lock));
            free_ogl_crt_heap_100618c5(*slot);
        }
        cursor += 4u;
    } while (static_cast<std::int32_t>(cursor) < static_cast<std::int32_t>(base + 0xC0u));
    auto* slots = reinterpret_cast<void* volatile*>(base);
    remove(static_cast<CRITICAL_SECTION*>(slots[9]));
    remove(static_cast<CRITICAL_SECTION*>(slots[13]));
    remove(static_cast<CRITICAL_SECTION*>(slots[17]));
    remove(static_cast<CRITICAL_SECTION*>(slots[1]));
}

}
