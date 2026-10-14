#include "crt_stream_open.h"
#include "crt_scan.h"

namespace nr2003::core {

// NR2003.exe 006D7752, 719 bytes.
std::int32_t __cdecl crt_open_descriptor_006d7752(
    const char* path, std::uint32_t options, std::uint32_t sharing, std::uint32_t permissions) {
    SECURITY_ATTRIBUTES security{12, nullptr, (options & 0x80) == 0};
    std::uint8_t flags = security.bInheritHandle ? 0 : 0x10;
    if (!(options & 0x8000) && ((options & 0x4000) || crt_default_file_mode_00f9f58c != 0x8000)) flags |= 0x80;
    DWORD access, share, creation;
    switch (options & 3) {
    case 0: access = GENERIC_READ; break;
    case 1: access = GENERIC_WRITE; break;
    case 2: access = GENERIC_READ | GENERIC_WRITE; break;
    default: goto invalid;
    }
    switch (sharing) {
    case 0x10: share = 0; break;
    case 0x20: share = FILE_SHARE_READ; break;
    case 0x30: share = FILE_SHARE_WRITE; break;
    case 0x40: share = FILE_SHARE_READ | FILE_SHARE_WRITE; break;
    default: goto invalid;
    }
    switch (options & 0x700) {
    case 0:
    case 0x400: creation = OPEN_EXISTING; break;
    case 0x100: creation = OPEN_ALWAYS; break;
    case 0x200:
    case 0x600: creation = TRUNCATE_EXISTING; break;
    case 0x300: creation = CREATE_ALWAYS; break;
    case 0x500:
    case 0x700: creation = CREATE_NEW; break;
    default: goto invalid;
    }
    {
        DWORD attributes = FILE_ATTRIBUTE_NORMAL;
        if ((options & 0x100) && ((~crt_file_creation_mask_00f9f1fc & permissions & 0x80) == 0)) attributes = FILE_ATTRIBUTE_READONLY;
        if (options & 0x40) { attributes |= FILE_FLAG_DELETE_ON_CLOSE; access |= DELETE; }
        if (options & 0x1000) attributes |= FILE_ATTRIBUTE_TEMPORARY;
        if (options & 0x20) attributes |= FILE_FLAG_SEQUENTIAL_SCAN;
        else if (options & 0x10) attributes |= FILE_FLAG_RANDOM_ACCESS;
        const auto descriptor = allocate_crt_descriptor_006d7a21();
        if (descriptor == -1) {
            *thread_errno_006d0586() = 24;
            *thread_dos_errno_006d058f() &= 0;
            return -1;
        }
        const auto handle = CreateFileA(path, access, share, &security, creation, attributes, nullptr);
        auto result = descriptor;
        if (handle == INVALID_HANDLE_VALUE) {
            map_thread_error_006d0513(GetLastError());
            result = -1;
        } else {
            const auto type = GetFileType(handle);
            if (type == FILE_TYPE_UNKNOWN) {
                CloseHandle(handle);
                map_thread_error_006d0513(GetLastError());
                result = -1;
            } else {
                if (type == FILE_TYPE_CHAR) flags |= 0x40;
                else if (type == FILE_TYPE_PIPE) flags |= 8;
                assign_crt_descriptor_handle_006d7b44(descriptor, handle);
                auto* const page = reinterpret_cast<CrtDescriptor* volatile*>(
                    crt_descriptor_blocks_00faeb80) + (descriptor >> 5);
                const auto slot = descriptor & 31;
                reinterpret_cast<volatile std::uint8_t*>(&(*page)[slot].flags)[0] = flags | 1;
                const auto kind = flags & 0x48;
                bool valid = true;
                if (kind == 0 && (flags & 0x80) && (options & 2)) {
                    const auto last = crt_seek_descriptor_locked_006d475f(descriptor, -1, FILE_END);
                    if (last == 0xffffffffu) valid = *thread_dos_errno_006d058f() == 131;
                    else {
                        std::uint8_t tail = 0;
                        const auto read = crt_read_descriptor_locked_006d4521(descriptor, &tail, 1);
                        if (read == 0 && tail == 0x1a &&
                            crt_change_descriptor_length_locked_006d90b4(descriptor, static_cast<std::int32_t>(last)) == -1) valid = false;
                        else valid = crt_seek_descriptor_locked_006d475f(descriptor, 0, FILE_BEGIN) != 0xffffffffu;
                    }
                    if (!valid) { crt_close_descriptor_006d42d5(descriptor); result = -1; }
                }
                if (valid && kind == 0 && (options & 8))
                    *reinterpret_cast<volatile std::uint8_t*>(&(*page)[slot].flags) |= 0x20;
            }
        }
        crt_unlock_descriptor_006d7d87(descriptor);
        return result;
    }
invalid:
    *thread_errno_006d0586() = 22;
    *thread_dos_errno_006d058f() = 0;
    return -1;
}

}
