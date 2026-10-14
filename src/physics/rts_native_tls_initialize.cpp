#include "rts_native_tls_startup.h"

namespace nr::physics {

// rts.dll 0x1001bfed, 84 bytes (_mtinit). Original failure paths retain prior allocations and locks.
std::int32_t __cdecl rts_mtinit() {
    rts_profile_initialize_locks_1001a757();
    const auto index = TlsAlloc();
    rts_profile_tls_index_1002ce88 = index;
    if (index == TLS_OUT_OF_INDEXES) return 0;
    auto* thread = static_cast<std::uint32_t*>(rts_calloc(1, 116));
    if (thread == nullptr) return 0;
    if (TlsSetValue(rts_profile_tls_index_1002ce88, thread) == 0) return 0;
    rts_initptd(thread);
    const auto id = GetCurrentThreadId();
    reinterpret_cast<volatile std::uint32_t*>(thread)[1] |= 0xffffffff;
    reinterpret_cast<volatile std::uint32_t*>(thread)[0] = id;
    return 1;
}

}
