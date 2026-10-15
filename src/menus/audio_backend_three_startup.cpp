#include "audio_backend_three.h"
#include "../core/crt_startup.h"

namespace nr2003::menus {

// NR2003.exe 004F43F0 contains only RET (one byte).
void __cdecl finalize_backend_three_pool_004f43f0() {}

std::int32_t __cdecl register_backend_three_pool_exit_004f43e0() {
    return nr2003::core::register_exit_006c4f40(finalize_backend_three_pool_004f43f0);
}

std::int32_t __cdecl start_backend_three_pool_004f4380() {
    initialize_backend_three_pool_004f4390();
    return register_backend_three_pool_exit_004f43e0();
}

}
