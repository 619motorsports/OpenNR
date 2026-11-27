#include "crt_x87_error.h"
#include "network/crt_thread.h"

namespace nr2003::core {

// NR2003.exe 0x006CD511–0x006CD538.
void __cdecl crt_x87_set_errno_006cd511(std::int32_t type) {
    if (type == 1) {
        *thread_errno_006d0586() = 0x21;
        return;
    }
    if (type == 2 || type == 3)
        *thread_errno_006d0586() = 0x22;
}

}

