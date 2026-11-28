#include "rts_archive_manager_startup.h"
#include "rts_archive_manager.h"
#include "rts_native_crt_startup.h"

namespace nr::physics {

// RTS 10007B70, 10 bytes. The existing CRT slot ignores the returned EAX.
void __cdecl rts_initializer_10007b70() {
    rts_archive_manager_construct_global_10007b80();
    rts_archive_manager_register_exit_10007b90();
}

// RTS 10007B80, 10 bytes. Initialize the real shared receiver and return its result.
void* __cdecl rts_archive_manager_construct_global_10007b80() {
    return reinterpret_cast<RtsArchiveManagerOpaque*>(rts_archive_manager_1003ca10)->initialize_10009870();
}

// RTS 10007B90, 12 bytes. Preserve the registration status without normalizing it.
int __cdecl rts_archive_manager_register_exit_10007b90() {
    return rts_register_exit_100167b9(rts_archive_manager_destroy_global_10007ba0);
}

// RTS 10007BA0, 10 bytes. Invoke the complete existing destructor on the real receiver.
void __cdecl rts_archive_manager_destroy_global_10007ba0() {
    reinterpret_cast<RtsArchiveManagerOpaque*>(rts_archive_manager_1003ca10)->destroy_100098e0();
}

}
