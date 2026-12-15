#include "rts_ptr32_compat.h"
#include "rts_profile_locale.h"
#include <intrin.h>

#ifdef _WIN32
extern "C" decltype(&::InitializeCriticalSection) volatile rts_lock_initialize_import;
#pragma comment(linker, "/alternatename:_rts_lock_initialize_import=__imp__InitializeCriticalSection@4")
extern "C" decltype(&::EnterCriticalSection) volatile rts_lock_enter_import;
#pragma comment(linker, "/alternatename:_rts_lock_enter_import=__imp__EnterCriticalSection@4")
#else
static constexpr decltype(&::InitializeCriticalSection) rts_lock_initialize_import = &::InitializeCriticalSection;
static constexpr decltype(&::EnterCriticalSection) rts_lock_enter_import = &::EnterCriticalSection;
#endif

namespace nr::physics {

// RTS 1001A7EC, 97 bytes. Keep the captured slot across allocation and recursive locking.
void __cdecl rts_profile_lock_1001a7ec(std::int32_t lock_index) {
#ifndef _WIN32
    CRITICAL_SECTION* volatile* const slot = &rts_profile_lock_table_1002cae0[lock_index];
    if (*slot == nullptr) {
        auto* allocation = static_cast<CRITICAL_SECTION*>(
            rts_profile_crt_malloc_100191be(sizeof(CRITICAL_SECTION)));
        if (!allocation) rts_profile_crt_fatal_10017da5(17);
        rts_profile_lock_1001a7ec(17);
        if (*slot == nullptr) {
            rts_lock_initialize_import(allocation);
            *slot = allocation;
        } else rts_profile_crt_free_1001a9b6(allocation);
        rts_profile_unlock_1001a84d(17);
    }
    rts_lock_enter_import(*slot);
#else
    (void)lock_index;
    using Word = std::uint32_t;
    const Word index = *(static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    const Word slot = nr::physics::rts_ptr_to_u32(rts_profile_lock_table_1002cae0) + index * 4u;
    if (*reinterpret_cast<CRITICAL_SECTION* volatile*>(slot) == nullptr) {
        auto* allocation = static_cast<CRITICAL_SECTION*>(rts_profile_crt_malloc_100191be(24));
        if (!allocation) rts_profile_crt_fatal_10017da5(17);
        rts_profile_lock_1001a7ec(17);
        if (*reinterpret_cast<CRITICAL_SECTION* volatile*>(slot) == nullptr) {
            rts_lock_initialize_import(allocation);
            *reinterpret_cast<CRITICAL_SECTION* volatile*>(slot) = allocation;
        } else rts_profile_crt_free_1001a9b6(allocation);
        rts_profile_unlock_1001a84d(17);
    }
    auto* entry = *reinterpret_cast<CRITICAL_SECTION* volatile*>(slot);
    rts_lock_enter_import(entry);
#endif
}

}
