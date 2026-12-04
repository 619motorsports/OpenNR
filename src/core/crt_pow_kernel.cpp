#include "crt_pow.h"

#if defined(NR2003_SERVER_FOREGROUND)
#define CRT_POW_PROFILE(main, server) server
namespace nr2003::server {
#else
#define CRT_POW_PROFILE(main, server) main
namespace nr2003::core {
#endif

// Main 006C5C40 / Server 006C5750: legacy x87 _CIpow entry (retained for link compatibility; callers use std::pow).
void __cdecl CRT_POW_PROFILE(crt_x87_pow_006c5c40, crt_x87_pow_006c5750)() {}

// Main 006C5C62 / Server 006C5772: legacy x87 pow kernel entry (retained for link compatibility).
void __cdecl CRT_POW_PROFILE(crt_x87_pow_kernel_006c5c62, crt_x87_pow_kernel_006c5772)() {}

} // namespace

#undef CRT_POW_PROFILE
