#include "crt_x87.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {

const std::uint32_t crt_x87_one_006fef80[2] = {0, 0x3ff00000u};

// Server 006CF9A5: legacy x87 precision helper (retained for link compatibility).
void __cdecl crt_x87_set_precision_006cf9a5() {}

// Server 006CF9BC: legacy x87 NaN helper (retained for link compatibility).
void __cdecl crt_x87_nan_006cf9bc() {}

// Server 006CFA2E: legacy x87 control exit helper (retained for link compatibility).
void __cdecl crt_x87_control_exit_006cfa2e() {}

// Server 006CFA3B: legacy x87 math exit helper (retained for link compatibility).
void __cdecl crt_x87_math_exit_006cfa3b() {}

} // namespace nr2003::server
#else
namespace nr2003::core {

// Main 006CFE95: legacy x87 precision helper (retained for link compatibility).
void __cdecl crt_x87_set_precision_006cfe95() {}

// Main 006CFEAC: legacy x87 NaN helper (retained for link compatibility).
void __cdecl crt_x87_nan_006cfeac() {}

// Main 006CFF1E: legacy x87 control exit helper (retained for link compatibility).
void __cdecl crt_x87_control_exit_006cff1e() {}

// Main 006CFF2B: legacy x87 math exit helper (retained for link compatibility).
void __cdecl crt_x87_math_exit_006cff2b() {}

} // namespace nr2003::core
#endif
