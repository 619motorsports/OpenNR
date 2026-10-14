#include "crt_x87_error.h"
#include "network/crt_thread.h"

namespace nr2003::core {

// NR2003.exe 0x006CD511, complete original body.
__declspec(naked) void __cdecl crt_x87_set_errno_006cd511(std::int32_t) {
    __asm {
        MOV EAX,dword ptr [ESP + 0x4]
        CMP EAX,0x1
        JZ err_006cd52d
        JLE err_006cd538
        CMP EAX,0x3
        JG err_006cd538
        CALL thread_errno_006d0586
        MOV dword ptr [EAX],0x22
        RET
    err_006cd52d:
        CALL thread_errno_006d0586
        MOV dword ptr [EAX],0x21
    err_006cd538:
        RET
    }
}

}

