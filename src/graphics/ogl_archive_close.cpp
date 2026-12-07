#include "../platform/msvc_alias.h"
#include "ogl_archive_close.h"

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(success) == 4), "");

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr::graphics {
// rend_ogl.dll 10057D20..10057D25. Preserve the original RTS boundary.
success __fastcall ogl_archive_close_10057d20(void* receiver) {
    return ::ogl_archive_close_import(receiver);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
