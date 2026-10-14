#include "audio_backend_two.h"
#include "../core/crt_startup.h"

namespace nr2003::menus {

void __cdecl finalize_backend_two_pool_004f3c90() {}

std::int32_t __cdecl register_backend_two_pool_exit_004f3c80() {
    return nr2003::core::register_exit_006c4f40(finalize_backend_two_pool_004f3c90);
}

std::int32_t __cdecl start_backend_two_pool_004f3c20() {
    initialize_backend_two_pool_004f3c30();
    return register_backend_two_pool_exit_004f3c80();
}

}
