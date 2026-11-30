#include "crt_x87_error.h"

#if defined(NR2003_SERVER_FOREGROUND)
#define NR2003_X87_SET_EXPONENT crt_x87_set_exponent_006cd0ad
#define NR2003_X87_DECOMPOSE crt_x87_decompose_006cd194
#define NR2003_X87_COMPARISON_ZERO crt_x87_zero_006feab8
namespace nr2003::server {
#else
#define NR2003_X87_SET_EXPONENT crt_x87_set_exponent_006cd59d
#define NR2003_X87_DECOMPOSE crt_x87_decompose_006cd684
#define NR2003_X87_COMPARISON_ZERO crt_x87_zero_006ffab8
namespace nr2003::core {
#endif

// Use the raw incoming high word but retain the initial x87 qword round trip.
__declspec(naked) double __cdecl NR2003_X87_SET_EXPONENT(double, std::int32_t) {
  __asm {
        PUSH EBP
        MOV EBP, ESP
        PUSH ECX
        PUSH ECX
        MOV EAX, dword ptr [EBP + 0x10]
        MOV ECX, dword ptr [EBP + 0xe]
        FLD qword ptr [EBP + 8]
        ADD EAX, 0x3fe
        AND CX, 0x800f
        FSTP qword ptr [EBP - 8]
        SHL EAX, 4
        OR EAX, ECX
        MOV word ptr [EBP - 2], AX
        FLD qword ptr [EBP - 8]
        LEAVE
        RET
  }
}

// /Oy- keeps the incoming cdecl qword at [EBP + 8], including its in-place
// shifts.
void __cdecl NR2003_X87_DECOMPOSE(double, std::int32_t *) {
  double result;
  std::int32_t exponent;
  std::uint16_t status;
  __asm {
        FLD qword ptr [EBP + 8]
        FCOMP qword ptr [NR2003_X87_COMPARISON_ZERO]
        FNSTSW AX
        MOV status, AX
  }

  // SAHF/JNE in the images tests only C3, set for both equal and unordered.
  if ((status & 0x4000u) != 0) {
    exponent = 0;
    __asm {
            FLDZ
            FSTP qword ptr result
    }
  }
  else {
    std::uint32_t high_word;
    __asm {
            MOV EAX, dword ptr [EBP + 0xc]
            MOV high_word, EAX
    }
    std::uint32_t denormal_fraction = 0;
    if ((high_word & 0x7ff00000u) == 0) {
      denormal_fraction = high_word & 0x000fffffu;
      if (denormal_fraction == 0) {
        __asm {
                    MOV EAX, dword ptr [EBP + 8]
                    MOV denormal_fraction, EAX
        }
      }
    }
    if (denormal_fraction != 0) {
      __asm {
                FLD qword ptr [EBP + 8]
                FCOMP qword ptr [NR2003_X87_COMPARISON_ZERO]
                FNSTSW AX
                MOV status, AX
      }
      exponent = -1021;
      do {
        __asm {
                    SHL dword ptr [EBP + 0xc], 1
                    TEST byte ptr [EBP + 0xb], 0x80
                    JZ shift_low
                    OR dword ptr [EBP + 0xc], 1
                shift_low:
                    SHL dword ptr [EBP + 8], 1
                    MOV EAX, dword ptr [EBP + 0xc]
                    MOV high_word, EAX
        }
        --exponent;
      } while ((high_word & 0x00100000u) == 0);

      __asm { AND word ptr [EBP + 0xe], 0xffef }
      if ((status & 0x0100u) != 0) { // SAHF/JAE uses C0 for the sign.
        __asm { OR byte ptr [EBP + 0xf], 0x80 }
      }
      __asm {
                FLD qword ptr [EBP + 8]
                PUSH 0
                PUSH 0
                PUSH 0
                FSTP qword ptr [ESP]
                CALL NR2003_X87_SET_EXPONENT
                FSTP qword ptr result
                ADD ESP, 0xc
      }
    } else {
      std::uint16_t upper_word;
      __asm {
                FLD qword ptr [EBP + 8]
                PUSH 0
                PUSH 0
                PUSH 0
                FSTP qword ptr [ESP]
                CALL NR2003_X87_SET_EXPONENT
                MOV AX, word ptr [EBP + 0xe]
                ADD ESP, 0xc
                FSTP qword ptr result
                MOV upper_word, AX
      }
      exponent = static_cast<std::int32_t>((upper_word >> 4) & 0x7ffu) - 0x3fe;
    }
  }

  __asm {
        MOV EAX, dword ptr [EBP + 0x10]
        MOV ECX, exponent
        FLD qword ptr result
        MOV dword ptr [EAX], ECX
  }
}
}

#undef NR2003_X87_COMPARISON_ZERO
#undef NR2003_X87_DECOMPOSE
#undef NR2003_X87_SET_EXPONENT
