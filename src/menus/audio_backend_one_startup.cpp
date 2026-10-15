#include "audio_backend_one.h"
#include "../core/crt_startup.h"

namespace nr2003::menus {

// NR2003.exe 004F4C70 contains only RET (one byte).
void __cdecl finalize_backend_one_pool_004f4c70() {}

std::int32_t __cdecl register_backend_one_pool_exit_004f4c60() {
    return nr2003::core::register_exit_006c4f40(finalize_backend_one_pool_004f4c70);
}

std::int32_t __cdecl start_backend_one_pool_004f4c00() {
    initialize_backend_one_pool_004f4c10();
    return register_backend_one_pool_exit_004f4c60();
}

}
