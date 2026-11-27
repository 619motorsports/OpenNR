#include "crt_integer_math.h"

#include <cassert>
#include <limits>

namespace nr2003::core {

void check_crt_unsigned_multiply() {
    const std::uint64_t values[] = {
        0, 1, 0xffffffffULL, 0x100000000ULL, 0x100000001ULL,
        0x8000000000000000ULL, 0xffffffff00000000ULL,
        0xffffffffffffffffULL, std::numeric_limits<std::uint64_t>::max() - 1};
    for (const auto left : values) {
        for (const auto right : values) {
            assert(multiply_unsigned64_006c69f0(left, right) == left * right);
        }
    }
}

}
