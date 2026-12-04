#include "crt_pow.h"

#if defined(NR2003_SERVER_FOREGROUND)
#define CRT_POW_PROFILE(main, server) server
namespace nr2003::server {
#else
#define CRT_POW_PROFILE(main, server) main
namespace nr2003::core {
#endif

// Main 006C5E35 / Server 006C5945: legacy x87 stack-register parity entry (retained for link compatibility).
void __cdecl CRT_POW_PROFILE(crt_x87_pow_parity_006c5e35, crt_x87_pow_parity_006c5945)() {}

// Main 006CFE20 / Server 006CF930: legacy x87 binary error frame entry (retained for link compatibility).
void __cdecl CRT_POW_PROFILE(crt_x87_binary_error_frame_006cfe20, crt_x87_binary_error_frame_006cf930)() {}

// Main 006CFE80 / Server 006CF990: legacy x87 exp2 entry (retained for link compatibility).
void __cdecl CRT_POW_PROFILE(crt_x87_exp2_006cfe80, crt_x87_exp2_006cf990)() {}

// Main 006CFEC5 / Server 006CF9D5: legacy x87 fload entry (retained for link compatibility).
void __cdecl CRT_POW_PROFILE(crt_x87_fload_006cfec5, crt_x87_fload_006cf9d5)() {}

// Main 006CFF69 / Server 006CFA79: legacy x87 result exit entry (retained for link compatibility).
void __cdecl CRT_POW_PROFILE(crt_x87_result_exit_006cff69, crt_x87_result_exit_006cfa79)() {}

} // namespace

#undef CRT_POW_PROFILE
