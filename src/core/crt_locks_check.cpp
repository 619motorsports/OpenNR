#include "crt_locks.h"

#include <cassert>
#include <cstring>

namespace nr2003::core {

void check_crt_static_locks() {
    const unsigned indices[] = {1, 17, 9, 13};
    for (unsigned i = 0; i < 48; ++i) {
        CRITICAL_SECTION* expected = nullptr;
        for (unsigned j = 0; j < 4; ++j) if (i == indices[j]) expected = &crt_static_locks_00f9f340[j];
        assert(crt_lock_table_0075d7b0[i] == expected);
    }
    unsigned char zero[sizeof(crt_static_locks_00f9f340)]{};
    assert(std::memcmp(crt_static_locks_00f9f340, zero, sizeof(zero)) == 0);
    initialize_crt_locks_006d01a1();
    for (const auto index : indices) {
        auto* lock = crt_lock_table_0075d7b0[index];
        EnterCriticalSection(lock);
        EnterCriticalSection(lock);
        assert(lock->RecursionCount == 2);
        crt_unlock_006d0297(index);
        assert(lock->RecursionCount == 1);
        crt_unlock_006d0297(index);
        assert(lock->RecursionCount == 0);
        DeleteCriticalSection(lock);
    }
    std::memset(crt_static_locks_00f9f340, 0, sizeof(crt_static_locks_00f9f340));
}

}
