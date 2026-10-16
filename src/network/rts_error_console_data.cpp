#include "rts_error_console.h"

namespace nr2003::network {
// rts.dll stores and reads both complete unaligned DWORD scalars.
volatile std::uint32_t rts_console_base_1002bcc2 = 0xB0000;
volatile std::uint32_t rts_console_end_1002bcc6 = 0xB0FA0;
}
