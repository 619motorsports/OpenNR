#pragma once
#include "../platform/msvc_alias.h"

#include "rts_native_stdio.h"

namespace nr::physics {

struct RtsLowIo {
    HANDLE volatile handle;
    volatile std::uint8_t flags;
    std::uint8_t unknown_05[3];
    volatile std::uint32_t lock_initialized;
    CRITICAL_SECTION lock;
};
NR_ASSERT_LAYOUT_32((sizeof(RtsLowIo) == 36), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsLowIo, flags) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsLowIo, lock_initialized) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsLowIo, lock) == 12), "");

struct RtsOsError {
    volatile std::uint32_t os_error;
    volatile std::int32_t c_error;
};
extern RtsOsError rts_os_error_map_1002cba0[45];
void __cdecl rts_dosmaperr(std::uint32_t);
std::int32_t __cdecl rts_free_osfhandle_1001fa3b(std::uint32_t);
std::int32_t __cdecl rts_write_lk_1001a5cc(std::uint32_t, const void*, std::uint32_t);
std::int32_t __cdecl rts_lseek_lk_1001b057(std::uint32_t, std::int32_t, std::uint32_t);

// Existing canonical page pointers own storage; this view adds no provider or allocation.
inline RtsLowIo* rts_lowio_entry(std::uint32_t descriptor) {
    const auto page = static_cast<std::int32_t>(descriptor) >> 5;
    const auto offset = (descriptor & 31) * sizeof(RtsLowIo);
    return reinterpret_cast<RtsLowIo*>(reinterpret_cast<std::uintptr_t>(rts_lowio_pages_10059260[page]) + offset);
}

}
