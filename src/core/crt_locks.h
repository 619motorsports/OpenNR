#pragma once

#include "crt_startup.h"

namespace nr2003::core {

extern CRITICAL_SECTION crt_static_locks_00f9f340[4];
extern CRITICAL_SECTION* crt_lock_table_0075d7b0[48];
void __cdecl initialize_crt_locks_006d01a1();
void __cdecl delete_crt_locks_006d01ca();
void __cdecl crt_free_006c6751(void*);
void check_crt_static_locks();

}
