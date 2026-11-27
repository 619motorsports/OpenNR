#include "crt_x87_error.h"
#include <cstring>

namespace nr2003::core {

// NR2003.exe 0x006CD59D returns the adjusted double in x87 ST0.
double __cdecl crt_x87_set_exponent_006cd59d(double value, std::int32_t exponent) {
    std::uint64_t bits{};
    std::memcpy(&bits, &value, sizeof(bits));

    const std::uint32_t adjusted = static_cast<std::uint32_t>(exponent) + 0x3feu;
    const std::uint16_t exponent_word = static_cast<std::uint16_t>(adjusted << 4);
    bits = (bits & 0x800fffffffffffffULL) |
           (static_cast<std::uint64_t>(exponent_word) << 48);

    double result{};
    std::memcpy(&result, &bits, sizeof(result));
    return result;
}

// NR2003.exe 0x006CD684, complete original body.
__declspec(naked) void __cdecl crt_x87_decompose_006cd684(double, std::int32_t*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH ECX
        PUSH ECX
        FLD qword ptr [EBP + 0x8]
        FCOMP qword ptr [crt_x87_zero_006ffab8]
        PUSH ESI
        FNSTSW AX
        SAHF
        JNZ err_006cd6a4
        FLDZ
        XOR ESI,ESI
        FSTP qword ptr [EBP + -0x8]
        JMP err_006cd73a
    err_006cd6a4:
        XOR ECX,ECX
        TEST word ptr [EBP + 0xe],0x7ff0
        JNZ err_006cd713
        TEST dword ptr [EBP + 0xc],0xfffff
        JNZ err_006cd6bc
        CMP dword ptr [EBP + 0x8],ECX
        JZ err_006cd713
    err_006cd6bc:
        FLD qword ptr [EBP + 0x8]
        FCOMP qword ptr [crt_x87_zero_006ffab8]
        MOV ESI,0xfffffc03
        FNSTSW AX
        SAHF
        JNC err_006cd6d4
        PUSH 0x1
        POP EAX
        JMP err_006cd6d6
    err_006cd6d4:
        XOR EAX,EAX
    err_006cd6d6:
        TEST byte ptr [EBP + 0xe],0x10
        JNZ err_006cd6ef
        SHL dword ptr [EBP + 0xc],0x1
        TEST byte ptr [EBP + 0xb],0x80
        JZ err_006cd6e9
        OR dword ptr [EBP + 0xc],0x1
    err_006cd6e9:
        SHL dword ptr [EBP + 0x8],0x1
        DEC ESI
        JMP err_006cd6d6
    err_006cd6ef:
        // Keep the original full-width immediate encoding: AND word ptr [EBP + 0xe],0xffef.
        _emit 0x66
        _emit 0x81
        _emit 0x65
        _emit 0x0e
        _emit 0xef
        _emit 0xff
        CMP EAX,ECX
        JZ err_006cd6fd
        OR byte ptr [EBP + 0xf],0x80
    err_006cd6fd:
        FLD qword ptr [EBP + 0x8]
        PUSH ECX
        PUSH ECX
        PUSH ECX
        FSTP qword ptr [ESP]
        CALL crt_x87_set_exponent_006cd59d
        FSTP qword ptr [EBP + -0x8]
        ADD ESP,0xc
        JMP err_006cd73a
    err_006cd713:
        FLD qword ptr [EBP + 0x8]
        PUSH ECX
        PUSH ECX
        PUSH ECX
        FSTP qword ptr [ESP]
        CALL crt_x87_set_exponent_006cd59d
        MOV EAX,dword ptr [EBP + 0xe]
        ADD ESP,0xc
        FSTP qword ptr [EBP + -0x8]
        SHR EAX,0x4
        AND AX,0x7ff
        MOVSX ESI,AX
        SUB ESI,0x3fe
    err_006cd73a:
        MOV EAX,dword ptr [EBP + 0x10]
        FLD qword ptr [EBP + -0x8]
        MOV dword ptr [EAX],ESI
        POP ESI
        LEAVE
        RET
    }
}

}

