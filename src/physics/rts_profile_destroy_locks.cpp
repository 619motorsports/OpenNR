#include "rts_profile_locale.h"

extern "C" decltype(&::DeleteCriticalSection) volatile rts_lock_delete_import;
#pragma comment(linker, "/alternatename:_rts_lock_delete_import=__imp__DeleteCriticalSection@4")

namespace nr::physics {

// RTS 1001A780, 108 bytes. Read each allocation again after its delete callback.
void __cdecl rts_profile_destroy_locks_1001a780() {
    using Word = std::uint32_t;
    const auto destroy = rts_lock_delete_import;
    const Word table = reinterpret_cast<Word>(rts_profile_lock_table_1002cae0);
    Word cursor = table;
    do {
        auto* entry = *reinterpret_cast<CRITICAL_SECTION* volatile*>(cursor);
        if (entry && cursor != table + 0x44u && cursor != table + 0x34u
            && cursor != table + 0x24u && cursor != table + 4u) {
            destroy(entry);
            rts_profile_crt_free_1001a9b6(*reinterpret_cast<void* volatile*>(cursor));
        }
        cursor += 4u;
    } while (static_cast<std::int32_t>(cursor) < static_cast<std::int32_t>(table + 0xc0u));
    destroy(*reinterpret_cast<CRITICAL_SECTION* volatile*>(table + 0x24u));
    destroy(*reinterpret_cast<CRITICAL_SECTION* volatile*>(table + 0x34u));
    destroy(*reinterpret_cast<CRITICAL_SECTION* volatile*>(table + 0x44u));
    destroy(*reinterpret_cast<CRITICAL_SECTION* volatile*>(table + 4u));
}

}
