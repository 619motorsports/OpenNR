#include "crt_curve_math.h"

namespace nr2003::core {

// ABI bridge only. The original intrinsic consumes base in ST1 and exponent in ST0.
double __cdecl crt_pow_double(double base, double exponent) {
    double result;
    __asm {
        fld base
        fld exponent
        call crt_x87_pow_006c5c40
        fstp result
    }
    return result;
}

}
