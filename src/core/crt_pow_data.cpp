#include "crt_pow.h"

#if defined(NR2003_SERVER_FOREGROUND)
#define CRT_POW_PROFILE(main, server) server
namespace nr2003::server {
#else
#define CRT_POW_PROFILE(main, server) main
namespace nr2003::core {
#endif

double CRT_POW_PROFILE(crt_pow_half_0075cc10, crt_pow_half_0075bc80) = 0.5;
char CRT_POW_PROFILE(crt_pow_name_0075cc18, crt_pow_name_0075bc88)[4] = "pow";
std::uint8_t CRT_POW_PROFILE(crt_pow_pole_0075d750, crt_pow_pole_0075c7c0)[10] = {0, 0, 0, 0, 0, 0, 0, 0x80, 0xff, 0x7f};
double CRT_POW_PROFILE(crt_pow_negative_zero_0075d580, crt_pow_negative_zero_0075c5f0) = -0.0;
const std::uint32_t CRT_POW_PROFILE(crt_pow_maximum_006fff94, crt_pow_maximum_006fef94)[2] = {0xffffffff, 0x7fefffff};
const std::uint32_t CRT_POW_PROFILE(crt_pow_minimum_006fff9c, crt_pow_minimum_006fef9c)[2] = {0, 0x00100000};
const double CRT_POW_PROFILE(crt_pow_downshift_006fffa4, crt_pow_downshift_006fefa4) = -1536.0;
const double CRT_POW_PROFILE(crt_pow_upshift_006fffac, crt_pow_upshift_006fefac) = 1536.0;
const std::uint32_t CRT_POW_PROFILE(crt_pow_overflow_006fffb4, crt_pow_overflow_006fefb4)[2] = {0, 0x7ff00000};
const double CRT_POW_PROFILE(crt_pow_underflow_006fffbc, crt_pow_underflow_006fefbc) = 0.0;
const double CRT_POW_PROFILE(crt_pow_two_006fffc8, crt_pow_two_006fefc8) = 2.0;

}

#undef CRT_POW_PROFILE
