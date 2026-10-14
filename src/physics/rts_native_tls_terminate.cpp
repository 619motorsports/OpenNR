#include "rts_native_tls_startup.h"

namespace nr::physics {

// rts.dll 0x1001c041, 30 bytes (_mtterm). Capture the index after the actual lock destruction.
void __cdecl rts_mtterm() {
    rts_profile_destroy_locks_1001a780();
    const auto index = rts_profile_tls_index_1002ce88;
    if (index != TLS_OUT_OF_INDEXES) {
        TlsFree(index);
        *reinterpret_cast<volatile std::uint32_t*>(&rts_profile_tls_index_1002ce88) |= TLS_OUT_OF_INDEXES;
    }
}

}
