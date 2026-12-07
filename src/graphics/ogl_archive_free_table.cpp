#include "../platform/msvc_alias.h"
#include "ogl_archive_free_table.h"

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr::graphics {
// rend_ogl.dll 10057D1A..10057D1F. Preserve the original RTS boundary.
void __fastcall ogl_archive_free_table_10057d1a(void* receiver) {
    ::ogl_archive_free_table_import(receiver);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
