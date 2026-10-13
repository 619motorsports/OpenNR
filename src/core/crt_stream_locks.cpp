#include "crt_stream_state.h"

namespace nr2003::core {

// NR2003.exe 0x006C7CBB through 0x006C7CDD.
void __cdecl crt_lock_stream_index_006c7cbb(std::int32_t index, CrtStream* stream) {
    if (index < 20) {
        crt_lock_006d0236(static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 28U));
    } else {
        EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(
            reinterpret_cast<std::uint8_t*>(stream) + 0x20));
    }
}

// NR2003.exe 0x006C7D0D through 0x006C7D2F.
void __cdecl crt_unlock_stream_index_006c7d0d(std::int32_t index, CrtStream* stream) {
    if (index < 20) {
        crt_unlock_006d0297(static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 28U));
    } else {
        LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(
            reinterpret_cast<std::uint8_t*>(stream) + 0x20));
    }
}

}
