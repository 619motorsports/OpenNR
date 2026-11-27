#include "crt_integer_math.h"

#include <cassert>
#include <cstdint>
#include <windows.h>

namespace nr2003::core {
namespace {

bool catches_divide_by_zero() {
    __try {
        (void)divide_unsigned64_006c6980(1, 0);
    } __except (GetExceptionCode() == EXCEPTION_INT_DIVIDE_BY_ZERO) {
        return true;
    }
    return false;
}

}

void check_crt_unsigned_divide() {
    const std::uint64_t values[] = {
        0, 1, 0xffffffffULL, 0x100000000ULL, 0x100000001ULL,
        0x7fffffffffffffffULL, 0x8000000000000000ULL,
        0xffffffff00000000ULL, 0xfffffffffffffffeULL, 0xffffffffffffffffULL};
    for (const auto dividend : values) {
        for (const auto divisor : values) {
            if (divisor != 0)
                assert(divide_unsigned64_006c6980(dividend, divisor) == dividend / divisor);
        }
    }
    assert(catches_divide_by_zero());
}

}
