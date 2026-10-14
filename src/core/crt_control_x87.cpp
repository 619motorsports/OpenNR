#include "crt_math_startup.h"

namespace nr2003::core {

__declspec(naked) std::uint32_t __cdecl crt_control_x87_006d692f(std::uint32_t, std::uint32_t) {
    __asm {
            PUSH EBP
            MOV EBP,ESP
            PUSH ECX
            PUSH ESI
            FSTCW word ptr [EBP + -0x4]
            PUSH dword ptr [EBP + -0x4]
            CALL crt_decode_x87_control_006d69a5
            MOV ESI,EAX
            MOV EAX,dword ptr [EBP + 0xc]
            NOT EAX
            AND ESI,EAX
            MOV EAX,dword ptr [EBP + 0x8]
            AND EAX,dword ptr [EBP + 0xc]
            OR ESI,EAX
            PUSH ESI
            CALL crt_encode_x87_control_006d6a37
            POP ECX
            MOV dword ptr [EBP + 0xc],EAX
            POP ECX
            FLDCW word ptr [EBP + 0xc]
            MOV EAX,ESI
            POP ESI
            LEAVE
            RET
    }
}

}

