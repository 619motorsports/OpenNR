#include "rts_loading_head.h"

#pragma runtime_checks("", off)
#pragma optimize("gt", on)
namespace nr::physics {
// rts.dll 10001AC0..10001AC5. The shared storage owner remains unresolved.
void** __cdecl rts_loading_info_head_10001ac0() {
    return reinterpret_cast<void**>(rts_loading_abort_state_1002fd8c);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
