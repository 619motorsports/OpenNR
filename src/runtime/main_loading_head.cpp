#include "main_loading_head.h"
#include "platform/msvc_alias.h"

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::core {
// NR2003.exe 005CFCEA..005CFCEF. Preserve the shared RTS import boundary.
void** __cdecl loading_info_head_005cfcea() {
    return reinterpret_cast<void**>(LoadingHeadAccess::getHead());
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
