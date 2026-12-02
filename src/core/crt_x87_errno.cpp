#include "crt_x87_error.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {

std::int32_t *__cdecl crt_errno_006d0096();

// Server 0x006CD021..0x006CD048.
void __cdecl crt_x87_set_errno_006cd021(std::int32_t type) {
  if (type == 1) {
    *crt_errno_006d0096() = 0x21;
    return;
  }
  if (type == 2 || type == 3)
    *crt_errno_006d0096() = 0x22;
}

} // namespace nr2003::server
#else
#include "network/crt_thread.h"

namespace nr2003::core {

// NR2003.exe 0x006CD511..0x006CD538.
void __cdecl crt_x87_set_errno_006cd511(std::int32_t type) {
  if (type == 1) {
    *thread_errno_006d0586() = 0x21;
    return;
  }
  if (type == 2 || type == 3)
    *thread_errno_006d0586() = 0x22;
}

} // namespace nr2003::core
#endif
