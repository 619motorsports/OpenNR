#include "rts_ptr32_compat.h"
#include "rts_profile_locale.h"
#include <intrin.h>

#ifdef _WIN32
extern "C" decltype(&::LeaveCriticalSection) volatile rts_lock_leave_import;
#pragma comment(linker, "/alternatename:_rts_lock_leave_import=__imp__LeaveCriticalSection@4")
#else
static constexpr decltype(&::LeaveCriticalSection) rts_lock_leave_import = &::LeaveCriticalSection;
#endif

namespace nr::physics {

// RTS 1001A84D, 21 bytes. Capture the original argument before the live slot read.
void __cdecl rts_profile_unlock_1001a84d(std::int32_t lock_index) {
#ifndef _WIN32
    rts_lock_leave_import(rts_profile_lock_table_1002cae0[lock_index]);
#else
    (void)lock_index;
    using Word = std::uint32_t;
    const Word index = *(static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    const Word slot = nr::physics::rts_ptr_to_u32(rts_profile_lock_table_1002cae0) + index * 4u;
    auto* entry = *reinterpret_cast<CRITICAL_SECTION* volatile*>(slot);
    rts_lock_leave_import(entry);
#endif
}

}
