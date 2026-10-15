#include "rts_native_scan.h"

namespace nr::physics {

// rts.dll 0x1001b1a6, 101 bytes. Native descriptor errors keep their actual TLS owners.
std::int32_t __cdecl rts_read_1001b1a6(std::uint32_t descriptor, void* output, std::uint32_t count) {
    if (descriptor >= rts_lowio_limit_10059360 || (rts_lowio_entry(descriptor)->flags & 1) == 0) {
        *rts_errno() = 9;
        *rts_doserrno() = 0;
        return -1;
    }
    rts_lock_handle_1001fba3(descriptor);
    const auto result = rts_read_lk_1001b20b(descriptor, output, count);
    rts_unlock_handle_1001fc02(descriptor);
    return result;
}

// rts.dll 0x1001b20b, 473 bytes. Keep the native CR/LF lookahead and ignored seek result.
std::int32_t __cdecl rts_read_lk_1001b20b(std::uint32_t descriptor, void* output, std::uint32_t count) {
    if (count == 0) return 0;
    auto* entry = rts_lowio_entry(descriptor);
    const auto initial_flags = entry->flags;
    if ((initial_flags & 2) != 0) return 0;
    auto* buffer = static_cast<volatile std::uint8_t*>(output);
    auto* position = buffer;
    std::uint32_t total = 0;
    if ((initial_flags & 0x48) != 0) {
        const auto lookahead = *reinterpret_cast<const volatile std::uint8_t*>(entry->unknown_05);
        if (lookahead != '\n') {
            --count;
            *position++ = lookahead;
            total = 1;
            *reinterpret_cast<volatile std::uint8_t*>(rts_lowio_entry(descriptor)->unknown_05) = '\n';
        }
    }
    DWORD received;
    if (!ReadFile(rts_lowio_entry(descriptor)->handle, const_cast<std::uint8_t*>(position), count, &received, nullptr)) {
        const auto error = GetLastError();
        if (error == ERROR_ACCESS_DENIED) {
            *rts_errno() = 9;
            *rts_doserrno() = error;
        } else if (error == ERROR_BROKEN_PIPE) return 0;
        else rts_dosmaperr(error);
        return -1;
    }
    total += received;
    entry = rts_lowio_entry(descriptor);
    const auto flags = entry->flags;
    if ((flags & 0x80) == 0) return static_cast<std::int32_t>(total);
    entry->flags = static_cast<std::uint8_t>((flags & 0xfb) | (received != 0 && *buffer == '\n' ? 4 : 0));
    const auto* end = buffer + total;
    auto* input = buffer;
    auto* destination = buffer;
    while (input < end) {
        const auto character = *input;
        if (character == 0x1a) {
            entry = rts_lowio_entry(descriptor);
            const auto eof_flags = entry->flags;
            if ((eof_flags & 0x40) == 0) entry->flags = eof_flags | 2;
            break;
        }
        if (character != '\r') {
            *destination++ = character;
            ++input;
            continue;
        }
        if (input < end - 1) {
            if (input[1] == '\n') {
                input += 2;
                *destination++ = '\n';
            } else {
                *destination++ = '\r';
                ++input;
            }
            continue;
        }
        ++input;
        volatile std::uint8_t next;
        if ((!ReadFile(rts_lowio_entry(descriptor)->handle, const_cast<std::uint8_t*>(&next), 1, &received, nullptr) &&
                GetLastError() != 0) || received == 0) {
            *destination++ = '\r';
        } else if ((rts_lowio_entry(descriptor)->flags & 0x48) != 0) {
            const auto peeked = next;
            if (peeked == '\n') *destination++ = '\n';
            else {
                *destination++ = '\r';
                *reinterpret_cast<volatile std::uint8_t*>(rts_lowio_entry(descriptor)->unknown_05) = peeked;
            }
        } else if (destination == buffer && next == '\n') {
            *destination++ = '\n';
        } else {
            rts_lseek_lk_1001b057(descriptor, -1, FILE_CURRENT);
            if (next != '\n') *destination++ = '\r';
        }
    }
    return static_cast<std::int32_t>(destination - buffer);
}

}
