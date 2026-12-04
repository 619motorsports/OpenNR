#include "crt_curve_math.h"

#include <cmath>

namespace nr2003::core {

// Double-precision power entry (replaces x87 _CIpow bridge).
double __cdecl crt_pow_double(double base, double exponent) {
    return std::pow(base, exponent);
}

}
