#include "crt_float_producer.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_multiply_extended_006d940a(void*, const void*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0x24
        PUSH EBX
        MOV EBX,dword ptr [EBP + 0xc]
        PUSH ESI
        MOV ESI,dword ptr [EBP + 0x8]
        MOV CX,word ptr [EBX + 0xa]
        XOR EAX,EAX
        PUSH EDI
        MOV dword ptr [EBP + -0x14],EAX
        MOV dword ptr [EBP + -0x24],EAX
        MOV dword ptr [EBP + -0x20],EAX
        MOV dword ptr [EBP + -0x1c],EAX
        MOV AX,word ptr [ESI + 0xa]
        MOV EDI,ECX
        MOV EDX,0x7fff
        XOR EDI,EAX
        AND EAX,EDX
        AND ECX,EDX
        AND EDI,0x8000
        CMP AX,0x7fff
        LEA EDX,[ECX + EAX]
        MOV dword ptr [EBP + 0x8],EDX
        JNC producer_006d960a
        CMP CX,0x7fff
        JNC producer_006d960a
        CMP DX,0xbffd
        JA producer_006d960a
        CMP DX,0x3fbf
        JA producer_006d9473
        XOR EAX,EAX
        JMP producer_006d94ad
    producer_006d9473:
        TEST AX,AX
        MOV EDX,0x7fffffff
        JNZ producer_006d9495
        INC dword ptr [EBP + 0x8]
        TEST dword ptr [ESI + 0x8],EDX
        JNZ producer_006d9495
        XOR EAX,EAX
        CMP dword ptr [ESI + 0x4],EAX
        JNZ producer_006d9497
        CMP dword ptr [ESI],EAX
        JNZ producer_006d9497
        JMP producer_006d9604
    producer_006d9495:
        XOR EAX,EAX
    producer_006d9497:
        CMP CX,AX
        JNZ producer_006d94ba
        INC dword ptr [EBP + 0x8]
        TEST dword ptr [EBX + 0x8],EDX
        JNZ producer_006d94ba
        CMP dword ptr [EBX + 0x4],EAX
        JNZ producer_006d94ba
        CMP dword ptr [EBX],EAX
        JNZ producer_006d94ba
    producer_006d94ad:
        MOV dword ptr [ESI + 0x8],EAX
        MOV dword ptr [ESI + 0x4],EAX
        MOV dword ptr [ESI],EAX
        JMP producer_006d9625
    producer_006d94ba:
        MOV dword ptr [EBP + -0x10],EAX
        LEA EAX,[EBP + -0x20]
        MOV dword ptr [EBP + -0x4],EAX
        MOV dword ptr [EBP + 0xc],0x5
    producer_006d94ca:
        MOV EAX,dword ptr [EBP + -0x10]
        ADD EAX,EAX
        CMP dword ptr [EBP + 0xc],0x0
        JLE producer_006d951e
        ADD EAX,ESI
        LEA ECX,[EBX + 0x8]
        MOV dword ptr [EBP + -0x8],EAX
        MOV EAX,dword ptr [EBP + 0xc]
        MOV dword ptr [EBP + -0xc],ECX
        MOV dword ptr [EBP + -0x18],EAX
    producer_006d94e6:
        MOV EAX,dword ptr [EBP + -0x8]
        MOV ECX,dword ptr [EBP + -0xc]
        MOVZX EAX,word ptr [EAX]
        MOVZX ECX,word ptr [ECX]
        IMUL EAX,ECX
        MOV ECX,dword ptr [EBP + -0x4]
        ADD ECX,-0x4
        PUSH ECX
        PUSH EAX
        PUSH dword ptr [ECX]
        CALL crt_add_mantissa_word_006d8546
        ADD ESP,0xc
        TEST EAX,EAX
        JZ producer_006d9511
        MOV EAX,dword ptr [EBP + -0x4]
        INC word ptr [EAX]
    producer_006d9511:
        ADD dword ptr [EBP + -0x8],0x2
        SUB dword ptr [EBP + -0xc],0x2
        DEC dword ptr [EBP + -0x18]
        JNZ producer_006d94e6
    producer_006d951e:
        ADD dword ptr [EBP + -0x4],0x2
        INC dword ptr [EBP + -0x10]
        DEC dword ptr [EBP + 0xc]
        CMP dword ptr [EBP + 0xc],0x0
        JG producer_006d94ca
        ADD dword ptr [EBP + 0x8],0xc002
        CMP word ptr [EBP + 0x8],0x0
        JLE producer_006d9561
    producer_006d953c:
        TEST byte ptr [EBP + -0x19],0x80
        JNZ producer_006d955a
        LEA EAX,[EBP + -0x24]
        PUSH EAX
        CALL crt_shift_extended_left_006d85c5
        ADD dword ptr [EBP + 0x8],0xffff
        POP ECX
        CMP word ptr [EBP + 0x8],0x0
        JG producer_006d953c
    producer_006d955a:
        CMP word ptr [EBP + 0x8],0x0
        JG producer_006d959a
    producer_006d9561:
        ADD dword ptr [EBP + 0x8],0xffff
        CMP word ptr [EBP + 0x8],0x0
        JGE producer_006d959a
        MOVSX EAX,word ptr [EBP + 0x8]
        NEG EAX
        ADD dword ptr [EBP + 0x8],EAX
        MOV EBX,EAX
    producer_006d957a:
        TEST byte ptr [EBP + -0x24],0x1
        JZ producer_006d9583
        INC dword ptr [EBP + -0x14]
    producer_006d9583:
        LEA EAX,[EBP + -0x24]
        PUSH EAX
        CALL crt_shift_extended_right_006d85f3
        DEC EBX
        POP ECX
        JNZ producer_006d957a
        CMP dword ptr [EBP + -0x14],0x0
        JZ producer_006d959a
        OR byte ptr [EBP + -0x24],0x1
    producer_006d959a:
        CMP word ptr [EBP + -0x24],0x8000
        JA producer_006d95b1
        MOV EAX,dword ptr [EBP + -0x24]
        AND EAX,0x1ffff
        CMP EAX,0x18000
        JNZ producer_006d95e6
    producer_006d95b1:
        CMP dword ptr [EBP + -0x22],-0x1
        JNZ producer_006d95e3
        AND dword ptr [EBP + -0x22],0x0
        CMP dword ptr [EBP + -0x1e],-0x1
        JNZ producer_006d95de
        AND dword ptr [EBP + -0x1e],0x0
        // Retain the original full-width immediate instead of MASM's short form.
        _emit 0x66
        _emit 0x81
        _emit 0x7D
        _emit 0xE6
        _emit 0xFF
        _emit 0xFF
        JNZ producer_006d95d8
        INC dword ptr [EBP + 0x8]
        MOV word ptr [EBP + -0x1a],0x8000
        JMP producer_006d95e6
    producer_006d95d8:
        INC word ptr [EBP + -0x1a]
        JMP producer_006d95e6
    producer_006d95de:
        INC dword ptr [EBP + -0x1e]
        JMP producer_006d95e6
    producer_006d95e3:
        INC dword ptr [EBP + -0x22]
    producer_006d95e6:
        MOV EAX,dword ptr [EBP + 0x8]
        CMP AX,0x7fff
        JNC producer_006d960a
        MOV CX,word ptr [EBP + -0x22]
        OR EAX,EDI
        MOV word ptr [ESI],CX
        MOV ECX,dword ptr [EBP + -0x20]
        MOV dword ptr [ESI + 0x2],ECX
        MOV ECX,dword ptr [EBP + -0x1c]
        MOV dword ptr [ESI + 0x6],ECX
    producer_006d9604:
        MOV word ptr [ESI + 0xa],AX
        JMP producer_006d9625
    producer_006d960a:
        NEG DI
        SBB EDI,EDI
        AND dword ptr [ESI + 0x4],0x0
        AND EDI,0x80000000
        ADD EDI,0x7fff8000
        AND dword ptr [ESI],0x0
        MOV dword ptr [ESI + 0x8],EDI
    producer_006d9625:
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        RET
    }
}

}
