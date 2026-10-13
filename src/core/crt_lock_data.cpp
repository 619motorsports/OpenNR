#include "crt_locks.h"

namespace nr2003::core {

static_assert(sizeof(CRITICAL_SECTION) == 24);
CRITICAL_SECTION crt_static_locks_00f9f340[4]{};
CRITICAL_SECTION* crt_lock_table_0075d7b0[48] = {
    nullptr, &crt_static_locks_00f9f340[0], nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
    nullptr, &crt_static_locks_00f9f340[2], nullptr, nullptr, nullptr, &crt_static_locks_00f9f340[3], nullptr, nullptr,
    nullptr, &crt_static_locks_00f9f340[1]
};

}
