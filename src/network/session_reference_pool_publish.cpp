#include "session_reference_pool_publish.h"

static_assert(sizeof(void*) == 4);
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::network {
// Main 004F05E0..004F05EA. The anchors do not define storage.
void __cdecl publish_session_reference_pool_004f05e0() {
    *reinterpret_cast<void* volatile*>(session_reference_pool_slot_00ac6af4) = session_reference_pool_header_00a6fee0;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
