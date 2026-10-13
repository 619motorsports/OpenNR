#include "crt_stream_state.h"

namespace nr2003::core {

// NR2003.exe 0x006D2F4A through 0x006D2FA5.
__declspec(naked) std::int32_t __cdecl crt_flush_buffer_006d2f4a(CrtStream*) {
    __asm {
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0xc]
        XOR EBX,EBX
        PUSH EDI
        MOV EAX,dword ptr [ESI + 0xc]
        MOV ECX,EAX
        AND ECX,0x3
        CMP CL,0x2
        JNZ L006d2f97
        TEST AX,0x108
        JZ L006d2f97
        MOV EAX,dword ptr [ESI + 0x8]
        MOV EDI,dword ptr [ESI]
        SUB EDI,EAX
        TEST EDI,EDI
        JLE L006d2f97
        PUSH EDI
        PUSH EAX
        PUSH dword ptr [ESI + 0x10]
        CALL crt_write_descriptor_006d3dac
        ADD ESP,0xc
        CMP EAX,EDI
        JNZ L006d2f90
        MOV EAX,dword ptr [ESI + 0xc]
        TEST AL,0x80
        JZ L006d2f97
        AND AL,0xfd
        MOV dword ptr [ESI + 0xc],EAX
        JMP L006d2f97
    L006d2f90:
        OR dword ptr [ESI + 0xc],0x20
        OR EBX,0xffffffff
    L006d2f97:
        MOV EAX,dword ptr [ESI + 0x8]
        AND dword ptr [ESI + 0x4],0x0
        MOV dword ptr [ESI],EAX
        POP EDI
        MOV EAX,EBX
        POP ESI
        POP EBX
        RET
    }
}

}

