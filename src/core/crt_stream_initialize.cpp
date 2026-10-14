#include "crt_c_initializers.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_initialize_stream_table_006c7bd0() {
    __asm {
            MOV EAX,[crt_stream_count_00fafca0]
            PUSH ESI
            PUSH 0x14
            TEST EAX,EAX
            POP ESI
            JNZ loc_006c7be4
            MOV EAX,0x200
            JMP loc_006c7bea
        loc_006c7be4:
            CMP EAX,ESI
            JGE loc_006c7bef
            MOV EAX,ESI
        loc_006c7bea:
            MOV [crt_stream_count_00fafca0],EAX
        loc_006c7bef:
            PUSH 0x4
            PUSH EAX
            CALL crt_callocate_006d2a92
            POP ECX
            MOV [crt_stream_table_00faec94],EAX
            TEST EAX,EAX
            POP ECX
            JNZ loc_006c7c23
            PUSH 0x4
            PUSH ESI
            MOV dword ptr [crt_stream_count_00fafca0],ESI
            CALL crt_callocate_006d2a92
            POP ECX
            MOV [crt_stream_table_00faec94],EAX
            TEST EAX,EAX
            POP ECX
            JNZ loc_006c7c23
            PUSH 0x1a
            CALL crt_message_exit_006c6708
            POP ECX
        loc_006c7c23:
            XOR ECX,ECX
            MOV EAX,offset crt_static_streams_0075cc90
        loc_006c7c2a:
            MOV EDX,dword ptr [crt_stream_table_00faec94]
            MOV dword ptr [ECX + EDX*0x1],EAX
            ADD EAX,0x20
            ADD ECX,0x4
            CMP EAX,offset crt_static_streams_0075cc90 + 0x280
            JL loc_006c7c2a
            XOR ECX,ECX
            MOV EDX,offset crt_static_streams_0075cc90 + 0x10
        loc_006c7c47:
            MOV ESI,ECX
            MOV EAX,ECX
            SAR ESI,0x5
            AND EAX,0x1f
            MOV ESI,dword ptr [ESI*0x4 + crt_descriptor_blocks_00faeb80]
            LEA EAX,[EAX + EAX*0x8]
            MOV EAX,dword ptr [ESI + EAX*0x4]
            CMP EAX,-0x1
            JZ loc_006c7c67
            TEST EAX,EAX
            JNZ loc_006c7c6a
        loc_006c7c67:
            OR dword ptr [EDX],0xffffffff
        loc_006c7c6a:
            ADD EDX,0x20
            INC ECX
            CMP EDX,offset crt_static_streams_0075cc90 + 0x70
            JL loc_006c7c47
            POP ESI
            RET
    }
}

}
