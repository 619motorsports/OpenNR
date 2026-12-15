#include "rts_ptr32_compat.h"
#include "rts_profile_locale.h"

#ifdef _WIN32
extern "C" decltype(&::InitializeCriticalSection) volatile rts_lock_initialize_import;
#pragma comment(linker, "/alternatename:_rts_lock_initialize_import=__imp__InitializeCriticalSection@4")
#else
static constexpr decltype(&::InitializeCriticalSection) rts_lock_initialize_import = &::InitializeCriticalSection;
#endif

namespace nr::physics {

// RTS 1001A757, 41 bytes. Capture the import once, then read each live slot.
void __cdecl rts_profile_initialize_locks_1001a757() {
#ifndef _WIN32
    const auto initialize = rts_lock_initialize_import;
    initialize(rts_profile_lock_table_1002cae0[17]);
    initialize(rts_profile_lock_table_1002cae0[13]);
    initialize(rts_profile_lock_table_1002cae0[9]);
    initialize(rts_profile_lock_table_1002cae0[1]);
#else
    using Word = std::uint32_t;
    const auto initialize = rts_lock_initialize_import;
    const Word table = nr::physics::rts_ptr_to_u32(rts_profile_lock_table_1002cae0);
    initialize(*reinterpret_cast<CRITICAL_SECTION* volatile*>(table + 0x44u));
    initialize(*reinterpret_cast<CRITICAL_SECTION* volatile*>(table + 0x34u));
    initialize(*reinterpret_cast<CRITICAL_SECTION* volatile*>(table + 0x24u));
    initialize(*reinterpret_cast<CRITICAL_SECTION* volatile*>(table + 4u));
#endif
}

}
