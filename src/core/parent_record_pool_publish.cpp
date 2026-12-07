#include "../platform/msvc_alias.h"
#include "parent_record_pool_publish.h"

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::core {
// Main 004F01C0..004F01CA. The anchors do not define storage.
void __cdecl publish_parent_record_pool_004f01c0() {
    *reinterpret_cast<void* volatile*>(parent_record_pool_slot_00a6c260) = parent_record_pool_header_00a6c268;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
