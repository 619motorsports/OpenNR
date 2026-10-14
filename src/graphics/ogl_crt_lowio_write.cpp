#include "ogl_crt_lowio.h"

namespace nr::graphics {

// rend_ogl.dll 10061F55, 101 bytes.
std::int32_t __cdecl ogl_write_descriptor_10061f55(std::uint32_t descriptor, char* buffer, std::uint32_t count) {
    if (descriptor < ogl_descriptor_limit_10194500 && (ogl_descriptor_entry(descriptor)->flags & 1)) {
        ogl_lock_descriptor_10063a83(descriptor);
        const auto result = ogl_write_descriptor_lk_10061fba(descriptor, buffer, count);
        ogl_unlock_descriptor_10063ae2(descriptor);
        return result;
    }
    *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
    *ogl_os_error_pointer_100626be() &= 0;
    return -1;
}

// rend_ogl.dll 10061FBA, 395 bytes.
std::int32_t __cdecl ogl_write_descriptor_lk_10061fba(std::uint32_t descriptor, char* buffer, std::uint32_t count) {
    if (!count) return 0;
    DWORD total = 0;
    std::uint32_t inserted = 0;
    DWORD error = 0;
    if (ogl_descriptor_entry(descriptor)->flags & 0x20)
        ogl_seek_descriptor_lk_100621aa(descriptor, 0, 2);
    auto entry = ogl_descriptor_entry(descriptor);
    DWORD received;
    if (!(entry->flags & 0x80)) {
        if (WriteFile(entry->handle, buffer, count, &received, nullptr)) total = received;
        else error = GetLastError();
    } else {
        char scratch[1028];
        char* cursor = buffer;
        for (;;) {
            char* output = scratch;
            do {
                if (static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(cursor) -
                    reinterpret_cast<std::uintptr_t>(buffer)) >= count) break;
                const char byte = *reinterpret_cast<const volatile char*>(cursor++);
                if (byte == '\n') {
                    ++inserted;
                    *reinterpret_cast<volatile char*>(output++) = '\r';
                }
                *reinterpret_cast<volatile char*>(output++) = byte;
            } while (output - scratch < 1024);
            const auto chunk = static_cast<DWORD>(output - scratch);
            if (!WriteFile(ogl_descriptor_entry(descriptor)->handle, scratch, chunk, &received, nullptr)) {
                error = GetLastError();
                break;
            }
            total += received;
            if (static_cast<std::int32_t>(received) < static_cast<std::int32_t>(chunk) ||
                static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(cursor) -
                    reinterpret_cast<std::uintptr_t>(buffer)) >= count) break;
        }
    }
    if (total) return static_cast<std::int32_t>(total - inserted);
    if (error) {
        if (error == 5) {
            *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
            *ogl_os_error_pointer_100626be() = 5;
        } else ogl_map_os_error_10062642(error);
        return -1;
    }
    if ((ogl_descriptor_entry(descriptor)->flags & 0x40) &&
        *reinterpret_cast<const volatile char*>(buffer) == 0x1a) return 0;
    *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 28;
    *ogl_os_error_pointer_100626be() = 0;
    return -1;
}

}
