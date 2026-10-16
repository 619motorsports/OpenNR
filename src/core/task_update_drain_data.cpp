#include "task_update_drain.h"

namespace nr2003::core {
// The native initializer supplies 33 four-byte slots and the complete canonical descriptor.
std::uint32_t task_update_storage_00f726b0[33]{};
network::RtsRingDescriptor task_update_queue_00f72734{};
TaskUpdateCallback volatile task_update_callback_00f72748 = nullptr;
char task_update_source_00755ce4[49] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\task\\fgmsg.c";
char task_update_overflow_00755d18[26] = "Too many messages posted!";
char task_update_source_00755d34[49] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\task\\fgmsg.c";
char task_update_cookie_00755d68[15] = "Bad cookie(1)!";
}
