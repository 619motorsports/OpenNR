#include "crt_stream_state.h"

namespace nr2003::core {

// NR2003.exe 0x006D2FA6 through 0x006D2FAE.
std::int32_t __cdecl crt_flush_all_006d2fa6() {
    return crt_flush_streams_006d2faf(1);
}

// NR2003.exe 0x006D2FAF through 0x006D3052.
std::int32_t __cdecl crt_flush_streams_006d2faf(std::int32_t mode) {
    std::uint32_t flushed = 0;
    std::int32_t result = 0;
    crt_lock_006d0236(2);
    std::int32_t index = 0;
    while (index < crt_stream_count_00fafca0) {
        auto* stream = crt_stream_table_00faec94[index];
        if (stream != nullptr &&
            (*reinterpret_cast<volatile std::uint8_t*>(&stream->flags) & 0x83) != 0) {
            crt_lock_stream_index_006c7cbb(index, stream);
            stream = crt_stream_table_00faec94[index];
            const auto flags = stream->flags;
            if ((flags & 0x83) != 0) {
                if (mode == 1) {
                    if (crt_flush_stream_006d2f1c(stream) != -1) {
                        ++flushed;
                    }
                } else if (mode == 0 && (flags & 2) != 0) {
                    if (crt_flush_stream_006d2f1c(stream) == -1) {
                        result = -1;
                    }
                }
            }
            crt_unlock_stream_index_006c7d0d(index, crt_stream_table_00faec94[index]);
        }
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1U);
    }
    crt_unlock_006d0297(2);
    return mode == 1 ? static_cast<std::int32_t>(flushed) : result;
}

}
