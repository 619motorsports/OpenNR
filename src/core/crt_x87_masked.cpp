#include "crt_x87_error.h"

namespace nr2003::core {

// NR2003.exe 0x006CD272, complete original body.
__declspec(naked) std::uint8_t __cdecl crt_x87_handle_masked_006cd272(std::uint32_t, double*, std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0xc
        MOV EAX,dword ptr [EBP + 0x8]
        PUSH EBX
        PUSH EDI
        MOV EDI,EAX
        AND EDI,0x1f
        PUSH 0x1
        TEST AL,0x8
        POP EBX
        JZ err_006cd29d
        TEST byte ptr [EBP + 0x10],BL
        JZ err_006cd29d
        PUSH EBX
        CALL crt_x87_raise_flags_006cd785
        POP ECX
        AND EDI,0xfffffff7
        JMP err_006cd467
    err_006cd29d:
        TEST AL,0x4
        JZ err_006cd2b7
        TEST byte ptr [EBP + 0x10],0x4
        JZ err_006cd2b7
        PUSH 0x4
        CALL crt_x87_raise_flags_006cd785
        POP ECX
        AND EDI,0xfffffffb
        JMP err_006cd467
    err_006cd2b7:
        // Keep the original register encoding: TEST BL,AL.
        _emit 0x84
        _emit 0xc3
        JZ err_006cd391
        TEST byte ptr [EBP + 0x10],0x8
        JZ err_006cd391
        PUSH 0x8
        CALL crt_x87_raise_flags_006cd785
        POP ECX
        MOV EAX,0xc00
        MOV ECX,dword ptr [EBP + 0x10]
        AND ECX,EAX
        JZ err_006cd369
        CMP ECX,0x400
        JZ err_006cd341
        CMP ECX,0x800
        JZ err_006cd319
        CMP ECX,EAX
        JNZ err_006cd389
        MOV ECX,dword ptr [EBP + 0xc]
        FLD qword ptr [ECX]
        FCOMP qword ptr [crt_x87_zero_006ffab8]
        FLD qword ptr [crt_x87_maximum_0075d570]
        FNSTSW AX
        SAHF
        JA err_006cd311
        FCHS
    err_006cd311:
        FSTP qword ptr [EBP + -0xc]
        FLD qword ptr [EBP + -0xc]
        JMP err_006cd387
    err_006cd319:
        MOV ECX,dword ptr [EBP + 0xc]
        FLD qword ptr [ECX]
        FCOMP qword ptr [crt_x87_zero_006ffab8]
        FNSTSW AX
        SAHF
        JBE err_006cd331
        FLD qword ptr [crt_x87_infinity_0075d560]
        JMP err_006cd339
    err_006cd331:
        FLD qword ptr [crt_x87_maximum_0075d570]
        FCHS
    err_006cd339:
        FSTP qword ptr [EBP + -0xc]
        FLD qword ptr [EBP + -0xc]
        JMP err_006cd387
    err_006cd341:
        MOV ECX,dword ptr [EBP + 0xc]
        FLD qword ptr [ECX]
        FCOMP qword ptr [crt_x87_zero_006ffab8]
        FNSTSW AX
        SAHF
        JBE err_006cd359
        FLD qword ptr [crt_x87_maximum_0075d570]
        JMP err_006cd361
    err_006cd359:
        FLD qword ptr [crt_x87_infinity_0075d560]
        FCHS
    err_006cd361:
        FSTP qword ptr [EBP + -0xc]
        FLD qword ptr [EBP + -0xc]
        JMP err_006cd387
    err_006cd369:
        MOV ECX,dword ptr [EBP + 0xc]
        FLD qword ptr [ECX]
        FCOMP qword ptr [crt_x87_zero_006ffab8]
        FLD qword ptr [crt_x87_infinity_0075d560]
        FNSTSW AX
        SAHF
        JA err_006cd381
        FCHS
    err_006cd381:
        FSTP qword ptr [EBP + -0xc]
        FLD qword ptr [EBP + -0xc]
    err_006cd387:
        FSTP qword ptr [ECX]
    err_006cd389:
        AND EDI,0xfffffffe
        JMP err_006cd467
    err_006cd391:
        TEST AL,0x2
        JZ err_006cd467
        TEST byte ptr [EBP + 0x10],0x10
        JZ err_006cd467
        PUSH ESI
        XOR ESI,ESI
        TEST AL,0x10
        JZ err_006cd3ac
        MOV ESI,EBX
    err_006cd3ac:
        MOV EAX,dword ptr [EBP + 0xc]
        FLD qword ptr [EAX]
        FSTP qword ptr [EBP + -0xc]
        FLD qword ptr [EBP + -0xc]
        FCOMP qword ptr [crt_x87_zero_006ffab8]
        FNSTSW AX
        SAHF
        JZ err_006cd455
        FLD qword ptr [EBP + -0xc]
        LEA EAX,[EBP + -0x4]
        PUSH EAX
        PUSH ECX
        PUSH ECX
        FSTP qword ptr [ESP]
        CALL crt_x87_decompose_006cd684
        MOV EAX,dword ptr [EBP + -0x4]
        ADD ESP,0xc
        FSTP qword ptr [EBP + -0xc]
        LEA ECX,[EAX + 0xfffffa00]
        CMP ECX,0xfffffbce
        JGE err_006cd3f7
        FLDZ
        MOV ESI,EBX
        FSTP qword ptr [EBP + -0xc]
        JMP err_006cd44b
    err_006cd3f7:
        FLD qword ptr [EBP + -0xc]
        FCOMP qword ptr [crt_x87_zero_006ffab8]
        FNSTSW AX
        SAHF
        JNC err_006cd409
        MOV EDX,EBX
        JMP err_006cd40b
    err_006cd409:
        XOR EDX,EDX
    err_006cd40b:
        MOV AL,byte ptr [EBP + -0x6]
        AND EAX,0xf
        OR AL,0x10
        MOV word ptr [EBP + -0x6],AX
        MOV EAX,0xfffffc03
        CMP ECX,EAX
        JGE err_006cd43f
        SUB EAX,ECX
    err_006cd422:
        TEST byte ptr [EBP + -0xc],BL
        JZ err_006cd42d
        TEST ESI,ESI
        JNZ err_006cd42d
        MOV ESI,EBX
    err_006cd42d:
        SHR dword ptr [EBP + -0xc],0x1
        TEST byte ptr [EBP + -0x8],BL
        JZ err_006cd439
        OR byte ptr [EBP + -0x9],0x80
    err_006cd439:
        SHR dword ptr [EBP + -0x8],0x1
        DEC EAX
        JNZ err_006cd422
    err_006cd43f:
        TEST EDX,EDX
        JZ err_006cd44b
        FLD qword ptr [EBP + -0xc]
        FCHS
        FSTP qword ptr [EBP + -0xc]
    err_006cd44b:
        FLD qword ptr [EBP + -0xc]
        MOV EAX,dword ptr [EBP + 0xc]
        FSTP qword ptr [EAX]
        JMP err_006cd457
    err_006cd455:
        MOV ESI,EBX
    err_006cd457:
        TEST ESI,ESI
        POP ESI
        JZ err_006cd464
        PUSH 0x10
        CALL crt_x87_raise_flags_006cd785
        POP ECX
    err_006cd464:
        AND EDI,0xfffffffd
    err_006cd467:
        TEST byte ptr [EBP + 0x8],0x10
        JZ err_006cd47e
        TEST byte ptr [EBP + 0x10],0x20
        JZ err_006cd47e
        PUSH 0x20
        CALL crt_x87_raise_flags_006cd785
        POP ECX
        AND EDI,0xffffffef
    err_006cd47e:
        XOR EAX,EAX
        TEST EDI,EDI
        POP EDI
        POP EBX
        SETZ AL
        LEAVE
        RET
    }
}

