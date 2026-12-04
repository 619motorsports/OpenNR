#include "crt_x87_error.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
// Server 006CF947: legacy x87 error frame entry (retained for link compatibility).
void __cdecl crt_x87_error_frame_006cf947() {}
} // namespace nr2003::server
#else
namespace nr2003::core {
// Main 006CFE37: legacy x87 error frame entry (retained for link compatibility).
void __cdecl crt_x87_error_frame_006cfe37() {}
} // namespace nr2003::core
#endif
