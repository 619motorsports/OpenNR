#include "rts_profile_locale.h"

extern "C" decltype(&::InitializeCriticalSection) volatile rts_lock_initialize_import;
#pragma comment(linker, "/alternatename:_rts_lock_initialize_import=__imp__InitializeCriticalSection@4")

namespace nr::physics {

// RTS 1001A757, 41 bytes. Capture the import once, then read each live slot.
void __cdecl rts_profile_initialize_locks_1001a757() {
    using Word = std::uint32_t;
    const auto initialize = rts_lock_initialize_import;
    const Word table = reinterpret_cast<Word>(rts_profile_lock_table_1002cae0);
    initialize(*reinterpret_cast<CRITICAL_SECTION* volatile*>(table + 0x44u));
    initialize(*reinterpret_cast<CRITICAL_SECTION* volatile*>(table + 0x34u));
    initialize(*reinterpret_cast<CRITICAL_SECTION* volatile*>(table + 0x24u));
    initialize(*reinterpret_cast<CRITICAL_SECTION* volatile*>(table + 4u));
}

}
