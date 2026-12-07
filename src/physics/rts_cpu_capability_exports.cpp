#include "../platform/msvc_alias.h"
#include "rts_cpu_capability_exports.h"

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4 && sizeof(std::uint8_t) == 1), "");

#pragma runtime_checks("", off)
#pragma optimize("gt", on)
// rts.dll 10012F40..10012F45. Reuse the existing byte owner.
std::uint8_t __cdecl mmxOk() {
    return nr2003::network::rts_runtime_mmx_1004d294;
}

// rts.dll 10012F50..10012F55. Reuse the existing byte owner.
std::uint8_t __cdecl sseOk() {
    return nr2003::network::rts_runtime_sse_1004d295;
}

// rts.dll 10012F60..10012F65. Reuse the existing byte owner.
std::uint8_t __cdecl sse2Ok() {
    return nr2003::network::rts_runtime_sse2_1004ea40;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
