#include "crt_locks.h"

#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_nr2003_main_leave_critical_section_import=__imp__LeaveCriticalSection@4")

namespace nr2003::core {

void __cdecl initialize_crt_locks_006d01a1() {
  InitializeCriticalSection(crt_lock_table_0075d7b0[17]);
  InitializeCriticalSection(crt_lock_table_0075d7b0[13]);
  InitializeCriticalSection(crt_lock_table_0075d7b0[9]);
  InitializeCriticalSection(crt_lock_table_0075d7b0[1]);
}

// Main 006D0297..006D02AB. Leave EDX and flags from the import untouched.
__declspec(naked) void __cdecl crt_unlock_006d0297(std::int32_t) {
  __asm {
        push ebp
        mov ebp, esp
        mov eax, [ebp + 8]
        push dword ptr [crt_lock_table_0075d7b0 + eax * 4]
        call dword ptr [nr2003_main_leave_critical_section_import]
        pop ebp
        ret
  }
}

} // namespace nr2003::core
