#include "../platform/msvc_alias.h"
#include "ogl_loading_head.h"

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr::graphics {
// rend_ogl.dll 10057D14..10057D19. Keep the renderer's RTS import boundary.
void** __cdecl ogl_loading_info_head_10057d14() {
    return reinterpret_cast<void**>(nr2003::core::LoadingHeadAccess::getHead());
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
