#include "crt_stream_open.h"

namespace nr2003::core {

// NR2003.exe 006D3CE4, 200 bytes. Return the selected stream with its lock held.
CrtStream* __cdecl crt_find_free_stream_006d3ce4() {
    CrtStream* selected = nullptr;
    crt_lock_006d0236(2);
    for (std::int32_t index = 0; index < crt_stream_count_00fafca0; ++index) {
        auto* stream = crt_stream_table_00faec94[index];
        if (!stream) {
            auto* allocation = static_cast<CrtStream*>(crt_allocate_006c683a(0x38));
            crt_stream_table_00faec94[index] = allocation;
            stream = crt_stream_table_00faec94[index];
            if (stream) {
                InitializeCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(
                    reinterpret_cast<std::uintptr_t>(stream) + 0x20));
                stream = crt_stream_table_00faec94[index];
                EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(
                    reinterpret_cast<std::uintptr_t>(stream) + 0x20));
                selected = crt_stream_table_00faec94[index];
            }
            break;
        }
        const auto* flags = reinterpret_cast<const volatile std::uint8_t*>(&stream->flags);
        if ((*flags & 0x83) == 0) {
            crt_lock_stream_index_006c7cbb(index, stream);
            auto* const table = crt_stream_table_00faec94;
            auto* const slot = reinterpret_cast<CrtStream* volatile*>(table) + index;
            stream = *slot;
            flags = reinterpret_cast<const volatile std::uint8_t*>(&stream->flags);
            if ((*flags & 0x83) == 0) {
                selected = *slot;
                break;
            }
            crt_unlock_stream_index_006c7d0d(index, stream);
        }
    }
    if (selected) {
        *reinterpret_cast<volatile std::uint32_t*>(&selected->descriptor) |= 0xffffffffu;
        selected->remaining = 0;
        selected->flags = 0;
        selected->buffer = nullptr;
        selected->current = nullptr;
        *reinterpret_cast<std::uint32_t*>(selected->unknown_14 + 8) = 0;
    }
    crt_unlock_006d0297(2);
    return selected;
}

}
