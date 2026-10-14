#include "crt_scan.h"

namespace nr2003::core {

// NR2003.exe 006D44BC..006D4520, recovered _read.
std::int32_t __cdecl crt_read_descriptor_006d44bc(std::uint32_t descriptor, void* output, std::uint32_t count) {
    if (descriptor >= crt_descriptor_count_00faec80 ||
        (crt_descriptor_blocks_00faeb80[descriptor >> 5][descriptor & 31].flags & 1) == 0) {
        *thread_errno_006d0586() = 9;
        *thread_dos_errno_006d058f() = 0;
        return -1;
    }
    crt_lock_descriptor_006d7d28(descriptor);
    const auto result = crt_read_descriptor_locked_006d4521(descriptor, output, count);
    crt_unlock_descriptor_006d7d87(descriptor);
    return result;
}

// NR2003.exe 006D4521..006D46F9, recovered _read_lk.
std::int32_t __cdecl crt_read_descriptor_locked_006d4521(std::uint32_t descriptor, void* output, std::uint32_t count) {
    if (count == 0) return 0;
    auto* entry = &crt_descriptor_blocks_00faeb80[descriptor >> 5][descriptor & 31];
    if ((entry->flags & 2) != 0) return 0;
    auto* buffer = static_cast<char*>(output);
    auto* read_position = buffer;
    std::uint32_t prefix = 0;
    if ((entry->flags & 0x48) != 0 && entry->unknown_05[0] != '\n') {
        --count;
        *read_position++ = static_cast<char>(entry->unknown_05[0]);
        prefix = 1;
        entry->unknown_05[0] = '\n';
    }
    DWORD received;
    if (!ReadFile(entry->handle, read_position, count, &received, nullptr)) {
        const auto error = GetLastError();
        if (error == ERROR_ACCESS_DENIED) {
            *thread_errno_006d0586() = 9;
            *thread_dos_errno_006d058f() = error;
        } else if (error == ERROR_BROKEN_PIPE) return 0;
        else map_thread_error_006d0513(error);
        return -1;
    }
    entry = &crt_descriptor_blocks_00faeb80[descriptor >> 5][descriptor & 31];
    if ((entry->flags & 0x80) == 0) return static_cast<std::int32_t>(prefix + received);
    if (received != 0 && *buffer == '\n') entry->flags |= 4;
    else entry->flags &= 0xfb;
    const auto* end = buffer + prefix + received;
    auto* input = buffer;
    auto* destination = buffer;
    while (input < end) {
        const auto character = *input;
        if (character == 0x1a) {
            if ((entry->flags & 0x40) == 0) entry->flags |= 2;
            break;
        }
        if (character != '\r') {
            *destination++ = *input++;
            continue;
        }
        if (input < end - 1) {
            if (input[1] == '\n') {
                input += 2;
                *destination++ = '\n';
            } else *destination++ = *input++;
            continue;
        }
        ++input;
        char next;
        if ((!ReadFile(entry->handle, &next, 1, &received, nullptr) && GetLastError() != 0) || received == 0) {
            *destination++ = '\r';
        } else if ((entry->flags & 0x48) != 0) {
            if (next == '\n') *destination++ = '\n';
            else {
                *destination++ = '\r';
                entry->unknown_05[0] = static_cast<std::uint8_t>(next);
            }
        } else if (destination == buffer && next == '\n') {
            *destination++ = '\n';
        } else {
            crt_seek_descriptor_locked_006d475f(descriptor, -1, FILE_CURRENT);
            if (next != '\n') *destination++ = '\r';
        }
    }
    return static_cast<std::int32_t>(destination - buffer);
}

}
