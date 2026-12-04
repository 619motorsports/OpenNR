#include "crt_pow.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include <cstring>

namespace nr2003::server {

// Server 006C7510..006C75A1: cdecl qword argument; ambient x87 depth is unchanged.
__declspec(naked) std::int32_t __cdecl crt_fpclass_006c7510(double) {
    __asm {
        PUSH EBP
        MOV EBP, ESP
        MOV EAX, dword ptr [EBP + 0xe]
        MOV ECX, 0x7ff0
        MOV EDX, EAX
        AND EDX, ECX
        CMP DX, CX
        JNE classify_finite
        FLD qword ptr [EBP + 8]
        PUSH ECX
        PUSH ECX
        FSTP qword ptr [ESP]
        CALL crt_special_type_006cd13a
        POP ECX
        DEC EAX
        POP ECX
        JE classify_positive_infinity
        DEC EAX
        JE classify_negative_infinity
        DEC EAX
        JE classify_quiet_nan
        PUSH 1
    classify_special_done:
        POP EAX
        POP EBP
        RET
    classify_quiet_nan:
        PUSH 2
        JMP classify_special_done
    classify_negative_infinity:
        PUSH 4
        JMP classify_special_done
    classify_positive_infinity:
        MOV EAX, 0x200
        POP EBP
        RET
    classify_finite:
        AND EAX, 0x8000
        TEST DX, DX
        MOV ECX, EAX
        JNE classify_compare_zero
        TEST dword ptr [EBP + 0xc], 0xfffff
        JNE classify_denormal
        CMP dword ptr [EBP + 8], 0
        JE classify_compare_zero
    classify_denormal:
        MOV EAX, ECX
        NEG EAX
        SBB EAX, EAX
        AND AL, 0x90
        ADD EAX, 0x80
        POP EBP
        RET
    classify_compare_zero:
        FLD qword ptr [EBP + 8]
        FCOMP qword ptr [crt_x87_zero_006feab8]
        FNSTSW AX
        SAHF
        MOV EAX, ECX
        JNE classify_normal
        NEG EAX
        SBB EAX, EAX
        AND AL, 0xe0
        ADD EAX, 0x40
        POP EBP
        RET
    classify_normal:
        NEG EAX
        SBB EAX, EAX
        AND AL, 8
        ADD EAX, 0x100
        POP EBP
        RET
    }
}

// Server 006CFC4C..006CFCB0: preserve both rounding round trips and the
// in-place write of the halved value to the incoming cdecl argument slot.
__declspec(naked) std::int32_t __cdecl crt_pow_parity_006cfc4c(double) {
    __asm {
        PUSH EBP
        MOV EBP, ESP
        PUSH ECX
        PUSH ECX
        FLD qword ptr [EBP + 8]
        PUSH ECX
        PUSH ECX
        FSTP qword ptr [ESP]
        CALL crt_fpclass_006c7510
        POP ECX
        TEST AL, 0x90
        POP ECX
        JNE parity_not_integer
        FLD qword ptr [EBP + 8]
        PUSH ECX
        PUSH ECX
        FSTP qword ptr [ESP]
        CALL crt_round_x87_006cd09b
        FSTP qword ptr [EBP - 8]
        FLD qword ptr [EBP - 8]
        FCOMP qword ptr [EBP + 8]
        POP ECX
        POP ECX
        FNSTSW AX
        SAHF
        // ZF reflects C3, so unordered compares follow the equal path.
        JNE parity_not_integer
        FLD qword ptr [EBP + 8]
        FDIV qword ptr [crt_pow_two_006fefc8]
        PUSH ECX
        PUSH ECX
        FSTP qword ptr [EBP + 8]
        FLD qword ptr [EBP + 8]
        FSTP qword ptr [ESP]
        CALL crt_round_x87_006cd09b
        FCOMP qword ptr [EBP + 8]
        POP ECX
        POP ECX
        FNSTSW AX
        SAHF
        JNE parity_odd
        PUSH 2
        JMP parity_done
    parity_odd:
        PUSH 1
    parity_done:
        POP EAX
        LEAVE
        RET
    parity_not_integer:
        XOR EAX, EAX
        LEAVE
        RET
    }
}

#pragma optimize("y", off)

// Server 006CFB1C..006CFC4B. Keep the physical cdecl frame: the
// negative-infinity path overwrites its incoming exponent slot.
__declspec(noinline) std::int32_t __cdecl crt_pow_special_006cfb1c(
        double base, double exponent, double*) {
    constexpr std::uint64_t positive_infinity_bits = 0x7ff0000000000000ull;
    constexpr std::uint64_t negative_infinity_bits = 0xfff0000000000000ull;
    constexpr std::uint16_t carry = 0x0100;
    constexpr std::uint16_t carry_or_zero = 0x4100;

    double absolute_base;
    __asm {
        FLD qword ptr [EBP + 8]
        FCOMP qword ptr [crt_x87_zero_006feab8]
        FLD qword ptr [EBP + 8]
        FNSTSW AX
        SAHF
        JAE absolute_ready
        FCHS
    absolute_ready:
        FSTP qword ptr absolute_base
    }

    std::uint64_t exponent_bits;
    std::memcpy(&exponent_bits, &exponent, sizeof(exponent_bits));
    std::uint16_t status;
    if (exponent_bits == positive_infinity_bits || exponent_bits == negative_infinity_bits) {
        __asm {
            FLD qword ptr absolute_base
            FCOMP qword ptr [crt_fdiv_limit_006fea70]
            FNSTSW AX
            MOV status, AX
        }
        const bool above = (status & carry_or_zero) == 0;
        if (!above) {
            // JB accepts unordered. Repeat the native compare before testing C0.
            __asm {
                FLD qword ptr absolute_base
                FCOMP qword ptr [crt_fdiv_limit_006fea70]
                FNSTSW AX
                MOV status, AX
            }
            if ((status & carry) == 0) {
                __asm {
                    FLD qword ptr [crt_modf_nan_0075c5d8]
                    MOV EAX, dword ptr [EBP + 0x18]
                    FSTP qword ptr [EAX]
                }
                return 1;
            }
        }
        if (above == (exponent_bits == positive_infinity_bits)) goto store_infinity;
        goto store_zero;
    }

    {
        std::uint64_t base_bits;
        std::memcpy(&base_bits, &base, sizeof(base_bits));
        if (base_bits == positive_infinity_bits) {
            __asm {
                FLD qword ptr [EBP + 0x10]
                FCOMP qword ptr [crt_x87_zero_006feab8]
                FNSTSW AX
                MOV status, AX
            }
            if ((status & carry_or_zero) == 0) goto store_infinity;
            __asm {
                FLD qword ptr [EBP + 0x10]
                FCOMP qword ptr [crt_x87_zero_006feab8]
                FNSTSW AX
                MOV status, AX
            }
            if ((status & carry) != 0) goto store_zero;
            goto store_one;
        }
        if (base_bits != negative_infinity_bits) return 0;

        // Keep parity in ECX so a compiler spill cannot alias the exponent slot.
        __asm {
            FLD qword ptr [EBP + 0x10]
            PUSH ECX
            PUSH ECX
            FSTP qword ptr [ESP]
            CALL crt_pow_parity_006cfc4c
            FLD qword ptr [EBP + 0x10]
            FCOMP qword ptr [crt_x87_zero_006feab8]
            POP ECX
            POP ECX
            MOV ECX, EAX
            FNSTSW AX
            SAHF
            JBE negative_base_nonpositive
            FLD qword ptr [crt_x87_infinity_0075c5d0]
            CMP ECX, 1
            JNE infinity_ready
            FCHS
        infinity_ready:
            FSTP qword ptr [EBP + 0x10]
            FLD qword ptr [EBP + 0x10]
            JMP negative_base_store
        negative_base_nonpositive:
            FLD qword ptr [EBP + 0x10]
            FCOMP qword ptr [crt_x87_zero_006feab8]
            FNSTSW AX
            SAHF
            JAE negative_base_zero_exponent
            CMP ECX, 1
            JNE positive_zero
            FLD qword ptr [crt_pow_negative_zero_0075c5f0]
            JMP signed_zero_ready
        positive_zero:
            FLDZ
        signed_zero_ready:
            FSTP qword ptr [EBP + 0x10]
            FLD qword ptr [EBP + 0x10]
            JMP negative_base_store
        negative_base_zero_exponent:
            FLD1
        negative_base_store:
            MOV EAX, dword ptr [EBP + 0x18]
            FSTP qword ptr [EAX]
        }
        return 0;
    }

store_infinity:
    __asm {
        FLD qword ptr [crt_x87_infinity_0075c5d0]
        MOV EAX, dword ptr [EBP + 0x18]
        FSTP qword ptr [EAX]
    }
    return 0;
store_zero:
    __asm {
        FLDZ
        MOV EAX, dword ptr [EBP + 0x18]
        FSTP qword ptr [EAX]
    }
    return 0;
store_one:
    __asm {
        FLD1
        MOV EAX, dword ptr [EBP + 0x18]
        FSTP qword ptr [EAX]
    }
    return 0;
}
#pragma optimize("y", on)

}
#else
#include "crt_math_startup.h"
#include <cstring>

