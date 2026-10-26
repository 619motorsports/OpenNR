#include "ogl_heap_runtime.h"

namespace nr::graphics {

// rend_ogl.dll 1005F423..1005F47F, 93 bytes. Failed mode setup destroys the live global handle.
int __cdecl initialize_ogl_heap_1005f423(int volatile serialized_home) {
    auto& handle = *static_cast<HANDLE volatile*>(&ogl_heap_handle_101943e4);
    auto& policy = *static_cast<volatile int*>(&ogl_heap_mode_101943e8);
    const auto created = HeapCreate(serialized_home == 0 ? 1u : 0u, 0x1000, 0);
    handle = created;
    if (!created) return 0;
    const auto mode = select_ogl_heap_mode_1005f2db();
    policy = mode;
    if (mode == 3) {
        if (initialize_ogl_small_heap_1006035e(0x3F8) != 0) return 1;
    } else if (mode == 2) {
        if (initialize_ogl_legacy_heap_10060ea5() != nullptr) return 1;
    } else {
        return 1;
    }
    HeapDestroy(handle);
    return 0;
}

}
