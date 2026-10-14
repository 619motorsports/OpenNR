#include "rts_native_io_startup.h"

namespace nr::physics {

// rts.dll 0x1001af9e, 84 bytes (_ioterm). The original leaves the descriptor limit untouched.
void __cdecl rts_ioterm() {
    for (std::uint32_t page = 0; page < 64; ++page) {
        auto cursor = reinterpret_cast<std::uintptr_t>(rts_lowio_pages_10059260[page]);
        if (cursor != 0) {
            auto end = cursor + 0x480;
            while (cursor < end) {
                auto* entry = reinterpret_cast<RtsLowIo*>(cursor);
                if (entry->lock_initialized != 0) DeleteCriticalSection(&entry->lock);
                const auto next_base = reinterpret_cast<std::uintptr_t>(rts_lowio_pages_10059260[page]);
                cursor += 36;
                end = next_base + 0x480;
            }
            rts_profile_crt_free_1001a9b6(rts_lowio_pages_10059260[page]);
            rts_lowio_pages_10059260[page] = nullptr;
        }
    }
}

}
