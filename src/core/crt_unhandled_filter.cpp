#include "crt_c_initializers.h"

namespace nr2003::core {

__declspec(naked) LONG WINAPI crt_unhandled_filter_006d3b10(EXCEPTION_POINTERS*) {
    __asm {
            PUSH ESI
            MOV ESI,dword ptr [ESP + 0x8]
            MOV EAX,dword ptr [ESI]
            CMP dword ptr [EAX],0xe06d7363
            JNZ loc_006d3b33
            CMP dword ptr [EAX + 0x10],0x3
            JNZ loc_006d3b33
            CMP dword ptr [EAX + 0x14],0x19930520
            JNZ loc_006d3b33
            JMP crt_cpp_unhandled_006d38bc
        loc_006d3b33:
            MOV EAX,[crt_previous_exception_filter_00f9f4e4]
            TEST EAX,EAX
            JZ loc_006d3b50
            PUSH EAX
            CALL crt_validate_filter_006d770c
            TEST EAX,EAX
            POP ECX
            JZ loc_006d3b50
            PUSH ESI
            CALL dword ptr [crt_previous_exception_filter_00f9f4e4]
            JMP loc_006d3b52
        loc_006d3b50:
            XOR EAX,EAX
        loc_006d3b52:
            POP ESI
            RET 0x4
    }
}

}
