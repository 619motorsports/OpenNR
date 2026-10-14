#include "crt_environment.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_initialize_environment_006d0768() {
    __asm {
            PUSH EBX
            XOR EBX,EBX
            CMP dword ptr [crt_multibyte_initialized_00fafca8],EBX
            PUSH ESI
            PUSH EDI
            JNZ loc_006d077a
            CALL crt_initialize_multibyte_006d63b9
        loc_006d077a:
            MOV ESI,dword ptr [crt_environment_block_00f9f1f0]
            XOR EDI,EDI
        loc_006d0782:
            MOV AL,byte ptr [ESI]
            CMP AL,BL
            JZ loc_006d079a
            CMP AL,0x3d
            JZ loc_006d078d
            INC EDI
        loc_006d078d:
            PUSH ESI
            CALL crt_strlen_006cbb00
            POP ECX
            LEA ESI,[ESI + EAX*0x1 + 0x1]
            JMP loc_006d0782
        loc_006d079a:
            LEA EAX,[EDI*0x4 + 0x4]
            PUSH EAX
            CALL crt_allocate_006c683a
            MOV ESI,EAX
            POP ECX
            CMP ESI,EBX
            MOV dword ptr [crt_environment_vector_00f9f21c],ESI
            JNZ loc_006d07bc
            PUSH 0x9
            CALL crt_message_exit_006c6708
            POP ECX
        loc_006d07bc:
            MOV EDI,dword ptr [crt_environment_block_00f9f1f0]
            CMP byte ptr [EDI],BL
            JZ loc_006d07ff
            PUSH EBP
        loc_006d07c7:
            PUSH EDI
            CALL crt_strlen_006cbb00
            MOV EBP,EAX
            POP ECX
            INC EBP
            CMP byte ptr [EDI],0x3d
            JZ loc_006d07f8
            PUSH EBP
            CALL crt_allocate_006c683a
            CMP EAX,EBX
            POP ECX
            MOV dword ptr [ESI],EAX
            JNZ loc_006d07eb
            PUSH 0x9
            CALL crt_message_exit_006c6708
            POP ECX
        loc_006d07eb:
            PUSH EDI
            PUSH dword ptr [ESI]
            CALL crt_strcpy_006d3a20
            POP ECX
            ADD ESI,0x4
            POP ECX
        loc_006d07f8:
            ADD EDI,EBP
            CMP byte ptr [EDI],BL
            JNZ loc_006d07c7
            POP EBP
        loc_006d07ff:
            PUSH dword ptr [crt_environment_block_00f9f1f0]
            CALL crt_free_006c6751
            POP ECX
            MOV dword ptr [crt_environment_block_00f9f1f0],EBX
            MOV dword ptr [ESI],EBX
            POP EDI
            POP ESI
            MOV dword ptr [crt_environment_ready_00fafca4],0x1
            POP EBX
            RET
    }
}

}
