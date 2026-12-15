#include "../platform/msvc_alias.h"
#include "crt_locks.h"

// === src/core/crt_lock_data.cpp ===
namespace nr2003::core {

NR_ASSERT_LAYOUT_32((sizeof(CRITICAL_SECTION) == 24), "");
CRITICAL_SECTION* crt_lock_table_0075d7b0[48] = {
    nullptr, &crt_static_locks_00f9f340[0], nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
    nullptr, &crt_static_locks_00f9f340[2], nullptr, nullptr, nullptr, &crt_static_locks_00f9f340[3], nullptr, nullptr,
    nullptr, &crt_static_locks_00f9f340[1]
};

}

// === src/core/crt_lock_initialize.cpp ===
namespace nr2003::core {

// NR2003.exe 0x006D01A1.
void __cdecl initialize_crt_locks_006d01a1() {
  InitializeCriticalSection(crt_lock_table_0075d7b0[17]);
  InitializeCriticalSection(crt_lock_table_0075d7b0[13]);
  InitializeCriticalSection(crt_lock_table_0075d7b0[9]);
  InitializeCriticalSection(crt_lock_table_0075d7b0[1]);
}

// NR2003.exe 0x006D0297..0x006D02AB.
void __cdecl crt_unlock_006d0297(std::int32_t lock_index) {
  LeaveCriticalSection(crt_lock_table_0075d7b0[lock_index]);
}

} // namespace nr2003::core

// === src/core/crt_lock_acquire.cpp ===
namespace nr2003::core {

void __cdecl crt_lock_006d0236(std::int32_t index) {
    auto*& lock = crt_lock_table_0075d7b0[index];
    if (!lock) {
        auto* allocation = static_cast<CRITICAL_SECTION*>(crt_allocate_006c683a(sizeof(CRITICAL_SECTION)));
        if (!allocation) crt_message_exit_006c6708(17);
        crt_lock_006d0236(17);
        if (!lock) { InitializeCriticalSection(allocation); lock = allocation; }
        else crt_free_006c6751(allocation);
        crt_unlock_006d0297(17);
    }
    EnterCriticalSection(lock);
}

}

// === src/core/crt_lock_delete.cpp ===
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
