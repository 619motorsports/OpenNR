#include "ogl_renderer_module.h"
#include <intrin.h>

namespace nr::graphics {

// rend_ogl.dll 10001000..1000101C, 29 bytes. Allocation overwrites the actual incoming size word.
void* __cdecl allocate_ogl_renderer_10001000(std::uint32_t, ...) {
    auto* const home = reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto size = *home;
    const auto status = ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(
        const_cast<std::uint32_t*>(home)), size);
    const auto allocated = *home;
    return status != 0 ? reinterpret_cast<void*>(allocated) : nullptr;
}

}
