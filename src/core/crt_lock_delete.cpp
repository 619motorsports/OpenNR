#include "crt_locks.h"

namespace nr2003::core {

void __cdecl delete_crt_locks_006d01ca() {
    for (unsigned i = 0; i < 48; ++i) {
        auto* lock = crt_lock_table_0075d7b0[i];
        if (lock && i != 17 && i != 13 && i != 9 && i != 1) {
            DeleteCriticalSection(lock);
            crt_free_006c6751(crt_lock_table_0075d7b0[i]);
        }
    }
    DeleteCriticalSection(crt_lock_table_0075d7b0[9]);
    DeleteCriticalSection(crt_lock_table_0075d7b0[13]);
    DeleteCriticalSection(crt_lock_table_0075d7b0[17]);
    DeleteCriticalSection(crt_lock_table_0075d7b0[1]);
}

}
