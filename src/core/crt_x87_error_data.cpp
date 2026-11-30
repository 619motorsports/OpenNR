#include "crt_x87_error.h"

#include <limits>

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {

const std::uint32_t crt_x87_zero_006feab8[2] = {0, 0};
std::uint32_t crt_x87_infinity_0075c5d0[2] = {0, 0x7FF00000U};
std::uint32_t crt_x87_maximum_0075c5e0[2] = {0xFFFFFFFFU, 0x7FEFFFFFU};
std::uint8_t crt_x87_large_0075c5f8[10] = {0, 0, 0,    0,    0,
                                           0, 0, 0x80, 0x10, 0x44};
std::uint8_t crt_x87_tiny_0075c604[10] = {1, 0, 0, 0, 0, 0, 0, 0x80, 0, 0x30};
const double crt_fdiv_limit_006fea70 = 1.0;
double crt_modf_nan_0075c5d8 = -std::numeric_limits<double>::quiet_NaN();

} // namespace nr2003::server
#else
namespace nr2003::core {

const std::uint32_t crt_x87_zero_006ffab8[2] = {0, 0};
std::uint32_t crt_x87_infinity_0075d560[2] = {0, 0x7FF00000U};
std::uint32_t crt_x87_maximum_0075d570[2] = {0xFFFFFFFFU, 0x7FEFFFFFU};
std::uint8_t crt_x87_large_0075d588[10] = {0, 0, 0,    0,    0,
                                           0, 0, 0x80, 0x10, 0x44};
std::uint8_t crt_x87_tiny_0075d594[10] = {1, 0, 0, 0, 0, 0, 0, 0x80, 0, 0x30};
std::int32_t crt_x87_matherr_selector_00760470 = 0x2694;

} // namespace nr2003::core
#endif
