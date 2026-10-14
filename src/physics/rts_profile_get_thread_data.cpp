#include "rts_profile_selector.h"

namespace nr::physics {

// rts.dll 0x1001c072, CRT getptd.
void* __cdecl rts_getptd() {
    const auto savedError = GetLastError();
    auto* thread = static_cast<std::uint32_t*>(TlsGetValue(rts_profile_tls_index_1002ce88));
    if (thread == nullptr) {
        thread = static_cast<std::uint32_t*>(rts_calloc(1, 116));
        if (thread != nullptr && TlsSetValue(rts_profile_tls_index_1002ce88, thread) != 0) {
            rts_initptd(thread);
            const auto id = GetCurrentThreadId();
            thread[1] = 0xffffffff;
            thread[0] = id;
        } else {
            rts_profile_crt_fatal_10017da5(16);
        }
    }
    SetLastError(savedError);
    return thread;
}

}
