#include "ogl_crt_lowio.h"

namespace nr::graphics {
// rend_ogl.dll 10063B04..10063B68. See docs/graphics.md.
std::int32_t __cdecl ogl_read_descriptor_10063b04(std::uint32_t descriptor, char* buffer, std::uint32_t count) {
    if (descriptor < ogl_descriptor_limit_10194500 && (ogl_descriptor_entry(descriptor)->flags & 1u)) {
        ogl_lock_descriptor_10063a83(descriptor);
        const auto result = ogl_read_descriptor_lk_10063b69(descriptor, buffer, count);
        ogl_unlock_descriptor_10063ae2(descriptor);
        return result;
    }
    *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
    *ogl_os_error_pointer_100626be() = 0;
    return -1;
}

// rend_ogl.dll 10063B69..10063D41. See docs/graphics.md.
std::int32_t __cdecl ogl_read_descriptor_lk_10063b69(std::uint32_t descriptor, char* buffer, std::uint32_t count) {
    if (!count) return 0;
    auto* entry = ogl_descriptor_entry(descriptor);
    auto flags = entry->flags;
    if (flags & 2u) return 0;
    auto* output = reinterpret_cast<volatile std::uint8_t*>(buffer);
    std::uint32_t total = 0;
    if (flags & 0x48u) {
        const auto pending = entry->lookahead;
        if (pending != '\n') {
            --count;
            *output = pending;
            ++output;
            total = 1;
            ogl_descriptor_entry(descriptor)->lookahead = '\n';
        }
    }
    DWORD transferred;
    const auto handle = ogl_descriptor_entry(descriptor)->handle;
    if (!ReadFile(handle, const_cast<std::uint8_t*>(output), count, &transferred, nullptr)) {
        const auto error = GetLastError();
        if (error == ERROR_ACCESS_DENIED) {
            *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
            *ogl_os_error_pointer_100626be() = ERROR_ACCESS_DENIED;
        } else {
            if (error == ERROR_BROKEN_PIPE) return 0;
            ogl_map_os_error_10062642(error);
        }
        return -1;
    }
    entry = ogl_descriptor_entry(descriptor);
    total += transferred;
    flags = entry->flags;
    if (!(flags & 0x80u)) return static_cast<std::int32_t>(total);
    const auto first = reinterpret_cast<const volatile std::uint8_t*>(buffer);
    entry->flags = transferred && *first == '\n' ? flags | 4u : flags & ~4u;
    auto* input = reinterpret_cast<const volatile std::uint8_t*>(buffer);
    const auto end = reinterpret_cast<std::uintptr_t>(buffer) + total;
    output = reinterpret_cast<volatile std::uint8_t*>(buffer);
    while (reinterpret_cast<std::uintptr_t>(input) < end) {
        const auto character = *input;
        if (character == 0x1a) {
            entry = ogl_descriptor_entry(descriptor);
            flags = entry->flags;
            if (!(flags & 0x40u)) entry->flags = flags | 2u;
            break;
        }
        if (character != '\r') {
            *output++ = character;
            ++input;
            continue;
        }
        if (reinterpret_cast<std::uintptr_t>(input) < end - 1u) {
            if (input[1] == '\n') {
                input += 2;
                *output++ = '\n';
            } else {
                *output++ = '\r';
                ++input;
            }
            continue;
        }
        ++input;
        std::uint8_t lookahead;
        const auto next_handle = ogl_descriptor_entry(descriptor)->handle;
        const auto success = ReadFile(next_handle, &lookahead, 1, &transferred, nullptr);
        if ((!success && GetLastError() != 0) || transferred == 0) {
            *output++ = '\r';
        } else if (ogl_descriptor_entry(descriptor)->flags & 0x48u) {
            if (lookahead == '\n') *output++ = '\n';
            else {
                *output++ = '\r';
                ogl_descriptor_entry(descriptor)->lookahead = lookahead;
            }
        } else if (output == reinterpret_cast<volatile std::uint8_t*>(buffer) && lookahead == '\n') {
            *output++ = '\n';
        } else {
            ogl_seek_descriptor_lk_100621aa(descriptor, -1, 1);
            if (lookahead != '\n') *output++ = '\r';
        }
    }
    return static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(output) -
                                     reinterpret_cast<std::uintptr_t>(buffer));
}
}
