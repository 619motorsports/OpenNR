#include "ogl_heap_size.h"
#include "ogl_heap_runtime.h"
#include <intrin.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This recovered heap function requires MSVC x86.
#endif

namespace nr::graphics {

// rend_ogl.dll 1005ADBB..1005AEA8, including both native cleanup entries.
__declspec(noinline) std::uint32_t __cdecl size_ogl_crt_heap_1005adbb(const void*) {
    const auto* const arguments =
        static_cast<const volatile std::uintptr_t*>(_AddressOfReturnAddress()) + 1;
    const int mode = *static_cast<volatile int*>(&ogl_heap_mode_101943e8);
    void* found;
    std::uint32_t size;
    if (mode == 3) {
        lock_ogl_locale_1005b7e6(9);
        __try {
            const auto allocation = arguments[0];
            found = find_ogl_small_block_100603a6(reinterpret_cast<const void*>(allocation));
            if (found != nullptr) {
                size = *reinterpret_cast<const volatile std::uint32_t*>(allocation - 4u) - 9u;
            }
        } __finally {
            unlock_ogl_locale_1005b847(9);
        }
        if (found != nullptr) return size;
    } else if (mode == 2) {
        void* region;
        std::uint32_t page;
        lock_ogl_locale_1005b7e6(9);
        __try {
            found = find_ogl_legacy_block_10061101(
                reinterpret_cast<const void*>(arguments[0]), &region, &page);
            if (found != nullptr) {
                size = static_cast<std::uint32_t>(
                    *static_cast<const volatile std::uint8_t*>(found)) << 4;
            }
        } __finally {
            unlock_ogl_locale_1005b847(9);
        }
        if (found != nullptr) return size;
    }
    const auto allocation = reinterpret_cast<const void*>(arguments[0]);
    const HANDLE heap = *static_cast<HANDLE volatile*>(&ogl_heap_handle_101943e4);
    return static_cast<std::uint32_t>(::HeapSize(heap, 0, allocation));
}
}

