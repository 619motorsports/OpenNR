#include "rts_profile.h"

namespace nr2003::core {
using namespace nr::physics;

// rts.dll 0x10012810, complete original body.
__declspec(naked) void __thiscall SeriesProfileValue::destroy_rts_10012810() {
    __asm {
        PUSH ECX
        MOV dword ptr [ECX],offset rts_profile_value_table_100251e8
        CALL rts_unregister_profile_10010a20
        POP ECX
        RET
    }
}

}
