#include "crt_descriptor_state.h"

namespace nr2003::core {

// NR2003.exe 006D3DAC..006D3E10, recovered _write.
std::int32_t __cdecl crt_write_descriptor_006d3dac(std::int32_t descriptor, const void* input, std::uint32_t count) {
    if (static_cast<std::uint32_t>(descriptor) >= crt_descriptor_count_00faec80 ||
        (crt_descriptor_blocks_00faeb80[descriptor >> 5][descriptor & 31].flags & 1) == 0) {
        *thread_errno_006d0586() = 9;
        *thread_dos_errno_006d058f() = 0;
        return -1;
    }
    crt_lock_descriptor_006d7d28(descriptor);
    const auto result = crt_write_descriptor_locked_006d3e11(descriptor, input, count);
    crt_unlock_descriptor_006d7d87(descriptor);
    return result;
}

// NR2003.exe 006D3E11..006D3F9B, recovered _write_lk.
std::int32_t __cdecl crt_write_descriptor_locked_006d3e11(std::int32_t descriptor, const void* input, std::uint32_t count) {
    if (count == 0) return 0;
    const auto entry = [descriptor]() -> CrtDescriptor& {
        return crt_descriptor_blocks_00faeb80[descriptor >> 5][descriptor & 31];
    };
    if ((entry().flags & 0x20) != 0) crt_seek_descriptor_locked_006d475f(descriptor, 0, FILE_END);
    std::uint32_t written = 0, inserted = 0;
    DWORD error = 0;
    DWORD received;
    const auto* source = static_cast<const volatile char*>(input);
    if ((entry().flags & 0x80) != 0) {
        std::uint32_t consumed = 0;
        // An LF at offset 1023 writes two bytes before the original limit check.
        char translated[1028];
        auto* output = static_cast<volatile char*>(translated);
        do {
            std::uint32_t size = 0;
            do {
                if (consumed >= count) break;
                const auto character = source[consumed++];
                if (character == '\n') {
                    ++inserted;
                    output[size++] = '\r';
                }
                output[size++] = character;
            } while (size < 1024);
            if (!WriteFile(entry().handle, translated, size, &received, nullptr)) {
                error = GetLastError();
                break;
            }
            written += received;
            if (static_cast<std::int32_t>(received) < static_cast<std::int32_t>(size)) break;
        } while (consumed < count);
    } else if (WriteFile(entry().handle, input, count, &received, nullptr)) written = received;
    else error = GetLastError();
    if (written != 0) return static_cast<std::int32_t>(written - inserted);
    if (error != 0) {
        if (error == ERROR_ACCESS_DENIED) {
            *thread_errno_006d0586() = 9;
            *thread_dos_errno_006d058f() = error;
        } else map_thread_error_006d0513(error);
        return -1;
    }
    if ((entry().flags & 0x40) != 0 && *source == 0x1a) return 0;
    *thread_errno_006d0586() = 28;
    *thread_dos_errno_006d058f() = 0;
    return -1;
}

}

