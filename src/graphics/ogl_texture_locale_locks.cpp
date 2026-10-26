#include "ogl_texture_runtime.h"
#include <Windows.h>

namespace nr::graphics {

static_assert(sizeof(CRITICAL_SECTION) == 0x18);

// rend_ogl.dll 1005B7E6..1005B846, 97 bytes. Recheck the slot under lock 17 before publication.
__declspec(noinline) void __cdecl lock_ogl_locale_1005b7e6(int index) {
    auto* slot = reinterpret_cast<void* volatile*>(reinterpret_cast<std::uintptr_t>(ogl_lock_table_100728a0)
        + static_cast<std::uint32_t>(index) * 4u);
    if (*slot == nullptr) {
        auto* allocated = allocate_ogl_crt_heap_1005aea9(0x18);
        if (!allocated) ogl_amsg_exit_1005a5ba(17);
        lock_ogl_locale_1005b7e6(17);
        if (*slot == nullptr) {
            InitializeCriticalSection(static_cast<CRITICAL_SECTION*>(allocated));
            *slot = allocated;
        } else {
            free_ogl_crt_heap_100618c5(allocated);
        }
        unlock_ogl_locale_1005b847(17);
    }
    EnterCriticalSection(static_cast<CRITICAL_SECTION*>(*slot));
}

// rend_ogl.dll 1005B847..1005B85B, 21 bytes. Read the actual slot before the Windows call.
__declspec(noinline) void __cdecl unlock_ogl_locale_1005b847(int index) {
    auto* slot = reinterpret_cast<void* volatile*>(reinterpret_cast<std::uintptr_t>(ogl_lock_table_100728a0)
        + static_cast<std::uint32_t>(index) * 4u);
    LeaveCriticalSection(static_cast<CRITICAL_SECTION*>(*slot));
}

}
