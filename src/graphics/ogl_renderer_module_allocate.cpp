#include "ogl_renderer_module.h"

namespace nr::graphics {

// rend_ogl.dll 10001000..1000101C uses the actual incoming size word as its output.
__declspec(noinline) void* __cdecl allocate_ogl_renderer_10001000(std::uint32_t, ...) {
    void* result;
    __asm {
        mov eax, dword ptr [ebp + 8]
        lea ecx, [ebp + 8]
        push eax
        push ecx
        call ogl_mem_allocate_10057d0e
        mov ecx, dword ptr [ebp + 8]
        add esp, 8
        neg eax
        sbb eax, eax
        and eax, ecx
        mov result, eax
    }
    return result;
}

}
