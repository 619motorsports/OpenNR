#include "crt_formatted_output.h"

namespace nr2003::core {

std::int32_t __cdecl crt_seek_descriptor_006d46fa(std::int32_t descriptor, LONG distance, DWORD origin) {
    const auto index = static_cast<std::uint32_t>(descriptor);
    if (index >= crt_descriptor_count_00faec80) {
        *thread_errno_006d0586() = 9;
        *thread_dos_errno_006d058f() = 0;
        return -1;
    }

    const auto block = index >> 5;
    const auto slot = index & 0x1fu;
    if ((crt_descriptor_blocks_00faeb80[block][slot].flags & 1u) == 0) {
        *thread_errno_006d0586() = 9;
        *thread_dos_errno_006d058f() = 0;
        return -1;
    }

    crt_lock_descriptor_006d7d28(descriptor);
    const auto position = crt_seek_descriptor_locked_006d475f(descriptor, distance, origin);
    crt_unlock_descriptor_006d7d87(descriptor);
    return static_cast<std::int32_t>(position);
}

}
