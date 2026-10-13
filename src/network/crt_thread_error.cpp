#include "crt_thread.h"

namespace nr2003::core {

std::int32_t* __cdecl thread_errno_006d0586() {
    return &get_thread_data_006cfaf9()->errno_value;
}

DWORD* __cdecl thread_dos_errno_006d058f() {
    return &get_thread_data_006cfaf9()->dos_errno;
}

void __cdecl map_thread_error_006d0513(DWORD error) {
    *thread_dos_errno_006d058f() = error;
    for (const auto& entry : crt_error_map_0075d870) {
        if (error == entry.os_error) {
            *thread_errno_006d0586() = entry.errno_value;
            return;
        }
    }
    if (error > 18 && error < 37) {
        *thread_errno_006d0586() = 13;
        return;
    }
    if (error > 187 && error < 203) {
        *thread_errno_006d0586() = 8;
        return;
    }
    *thread_errno_006d0586() = 22;
}

}
