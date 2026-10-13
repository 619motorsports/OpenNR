#include "crt_stream_state.h"

namespace nr2003::core {

// NR2003.exe 0x006D2E6C through 0x006D2EEC.
std::int32_t __cdecl crt_close_all_006d2e6c() {
    std::uint32_t closed = 0;
    crt_lock_006d0236(2);
    std::int32_t index = 3;
    while (index < crt_stream_count_00fafca0) {
        auto* stream = crt_stream_table_00faec94[index];
        if (stream != nullptr) {
            if ((*reinterpret_cast<volatile std::uint8_t*>(&stream->flags) & 0x83) != 0) {
                if (crt_close_stream_006c8c99(stream) != -1) {
                    ++closed;
                }
            }
            if (index >= 20) {
                stream = crt_stream_table_00faec94[index];
                DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(
                    reinterpret_cast<std::uint8_t*>(stream) + 0x20));
                crt_free_006c6751(crt_stream_table_00faec94[index]);
                crt_stream_table_00faec94[index] = nullptr;
            }
        }
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1U);
    }
    crt_unlock_006d0297(2);
    return static_cast<std::int32_t>(closed);
}

}
