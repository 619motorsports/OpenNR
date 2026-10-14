#include "crt_heap_startup.h"

#include <cassert>

namespace nr2003::core {

static __declspec(naked) std::uint32_t __cdecl probe_stack(std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        mov ebx, esp
        mov eax, dword ptr [ebp + 8]
        mov ecx, 0x12345678
        call crt_stack_probe_006c5af0
        mov edx, esp
        sub ebx, edx
        mov eax, ebx
        cmp ecx, 0x12345678
        je short restore_stack
        or eax, 0x80000000
    restore_stack:
        lea esp, [ebp - 4]
        pop ebx
        pop ebp
        ret
    }
}

void check_crt_stack_probe() {
    const std::uint32_t counts[] = {0, 1, 4, 15, 0xfff, 0x1000, 0x1001, 0x1fff, 0x2000, 0x2001, 0x122c, 0x10000};
    for (const auto count : counts) assert(probe_stack(count) == count);
}

}
