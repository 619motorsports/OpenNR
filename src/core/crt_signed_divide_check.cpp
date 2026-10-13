#include "crt_integer_math.h"

#include <cassert>
#include <limits>

namespace nr2003::core {

void check_crt_signed_divide() {
    const auto minimum = std::numeric_limits<std::int64_t>::min();
    const std::int64_t values[] = {minimum, minimum + 1, -0x100000001LL, -0x100000000LL,
        -0xFFFFFFFFLL, -7, -1, 0, 1, 7, 0xFFFFFFFFLL, 0x100000000LL, 0x100000001LL,
        std::numeric_limits<std::int64_t>::max()};
    for (const auto dividend : values) {
        for (const auto divisor : values) {
            if (divisor == 0) continue;
            const auto expected = dividend == minimum && divisor == -1 ? minimum : dividend / divisor;
            assert(divide_signed64_006c6b50(dividend, divisor) == expected);
        }
    }
}

}
