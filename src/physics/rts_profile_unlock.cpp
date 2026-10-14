#include "rts_profile_locale.h"

namespace nr::physics {

// rts.dll 0x1001a84d, complete original body.
__declspec(naked) void __cdecl rts_profile_unlock_1001a84d(std::int32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        MOV EAX,dword ptr [EBP + 0x8]
        PUSH dword ptr [EAX*0x4 + rts_profile_lock_table_1002cae0]
        CALL dword ptr [LeaveCriticalSection]
        POP EBP
        RET
    }
}

}

