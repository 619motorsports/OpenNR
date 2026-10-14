#include "rts_profile_locale.h"

namespace nr::physics {

// rts.dll 0x1001a780, complete original body.
__declspec(naked) void __cdecl rts_profile_destroy_locks_1001a780() {
    __asm {
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [DeleteCriticalSection]
        MOV ESI,offset rts_profile_lock_table_1002cae0
    L1001a78d:
        MOV EAX,dword ptr [ESI]
        TEST EAX,EAX
        JZ L1001a7be
        CMP ESI,offset rts_profile_lock_table_1002cae0 + 0x44
        JZ L1001a7be
        CMP ESI,offset rts_profile_lock_table_1002cae0 + 0x34
        JZ L1001a7be
        CMP ESI,offset rts_profile_lock_table_1002cae0 + 0x24
        JZ L1001a7be
        CMP ESI,offset rts_profile_lock_table_1002cae0 + 0x4
        JZ L1001a7be
        PUSH EAX
        CALL EDI
        PUSH dword ptr [ESI]
        CALL rts_profile_crt_free_1001a9b6
        POP ECX
    L1001a7be:
        ADD ESI,0x4
        CMP ESI,offset rts_profile_lock_table_1002cae0 + 0xc0
        JL L1001a78d
        PUSH dword ptr [rts_profile_lock_table_1002cae0 + 0x24]
        CALL EDI
        PUSH dword ptr [rts_profile_lock_table_1002cae0 + 0x34]
        CALL EDI
        PUSH dword ptr [rts_profile_lock_table_1002cae0 + 0x44]
        CALL EDI
        PUSH dword ptr [rts_profile_lock_table_1002cae0 + 0x4]
        CALL EDI
        POP EDI
        POP ESI
        RET
    }
}

}
