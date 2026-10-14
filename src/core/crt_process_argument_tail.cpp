#include "crt_process_startup.h"

namespace nr2003::core {

__declspec(naked) char* __cdecl crt_argument_tail_006d0710() {
    __asm {
            CMP dword ptr [crt_multibyte_initialized_00fafca8],0x0
            JNZ loc_006d071e
            CALL crt_initialize_multibyte_006d63b9
        loc_006d071e:
            PUSH ESI
            MOV ESI,dword ptr [crt_command_line_00fafcb4]
            MOV AL,byte ptr [ESI]
            CMP AL,0x22
            JNZ loc_006d0750
        loc_006d072b:
            MOV AL,byte ptr [ESI + 0x1]
            INC ESI
            CMP AL,0x22
            JZ loc_006d0748
            TEST AL,AL
            JZ loc_006d0748
            MOVZX EAX,AL
            PUSH EAX
            CALL crt_is_lead_byte_006d753e
            TEST EAX,EAX
            POP ECX
            JZ loc_006d072b
            INC ESI
            JMP loc_006d072b
        loc_006d0748:
            CMP byte ptr [ESI],0x22
            JNZ loc_006d075a
        loc_006d074d:
            INC ESI
            JMP loc_006d075a
        loc_006d0750:
            CMP AL,0x20
            JBE loc_006d075a
        loc_006d0754:
            INC ESI
            CMP byte ptr [ESI],0x20
            JA loc_006d0754
        loc_006d075a:
            MOV AL,byte ptr [ESI]
            TEST AL,AL
            JZ loc_006d0764
            CMP AL,0x20
            JBE loc_006d074d
        loc_006d0764:
            MOV EAX,ESI
            POP ESI
            RET
    }
}

}
