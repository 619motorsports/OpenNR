#include "rts_runtime_startup.h"
#include "../physics/rts_profile_construction.h"
#include <windows.h>
#include "rts_message_format.h"
#include "../physics/rts_startup_providers.h"
#include <cstdarg>
#include "../physics/rts_native_scan.h"
#include "../physics/rts_profile_command_line.h"
#include <intrin.h>
#include "../physics/rts_custom_memory.h"
#include "rts_runtime_file_lifecycle.h"
#include "../physics/rts_tree_lifecycle.h"

namespace nr2003::network {

// rts.dll 10013120, 72 bytes. Clear the flags before CPUID and retain its EAX result.
std::uint32_t __cdecl rts_runtime_detect_cpu_10013120() {
    rts_runtime_mmx_1004d294 = 0;
    rts_runtime_sse_1004d295 = 0;
    rts_runtime_sse2_1004ea40 = 0;
    int cpu_info[4]{};
    __cpuid(cpu_info, 1);
    const auto result = static_cast<std::uint32_t>(cpu_info[0]);
    const auto features = static_cast<std::uint32_t>(cpu_info[3]);
    if ((features & 0x00800000u) != 0) rts_runtime_mmx_1004d294 = 1;
    if ((features & 0x02000000u) != 0) rts_runtime_sse_1004d295 = 1;
    if ((features & 0x04000000u) != 0) rts_runtime_sse2_1004ea40 = 1;
    return result;
}

}

