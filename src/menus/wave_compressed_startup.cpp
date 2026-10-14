#include "wave_compressed_lifetime.h"
#include "../core/crt_startup.h"

namespace nr2003::menus {

void __cdecl finalize_compressed_pool_004f0b70() {}

std::int32_t __cdecl register_compressed_pool_exit_004f0b60() {
    return nr2003::core::register_exit_006c4f40(finalize_compressed_pool_004f0b70);
}

std::int32_t __cdecl start_compressed_pool_004f0b00() {
    initialize_compressed_pool_004f0b10();
    return register_compressed_pool_exit_004f0b60();
}

void __cdecl start_compressed_pool_binding_004f0b80() {
    bind_compressed_pool_004f0b90();
}

}
