#include "crt_math_startup.h"

namespace nr2003::core {

// 006CBC40. Use the arithmetic probe only if the Windows query is unavailable.
std::uint32_t __cdecl crt_processor_fdiv_flag_006cbc40() {
    if (HMODULE kernel = GetModuleHandleA(crt_kernel32_name_006ffdcc)) {
        using Query = BOOL (WINAPI*)(DWORD);
        if (FARPROC proc = GetProcAddress(kernel, crt_processor_feature_name_006ffdb0)) {
#pragma warning(suppress: 4191)
            return reinterpret_cast<Query>(proc)(0);
        }
    }
    return crt_fdiv_probe_006cbc02();
}

}

