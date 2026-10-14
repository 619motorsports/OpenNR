#include "rts_native_stdio.h"

namespace nr::physics {
namespace {

std::uint8_t descriptor_flags(std::uint32_t descriptor) {
    const auto page = static_cast<std::int32_t>(descriptor) >> 5;
    const auto offset = (descriptor & 31) * 36 + 4;
    return reinterpret_cast<const volatile std::uint8_t*>(rts_lowio_pages_10059260[page])[offset];
}

}

// rts.dll 0x1001a9ad, nine bytes (_doserrno).
std::uint32_t* __cdecl rts_doserrno() { return static_cast<std::uint32_t*>(rts_getptd()) + 3; }

// rts.dll 0x1001aa9f, 93 bytes (_close).
std::int32_t __cdecl rts_close(std::uint32_t descriptor) {
    if (descriptor < rts_lowio_limit_10059360 && (descriptor_flags(descriptor) & 1) != 0) {
        rts_lock_handle_1001fba3(descriptor);
        const auto result = rts_close_lk_1001aafc(descriptor);
        rts_unlock_handle_1001fc02(descriptor);
        return result;
    }
    *rts_errno() = 9;
    *rts_doserrno() = 0;
    return -1;
}

// rts.dll 0x1001a4d4, 147 bytes (_commit). Retain the second flag read after locking.
std::int32_t __cdecl rts_commit(std::uint32_t descriptor) {
    if (descriptor >= rts_lowio_limit_10059360 || (descriptor_flags(descriptor) & 1) == 0) {
        *rts_errno() = 9;
        return -1;
    }
    rts_lock_handle_1001fba3(descriptor);
    std::int32_t result = -1;
    if ((descriptor_flags(descriptor) & 1) != 0) {
        const auto handle = rts_get_osfhandle_1001faba(descriptor);
        const DWORD error = FlushFileBuffers(handle) == 0 ? GetLastError() : 0;
        if (error == 0) result = 0;
        else *rts_doserrno() = error;
    }
    if (result != 0) *rts_errno() = 9;
    rts_unlock_handle_1001fc02(descriptor);
    return result;
}

}
