#include "crt_descriptor_startup.h"

namespace nr2003::core {

// NR2003.exe 006D7C81..006D7D27, recovered _open_osfhandle.
std::int32_t __cdecl adopt_crt_descriptor_handle_006d7c81(HANDLE handle, std::uint32_t mode) {
    std::uint8_t flags = 0;
    if ((mode & 8) != 0) flags = 0x20;
    if ((mode & 0x4000) != 0) flags |= 0x80;
    if ((mode & 0x80) != 0) flags |= 0x10;
    const auto type = GetFileType(handle);
    if (type == 0) {
        map_thread_error_006d0513(GetLastError());
        return -1;
    }
    if (type == FILE_TYPE_CHAR) flags |= 0x40;
    else if (type == FILE_TYPE_PIPE) flags |= 8;
    const auto descriptor = allocate_crt_descriptor_006d7a21();
    if (descriptor == -1) {
        *thread_errno_006d0586() = 24;
        *thread_dos_errno_006d058f() = 0;
        return -1;
    }
    assign_crt_descriptor_handle_006d7b44(descriptor, handle);
    crt_descriptor_blocks_00faeb80[descriptor >> 5][descriptor & 31].flags = flags | 1;
    crt_unlock_descriptor_006d7d87(descriptor);
    return descriptor;
}

}

