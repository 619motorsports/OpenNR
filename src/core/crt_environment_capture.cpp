#include "crt_environment.h"

namespace nr2003::core {

__declspec(naked) char* __cdecl crt_get_environment_006d0a6e() {
    __asm {
            PUSH ECX
            PUSH ECX
            MOV EAX,[crt_environment_api_00f9f4c8]
            PUSH EBX
            PUSH EBP
            MOV EBP,dword ptr [GetEnvironmentStringsW]
            PUSH ESI
            PUSH EDI
            XOR EBX,EBX
            XOR ESI,ESI
            XOR EDI,EDI
            CMP EAX,EBX
            JNZ loc_006d0abc
            CALL EBP
            MOV ESI,EAX
            CMP ESI,EBX
            JZ loc_006d0a9d
            MOV dword ptr [crt_environment_api_00f9f4c8],0x1
            JMP loc_006d0ac5
        loc_006d0a9d:
            CALL dword ptr [GetEnvironmentStringsA]
            MOV EDI,EAX
            CMP EDI,EBX
            JZ loc_006d0b97
            MOV dword ptr [crt_environment_api_00f9f4c8],0x2
            JMP loc_006d0b4b
        loc_006d0abc:
            CMP EAX,0x1
            JNZ loc_006d0b46
        loc_006d0ac5:
            CMP ESI,EBX
            JNZ loc_006d0ad5
            CALL EBP
            MOV ESI,EAX
            CMP ESI,EBX
            JZ loc_006d0b97
        loc_006d0ad5:
            CMP word ptr [ESI],BX
            MOV EAX,ESI
            JZ loc_006d0aea
        loc_006d0adc:
            INC EAX
            INC EAX
            CMP word ptr [EAX],BX
            JNZ loc_006d0adc
            INC EAX
            INC EAX
            CMP word ptr [EAX],BX
            JNZ loc_006d0adc
        loc_006d0aea:
            SUB EAX,ESI
            MOV EDI,dword ptr [WideCharToMultiByte]
            SAR EAX,0x1
            PUSH EBX
            PUSH EBX
            INC EAX
            PUSH EBX
            PUSH EBX
            PUSH EAX
            PUSH ESI
            PUSH EBX
            PUSH EBX
            MOV dword ptr [ESP + 0x34],EAX
            CALL EDI
            MOV EBP,EAX
            CMP EBP,EBX
            JZ loc_006d0b3b
            PUSH EBP
            CALL crt_allocate_006c683a
            CMP EAX,EBX
            POP ECX
            MOV dword ptr [ESP + 0x10],EAX
            JZ loc_006d0b3b
            PUSH EBX
            PUSH EBX
            PUSH EBP
            PUSH EAX
            PUSH dword ptr [ESP + 0x24]
            PUSH ESI
            PUSH EBX
            PUSH EBX
            CALL EDI
            TEST EAX,EAX
            JNZ loc_006d0b37
            PUSH dword ptr [ESP + 0x10]
            CALL crt_free_006c6751
            POP ECX
            MOV dword ptr [ESP + 0x10],EBX
        loc_006d0b37:
            MOV EBX,dword ptr [ESP + 0x10]
        loc_006d0b3b:
            PUSH ESI
            CALL dword ptr [FreeEnvironmentStringsW]
            MOV EAX,EBX
            JMP loc_006d0b99
        loc_006d0b46:
            CMP EAX,0x2
            JNZ loc_006d0b97
        loc_006d0b4b:
            CMP EDI,EBX
            JNZ loc_006d0b5b
            CALL dword ptr [GetEnvironmentStringsA]
            MOV EDI,EAX
            CMP EDI,EBX
            JZ loc_006d0b97
        loc_006d0b5b:
            CMP byte ptr [EDI],BL
            MOV EAX,EDI
            JZ loc_006d0b6b
        loc_006d0b61:
            INC EAX
            CMP byte ptr [EAX],BL
            JNZ loc_006d0b61
            INC EAX
            CMP byte ptr [EAX],BL
            JNZ loc_006d0b61
        loc_006d0b6b:
            SUB EAX,EDI
            INC EAX
            MOV EBP,EAX
            PUSH EBP
            CALL crt_allocate_006c683a
            MOV ESI,EAX
            POP ECX
            CMP ESI,EBX
            JNZ loc_006d0b81
            XOR ESI,ESI
            JMP loc_006d0b8c
        loc_006d0b81:
            PUSH EBP
            PUSH EDI
            PUSH ESI
            CALL crt_move_006d3fa0
            ADD ESP,0xc
        loc_006d0b8c:
            PUSH EDI
            CALL dword ptr [FreeEnvironmentStringsA]
            MOV EAX,ESI
            JMP loc_006d0b99
        loc_006d0b97:
            XOR EAX,EAX
        loc_006d0b99:
            POP EDI
            POP ESI
            POP EBP
            POP EBX
            POP ECX
            POP ECX
            RET
    }
}

}
