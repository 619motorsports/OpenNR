#include "crt_x87_error.h"

namespace nr2003::core {

// NR2003.exe 0x006CD762, complete original body.
__declspec(naked) std::int32_t __cdecl crt_x87_control_006cd762(std::uint32_t, std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH ECX
        FSTCW word ptr [EBP + -0x4]
        MOV EAX,dword ptr [EBP + 0xc]
        MOV ECX,EAX
        AND EAX,dword ptr [EBP + 0x8]
        NOT ECX
        AND ECX,dword ptr [EBP + -0x4]
        OR ECX,EAX
        MOV dword ptr [EBP + 0xc],ECX
        FLDCW word ptr [EBP + 0xc]
        MOVSX EAX,word ptr [EBP + -0x4]
        LEAVE
        RET
    }
}

// NR2003.exe 0x006CD745, complete original body.
__declspec(naked) std::int32_t __cdecl crt_x87_status_006cd745() {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH ECX
        FSTSW word ptr [EBP + -0x2]
        MOVSX EAX,word ptr [EBP + -0x2]
        LEAVE
        RET
    }
}

// NR2003.exe 0x006CD753, complete original body.
__declspec(naked) std::int32_t __cdecl crt_x87_clear_status_006cd753() {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH ECX
        FNSTSW word ptr [EBP + -0x2]
        FNCLEX
        MOVSX EAX,word ptr [EBP + -0x2]
        LEAVE
        RET
    }
}

}

