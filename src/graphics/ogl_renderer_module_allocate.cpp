#include "ogl_renderer_module.h"

namespace nr::graphics {

// rend_ogl.dll 10001000..1000101C uses the actual incoming size word as its output.
__declspec(naked) void* __cdecl allocate_ogl_renderer_10001000(std::uint32_t, ...) {
    __asm {
        mov eax, dword ptr [esp + 4]
        lea ecx, [esp + 4]
        push eax
        push ecx
        call ogl_mem_allocate_10057d0e
        mov ecx, dword ptr [esp + 0ch]
        add esp, 8
        neg eax
        sbb eax, eax
        and eax, ecx
        ret
    }
}

}
