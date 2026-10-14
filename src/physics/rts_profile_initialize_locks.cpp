#include "rts_profile_locale.h"

namespace nr::physics {

// rts.dll 0x1001a757, complete original body.
__declspec(naked) void __cdecl rts_profile_initialize_locks_1001a757() {
    __asm {
        PUSH ESI
        MOV ESI,dword ptr [InitializeCriticalSection]
        PUSH dword ptr [rts_profile_lock_table_1002cae0 + 0x44]
        CALL ESI
        PUSH dword ptr [rts_profile_lock_table_1002cae0 + 0x34]
        CALL ESI
        PUSH dword ptr [rts_profile_lock_table_1002cae0 + 0x24]
        CALL ESI
        PUSH dword ptr [rts_profile_lock_table_1002cae0 + 0x4]
        CALL ESI
        POP ESI
        RET
    }
}

}
