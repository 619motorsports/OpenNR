#include "crt_locks.h"

namespace nr2003::core {

void __cdecl crt_lock_006d0236(std::int32_t index) {
    auto*& lock = crt_lock_table_0075d7b0[index];
    if (!lock) {
        auto* allocation = static_cast<CRITICAL_SECTION*>(crt_allocate_006c683a(24));
        if (!allocation) crt_message_exit_006c6708(17);
        crt_lock_006d0236(17);
        if (!lock) { InitializeCriticalSection(allocation); lock = allocation; }
        else crt_free_006c6751(allocation);
        crt_unlock_006d0297(17);
    }
    EnterCriticalSection(lock);
}

}
