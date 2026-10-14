#include "rts_native_lowio.h"

namespace nr::physics {

// rts.dll 0x1001a567, 101 bytes (_write).
std::int32_t __cdecl rts_write_1001a567(std::uint32_t descriptor, const void* buffer, std::uint32_t count) {
    if (descriptor < rts_lowio_limit_10059360 && (rts_lowio_entry(descriptor)->flags & 1) != 0) {
        rts_lock_handle_1001fba3(descriptor);
        const auto result = rts_write_lk_1001a5cc(descriptor, buffer, count);
        rts_unlock_handle_1001fc02(descriptor);
        return result;
    }
    *rts_errno() = 9;
    *rts_doserrno() = 0;
    return -1;
}

// rts.dll 0x1001a5cc, 395 bytes (_write_lk), with the original 1028-byte scratch extent.
std::int32_t __cdecl rts_write_lk_1001a5cc(std::uint32_t descriptor, const void* buffer, std::uint32_t count) {
    char translated[1028];
    volatile char* output = translated;
    std::uint32_t total = 0;
    std::uint32_t inserted = 0;
    DWORD written;
    if (count == 0) return 0;
    if ((rts_lowio_entry(descriptor)->flags & 0x20) != 0) rts_lseek_lk_1001b057(descriptor, 0, 2);
    DWORD error = 0;
    const auto* source = static_cast<const volatile char*>(buffer);
    if ((rts_lowio_entry(descriptor)->flags & 0x80) != 0) {
        std::uint32_t consumed = 0;
        for (;;) {
            std::uint32_t filled = 0;
            do {
                if (consumed >= count) break;
                const char byte = source[consumed++];
                if (byte == '\n') {
                    ++inserted;
                    output[filled++] = '\r';
                }
                output[filled++] = byte;
            } while (filled < 1024);
            const auto handle = rts_lowio_entry(descriptor)->handle;
            if (WriteFile(handle, translated, filled, &written, nullptr) == 0) {
                error = GetLastError();
                break;
            }
            total += written;
            if (static_cast<std::int32_t>(written) < static_cast<std::int32_t>(filled) || consumed >= count) break;
        }
    } else {
        const auto handle = rts_lowio_entry(descriptor)->handle;
        if (WriteFile(handle, buffer, count, &written, nullptr) == 0) error = GetLastError();
        else total = written;
    }
    // Original counts include insertions from a short or unwritten final chunk.
    if (total != 0) return static_cast<std::int32_t>(total - inserted);
    if (error != 0) {
        if (error == 5) {
            *rts_errno() = 9;
            *rts_doserrno() = 5;
        } else rts_dosmaperr(error);
        return -1;
    }
    if ((rts_lowio_entry(descriptor)->flags & 0x40) != 0 && source[0] == 0x1a) return 0;
    *rts_errno() = 28;
    *rts_doserrno() = 0;
    return -1;
}

}
