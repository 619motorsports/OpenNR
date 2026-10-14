#include "crt_arguments.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_initialize_arguments_006d0821() {
    __asm {
            PUSH EBP
            MOV EBP,ESP
            PUSH ECX
            PUSH ECX
            PUSH EBX
            XOR EBX,EBX
            CMP dword ptr [crt_multibyte_initialized_00fafca8],EBX
            PUSH ESI
            PUSH EDI
            JNZ loc_006d0838
            CALL crt_initialize_multibyte_006d63b9
        loc_006d0838:
            MOV ESI,offset crt_program_buffer_00f9f3c4
            PUSH 0x104
            PUSH ESI
            PUSH EBX
            CALL dword ptr [GetModuleFileNameA]
            MOV EAX,[crt_command_line_00fafcb4]
            MOV dword ptr [crt_program_name_00f9f22c],ESI
            MOV EDI,ESI
            CMP byte ptr [EAX],BL
            JZ loc_006d085d
            MOV EDI,EAX
        loc_006d085d:
            LEA EAX,[EBP + -0x8]
            PUSH EAX
            LEA EAX,[EBP + -0x4]
            PUSH EAX
            PUSH EBX
            PUSH EBX
            PUSH EDI
            CALL crt_parse_arguments_006d08ba
            MOV EAX,dword ptr [EBP + -0x8]
            MOV ECX,dword ptr [EBP + -0x4]
            LEA EAX,[EAX + ECX*0x4]
            PUSH EAX
            CALL crt_allocate_006c683a
            MOV ESI,EAX
            ADD ESP,0x18
            CMP ESI,EBX
            JNZ loc_006d088d
            PUSH 0x8
            CALL crt_message_exit_006c6708
            POP ECX
        loc_006d088d:
            LEA EAX,[EBP + -0x8]
            PUSH EAX
            LEA EAX,[EBP + -0x4]
            PUSH EAX
            MOV EAX,dword ptr [EBP + -0x4]
            LEA EAX,[ESI + EAX*0x4]
            PUSH EAX
            PUSH ESI
            PUSH EDI
            CALL crt_parse_arguments_006d08ba
            MOV EAX,dword ptr [EBP + -0x4]
            ADD ESP,0x14
            DEC EAX
            MOV dword ptr [crt_argument_vector_00f9f214],ESI
            POP EDI
            POP ESI
            MOV [crt_argument_count_00f9f210],EAX
            POP EBX
            LEAVE
            RET
    }
}

}