// NR2003.exe 0x006CD785, complete original body.
__declspec(naked) void __cdecl crt_x87_raise_flags_006cd785(std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH ECX
        PUSH ECX
        MOV CL,byte ptr [EBP + 0x8]
        TEST CL,0x1
        JZ err_006cd79c
        FLD tbyte ptr [crt_x87_large_0075d588]
        FISTP dword ptr [EBP + 0x8]
        WAIT
    err_006cd79c:
        TEST CL,0x8
        JZ err_006cd7b1
        FSTSW AX
        FLD tbyte ptr [crt_x87_large_0075d588]
        FSTP qword ptr [EBP + -0x8]
        WAIT
        FSTSW AX
    err_006cd7b1:
        TEST CL,0x10
        JZ err_006cd7c0
        FLD tbyte ptr [crt_x87_tiny_0075d594]
        FSTP qword ptr [EBP + -0x8]
        WAIT
    err_006cd7c0:
        TEST CL,0x4
        JZ err_006cd7ce
        FLDZ
        FLD1
        FDIVRP ST(1),ST(0)
        FSTP ST(0)
        WAIT
    err_006cd7ce:
        TEST CL,0x20
        JZ err_006cd7d9
        FLDPI
        FSTP qword ptr [EBP + -0x8]
        WAIT
    err_006cd7d9:
        LEAVE
        RET
    }
}

}

