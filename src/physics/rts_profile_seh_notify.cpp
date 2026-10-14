#include "rts_profile_heap.h"

namespace nr::physics {

// rts.dll 0x1001e70e, complete original span.
__declspec(naked) void __stdcall rts_profile_seh_notify_1001e70e(std::int32_t) {
    __asm {
        PUSH EBX
        PUSH ECX
        MOV EBX,offset rts_profile_seh_notification_1002ef48
        MOV ECX,dword ptr [EBP + 0x8]
        MOV dword ptr [EBX + 0x8],ECX
        MOV dword ptr [EBX + 0x4],EAX
        MOV dword ptr [EBX + 0xc],EBP
        POP ECX
        POP EBX
        RET 0x4
    }
}

}
