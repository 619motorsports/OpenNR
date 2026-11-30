#include "crt_x87_error.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {

std::int32_t* __cdecl crt_errno_006d0096();

// Server 006CD021–006CD048: the two writes use the Server CRT thread state.
__declspec(naked) void __cdecl crt_x87_set_errno_006cd021(std::int32_t) {
    __asm {
        MOV EAX,dword ptr [ESP + 4]
        CMP EAX,1
        JE errno_006cd03d
        JLE errno_006cd048
        CMP EAX,3
        JG errno_006cd048
        CALL crt_errno_006d0096
        MOV dword ptr [EAX],0x22
        RET
    errno_006cd03d:
        CALL crt_errno_006d0096
        MOV dword ptr [EAX],0x21
    errno_006cd048:
        RET
    }
}

}
#else
#include "network/crt_thread.h"

namespace nr2003::core {

// NR2003.exe 0x006CD511–0x006CD538.
void __cdecl crt_x87_set_errno_006cd511(std::int32_t type) {
    if (type == 1) {
        *thread_errno_006d0586() = 0x21;
        return;
    }
    if (type == 2 || type == 3)
        *thread_errno_006d0586() = 0x22;
}

}
#endif

