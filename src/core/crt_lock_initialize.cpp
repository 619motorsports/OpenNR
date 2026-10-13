#include "crt_locks.h"

namespace nr2003::core {

void __cdecl initialize_crt_locks_006d01a1() {
    InitializeCriticalSection(crt_lock_table_0075d7b0[17]);
    InitializeCriticalSection(crt_lock_table_0075d7b0[13]);
    InitializeCriticalSection(crt_lock_table_0075d7b0[9]);
    InitializeCriticalSection(crt_lock_table_0075d7b0[1]);
}

void __cdecl crt_unlock_006d0297(std::int32_t index) {
    LeaveCriticalSection(crt_lock_table_0075d7b0[index]);
}

}
