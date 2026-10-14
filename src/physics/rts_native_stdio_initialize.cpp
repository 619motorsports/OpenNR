#include "rts_native_io_startup.h"

namespace nr::physics {

// rts.dll 0x1001a374, 168 bytes (_initstdio). Preserve the original fallback and partial initialization.
void __cdecl rts_initstdio() {
    auto limit = rts_stream_limit_1005a380;
    if (limit == 0) {
        limit = 512;
        rts_stream_limit_1005a380 = limit;
    } else if (limit < 20) {
        limit = 20;
        rts_stream_limit_1005a380 = limit;
    }
    auto* table = static_cast<RtsFile* volatile*>(rts_calloc(static_cast<std::uint32_t>(limit), 4));
    rts_stream_table_10059364 = table;
    if (table == nullptr) {
        rts_stream_limit_1005a380 = 20;
        table = static_cast<RtsFile* volatile*>(rts_calloc(20, 4));
        rts_stream_table_10059364 = table;
        if (table == nullptr) rts_profile_crt_fatal_10017da5(26);
    }
    for (std::uint32_t index = 0; index < 20; ++index) {
        rts_stream_table_10059364[index] = &rts_iob_1002c860[index];
    }
    for (std::uint32_t descriptor = 0; descriptor < 3; ++descriptor) {
        const auto handle = rts_lowio_entry(descriptor)->handle;
        if (handle == INVALID_HANDLE_VALUE || handle == nullptr) {
            rts_iob_1002c860[descriptor].descriptor = 0xffffffff;
        }
    }
}

}
