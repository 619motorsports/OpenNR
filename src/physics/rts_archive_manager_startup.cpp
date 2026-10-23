#include "rts_archive_manager_startup.h"
#include "rts_archive_manager.h"
#include "rts_native_crt_startup.h"

namespace nr::physics {

#pragma runtime_checks("", off)
// RTS 10007B70, 10 bytes. The existing CRT slot ignores the returned EAX.
__declspec(naked) void __cdecl rts_initializer_10007b70() {
    __asm {
        call rts_archive_manager_construct_global_10007b80
        jmp rts_archive_manager_register_exit_10007b90
    }
}

// RTS 10007B80, 10 bytes. Keep the actual receiver and original return address.
__declspec(naked) void* __cdecl rts_archive_manager_construct_global_10007b80() {
    __asm {
        mov ecx, offset rts_archive_manager_1003ca10
        jmp RtsArchiveManagerOpaque::initialize_10009870
    }
}

// RTS 10007B90, 12 bytes. Preserve the registration status without normalizing it.
__declspec(naked) int __cdecl rts_archive_manager_register_exit_10007b90() {
    __asm {
        push offset rts_archive_manager_destroy_global_10007ba0
        call rts_register_exit_100167b9
        pop ecx
        ret
    }
}

// RTS 10007BA0, 10 bytes. The callback tail calls the complete existing destructor.
__declspec(naked) void __cdecl rts_archive_manager_destroy_global_10007ba0() {
    __asm {
        mov ecx, offset rts_archive_manager_1003ca10
        jmp RtsArchiveManagerOpaque::destroy_100098e0
    }
}
#pragma runtime_checks("", restore)

}
