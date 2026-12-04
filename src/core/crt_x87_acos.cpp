#include "crt_x87_acos.h"

#if defined(NR2003_SERVER_FOREGROUND)
#define ACOS_IMAGE(main, server) server
namespace nr2003::server {
char crt_x87_name_acos_0075bcf0[5] = "acos";
#else
#define ACOS_IMAGE(main, server) main
namespace nr2003::core {
#endif

// Main 006C72B0 / Server 006C6DC0: legacy x87 _CIacos entry (retained for link compatibility; callers use std::acos).
void __cdecl ACOS_IMAGE(crt_x87_acos_006c72b0, crt_x87_acos_006c6dc0)() {}

// Main 006C72CD / Server 006C6DDD: legacy x87 acos kernel entry (retained for link compatibility).
void __cdecl ACOS_IMAGE(crt_x87_acos_kernel_006c72cd, crt_x87_acos_kernel_006c6ddd)() {}

} // namespace

#undef ACOS_IMAGE
