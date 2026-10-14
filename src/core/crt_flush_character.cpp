#include "crt_formatted_output.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl crt_flush_character_006cc4ac(std::int32_t, CrtStream*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [EBP + 0xc]
        MOV EAX,dword ptr [ESI + 0xc]
        MOV EBX,dword ptr [ESI + 0x10]
        TEST AL,0x82
        JZ output_006cc5b8
        TEST AL,0x40
        JNZ output_006cc5b8
        TEST AL,0x1
        JZ output_006cc4e4
        AND dword ptr [ESI + 0x4],0x0
        TEST AL,0x10
        JZ output_006cc5b8
        MOV ECX,dword ptr [ESI + 0x8]
        AND AL,0xfe
        MOV dword ptr [ESI],ECX
        MOV dword ptr [ESI + 0xc],EAX
    output_006cc4e4:
        MOV EAX,dword ptr [ESI + 0xc]
        AND dword ptr [ESI + 0x4],0x0
        AND dword ptr [EBP + 0xc],0x0
        AND AL,0xef
        OR AL,0x2
        TEST AX,0x10c
        MOV dword ptr [ESI + 0xc],EAX
        JNZ output_006cc51e
        CMP ESI,offset crt_static_streams_0075cc90 + 0x20
        JZ output_006cc50c
        CMP ESI,offset crt_static_streams_0075cc90 + 0x40
        JNZ output_006cc517
    output_006cc50c:
        PUSH EBX
        CALL crt_descriptor_is_tty_006d711b
        TEST EAX,EAX
        POP ECX
        JNZ output_006cc51e
    output_006cc517:
        PUSH ESI
        CALL crt_allocate_stream_buffer_006d646f
        POP ECX
    output_006cc51e:
        TEST word ptr [ESI + 0xc],0x108
        PUSH EDI
        JZ output_006cc58e
        MOV EAX,dword ptr [ESI + 0x8]
        MOV EDI,dword ptr [ESI]
        SUB EDI,EAX
        LEA ECX,[EAX + 0x1]
        MOV dword ptr [ESI],ECX
        MOV ECX,dword ptr [ESI + 0x18]
        DEC ECX
        TEST EDI,EDI
        MOV dword ptr [ESI + 0x4],ECX
        JLE output_006cc54e
        PUSH EDI
        PUSH EAX
        PUSH EBX
        CALL crt_write_descriptor_006d3dac
        ADD ESP,0xc
        MOV dword ptr [EBP + 0xc],EAX
        JMP output_006cc584
    output_006cc54e:
        CMP EBX,-0x1
        JZ output_006cc56c
        MOV ECX,EBX
        MOV EAX,EBX
        SAR ECX,0x5
        AND EAX,0x1f
        MOV ECX,dword ptr [ECX*4 + crt_descriptor_blocks_00faeb80]
        LEA EAX,[EAX + EAX*8]
        LEA EAX,[ECX + EAX*4]
        JMP output_006cc571
    output_006cc56c:
        MOV EAX,offset crt_bad_descriptor_0075da60
    output_006cc571:
        TEST byte ptr [EAX + 0x4],0x20
        JZ output_006cc584
        PUSH 0x2
        PUSH 0x0
        PUSH EBX
        CALL crt_seek_descriptor_006d46fa
        ADD ESP,0xc
    output_006cc584:
        MOV EAX,dword ptr [ESI + 0x8]
        MOV CL,byte ptr [EBP + 0x8]
        MOV byte ptr [EAX],CL
        JMP output_006cc5a2
    output_006cc58e:
        PUSH 0x1
        LEA EAX,[EBP + 0x8]
        POP EDI
        PUSH EDI
        PUSH EAX
        PUSH EBX
        CALL crt_write_descriptor_006d3dac
        ADD ESP,0xc
        MOV dword ptr [EBP + 0xc],EAX
    output_006cc5a2:
        CMP dword ptr [EBP + 0xc],EDI
        POP EDI
        JZ output_006cc5ae
        OR dword ptr [ESI + 0xc],0x20
        JMP output_006cc5bd
    output_006cc5ae:
        MOV EAX,dword ptr [EBP + 0x8]
        AND EAX,0xff
        JMP output_006cc5c0
    output_006cc5b8:
        OR AL,0x20
        MOV dword ptr [ESI + 0xc],EAX
    output_006cc5bd:
        OR EAX,0xffffffff
    output_006cc5c0:
        POP ESI
        POP EBX
        POP EBP
        RET
    }
}

}
