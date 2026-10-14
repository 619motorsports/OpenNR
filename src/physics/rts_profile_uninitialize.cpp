#include "rts_profile.h"

namespace nr2003::core {
using namespace nr::physics;

// rts.dll 0x10012800, complete original body.
__declspec(naked) void __thiscall SeriesProfileValue::uninitialize_rts_10012800() {
    __asm {
        PUSH ECX
        CALL rts_unregister_profile_10010a20
        POP ECX
        RET
    }
}

}
