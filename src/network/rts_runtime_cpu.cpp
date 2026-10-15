#include "rts_runtime_startup.h"

namespace nr2003::network {

// rts.dll 10013120, 72 bytes. Clear the flags before CPUID and retain its EAX result.
std::uint32_t __cdecl rts_runtime_detect_cpu_10013120() {
    rts_runtime_mmx_1004d294 = 0;
    rts_runtime_sse_1004d295 = 0;
    rts_runtime_sse2_1004ea40 = 0;
    std::uint32_t result, features;
    // The intrinsic can move a flag clear across CPUID.
    __asm {
        mov eax, 1
        cpuid
        mov result, eax
        mov features, edx
    }
    if ((features & 0x00800000u) != 0) rts_runtime_mmx_1004d294 = 1;
    if ((features & 0x02000000u) != 0) rts_runtime_sse_1004d295 = 1;
    if ((features & 0x04000000u) != 0) rts_runtime_sse2_1004ea40 = 1;
    return result;
}

}
