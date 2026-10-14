#include "crt_c_initializers.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_initialize_start_time_006cb016() {
    __asm {
            PUSH EBP
            MOV EBP,ESP
            PUSH ECX
            PUSH ECX
            LEA EAX,[EBP + -0x8]
            PUSH ESI
            PUSH EAX
            CALL dword ptr [GetSystemTimeAsFileTime]
            PUSH 0x1
            PUSH 0x0
            PUSH 0x0
            PUSH dword ptr [EBP + -0x4]
            CALL crt_multiply_006c69f0
            MOV ECX,dword ptr [EBP + -0x8]
            XOR ESI,ESI
            ADD EAX,ECX
            ADC EDX,ESI
            MOV [crt_start_time_00f9f278],EAX
            MOV dword ptr [crt_start_time_00f9f278 + 4],EDX
            POP ESI
            LEAVE
            RET
    }
}

}