namespace nr2003::core {
namespace {

std::uint16_t compare_status(double left, double right) {
    std::uint16_t status;
    __asm {
        fld left
        fcomp right
        fnstsw ax
        mov status, ax
    }
    return status;
}

double load_store(double value) {
    __asm {
        fld value
        fstp value
    }
    return value;
}

double negate(double value) {
    __asm {
        fld value
        fchs
        fstp value
    }
    return value;
}

}

// NR2003.exe 006C7A00..006C7A91, recovered _fpclass.
std::int32_t __cdecl crt_fpclass_006c7a00(double value) {
    std::uint32_t words[2];
    std::memcpy(words, &value, sizeof(value));
    const auto high = words[1];
    const bool negative = (high & 0x80000000) != 0;
    if ((high & 0x7ff00000) == 0x7ff00000) {
        // The original load/store quiets signaling NaNs before classification.
        switch (crt_special_type_006cd62a(load_store(value))) {
        case 1: return 0x200;
        case 2: return 4;
        case 3: return 2;
        default: return 1;
        }
    }
    if ((high & 0x7ff00000) == 0 && ((high & 0xfffff) != 0 || words[0] != 0))
        return negative ? 0x10 : 0x80;
    if ((compare_status(value, 0.0) & 0x4000) != 0) return negative ? 0x20 : 0x40;
    return negative ? 8 : 0x100;
}

// NR2003.exe 006D013C..006D01A0, ordinary CRT integer-parity helper.
std::int32_t __cdecl crt_pow_parity_006d013c(double value) {
    if ((crt_fpclass_006c7a00(load_store(value)) & 0x90) != 0) return 0;
    const auto rounded = crt_round_x87_006cd58b(load_store(value));
    // Original JNZ accepts unordered comparisons, not only equal finite values.
    if ((compare_status(rounded, value) & 0x4000) == 0) return 0;
    __asm {
        fld value
        fdiv qword ptr [crt_pow_two_006fffc8]
        fstp value
    }
    const auto half_rounded = crt_round_x87_006cd58b(load_store(value));
    return (compare_status(half_rounded, value) & 0x4000) != 0 ? 2 : 1;
}

// NR2003.exe 006D000C..006D013B, ordinary CRT power special-case helper.
std::int32_t __cdecl crt_pow_special_006d000c(double base, double exponent, double* output) {
    const auto base_status = compare_status(base, 0.0);
    const auto absolute_base = (base_status & 0x100) != 0 ? negate(base) : load_store(base);
    std::uint32_t base_words[2], exponent_words[2];
    std::memcpy(base_words, &base, sizeof(base));
    std::memcpy(exponent_words, &exponent, sizeof(exponent));
    const auto infinity_value = [] {
        double infinity;
        std::memcpy(&infinity, crt_x87_infinity_0075d560, sizeof(infinity));
        return infinity;
    };
    if (exponent_words[0] == 0 &&
        (exponent_words[1] == 0x7ff00000 || exponent_words[1] == 0xfff00000)) {
        const bool above = (compare_status(absolute_base, crt_fdiv_limit_006ffa70) & 0x4100) == 0;
        if (above) {
            *output = exponent_words[1] == 0x7ff00000 ? load_store(infinity_value()) : 0.0;
            return 0;
        }
        const bool below = (compare_status(absolute_base, crt_fdiv_limit_006ffa70) & 0x100) != 0;
        if (below) {
            *output = exponent_words[1] == 0x7ff00000 ? 0.0 : load_store(infinity_value());
            return 0;
        }
        *output = load_store(crt_modf_nan_0075d568);
        return 1;
    }
    if (base_words[0] != 0 ||
        (base_words[1] != 0x7ff00000 && base_words[1] != 0xfff00000)) return 0;
    const auto parity = base_words[1] == 0xfff00000 ? crt_pow_parity_006d013c(load_store(exponent)) : 0;
    const auto status = compare_status(exponent, 0.0);
    if ((status & 0x4100) == 0) {
        const auto infinity = infinity_value();
        *output = parity == 1 ? negate(infinity) : load_store(infinity);
    } else if ((compare_status(exponent, 0.0) & 0x100) != 0) {
        *output = parity == 1 ? load_store(crt_pow_negative_zero_0075d580) : 0.0;
    } else {
        *output = 1.0;
    }
    return 0;
}

}
#endif
