#include "crt_curve_math.h"

#if !defined(NR2003_SERVER_FOREGROUND)
#include "task_clock_math.h"

#include <cstring>

namespace nr2003::core {

// NR2003.exe 006CD62A..006CD683.
std::int32_t __cdecl crt_special_type_006cd62a(double value) {
    std::uint64_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    const auto high = static_cast<std::uint32_t>(bits >> 32);
    const auto low = static_cast<std::uint32_t>(bits);
    if (high == 0x7FF00000 && low == 0) return 1;
    if (high == 0xFFF00000 && low == 0) return 2;
    if ((high & 0x7FF80000) == 0x7FF80000) return 3;
    if ((high & 0x7FF80000) == 0x7FF00000 && ((high & 0x7FFFF) || low)) return 4;
    return 0;
}

// NR2003.exe 006C75E6..006C7606.
double __cdecl crt_copy_sign_006c75e6(double number, double sign) {
    std::uint64_t magnitude, sign_bits;
    std::memcpy(&magnitude, &number, sizeof(magnitude));
    std::memcpy(&sign_bits, &sign, sizeof(sign_bits));
    magnitude = (magnitude & 0x7FFFFFFFFFFFFFFFULL) | (sign_bits & 0x8000000000000000ULL);
    std::memcpy(&number, &magnitude, sizeof(number));
    return number;
}

// NR2003.exe 006CD58B..006CD59C. FRNDINT uses the live x87 control word.
double __cdecl crt_round_x87_006cd58b(double value) {
    double result;
    __asm {
        fld value
        frndint
        fstp result
    }
    return result;
}

// ABI bridge only. The recovered conversion consumes ST0 and returns EDX:EAX.
std::int64_t __cdecl crt_ftol_double(double value) {
    std::int64_t result;
    __asm {
        fld value
        call _ftol
        mov dword ptr result, eax
        mov dword ptr result[4], edx
    }
    return result;
}

}
#else

namespace nr2003::server {

// server.exe 006CD09B..006CD0AC: round under the live control word, then reload the qword result.
__declspec(naked) double __cdecl crt_round_x87_006cd09b(double) {
    __asm {
        PUSH EBP
        MOV EBP, ESP
        PUSH ECX
        PUSH ECX
        FLD qword ptr [EBP + 0x8]
        FRNDINT
        FSTP qword ptr [EBP - 0x8]
        FLD qword ptr [EBP - 0x8]
        LEAVE
        RET
    }
}

// server.exe 006CD13A..006CD193: classify the incoming binary64 words without an x87 load.
__declspec(naked) std::int32_t __cdecl crt_special_type_006cd13a(double) {
    __asm {
        PUSH EBP
        MOV EBP, ESP
        XOR EDX, EDX
        CMP dword ptr [EBP + 0xc], 0x7ff00000
        JNE check_negative_infinity
        CMP dword ptr [EBP + 0x8], EDX
        JNE check_nan
        PUSH 1
        JMP return_class
    check_negative_infinity:
        CMP dword ptr [EBP + 0xc], 0xfff00000
        JNE check_nan
        CMP dword ptr [EBP + 0x8], EDX
        JNE check_nan
        PUSH 2
        JMP return_class
    check_nan:
        MOV ECX, dword ptr [EBP + 0xe]
        MOV EAX, 0x7ff8
        AND ECX, EAX
        CMP CX, AX
        JNE check_signaling_nan
        PUSH 3
        JMP return_class
    check_signaling_nan:
        CMP CX, 0x7ff0
        JNE return_ordinary
        TEST dword ptr [EBP + 0xc], 0x7ffff
        JNE signaling_nan
        CMP dword ptr [EBP + 0x8], EDX
        JE return_ordinary
    signaling_nan:
        PUSH 4
    return_class:
        POP EAX
        POP EBP
        RET
    return_ordinary:
        XOR EAX, EAX
        POP EBP
        RET
    }
}

}
#endif
