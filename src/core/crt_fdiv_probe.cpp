#include "crt_math_startup.h"

namespace nr2003::core {

// 006CBC02 and SierraUp 00493283 exercise the original x87 division probe.
std::uint32_t __cdecl crt_fdiv_probe_006cbc02() {
    const double divisor = crt_fdiv_divisor_006ffda8;
    const double dividend = crt_fdiv_dividend_006ffda0;
    volatile double difference = dividend - (dividend / divisor) * divisor;
    return difference > crt_fdiv_limit_006ffa70 ? 1u : 0u;
}

}

