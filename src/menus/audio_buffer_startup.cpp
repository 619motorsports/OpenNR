#include "audio_buffer_layout.h"
#include "../core/crt_startup.h"

namespace nr2003::menus {

void __cdecl finalize_audio_buffer_pool_006c3c70() {}

std::int32_t __cdecl register_audio_buffer_pool_exit_006c3c60() {
    return nr2003::core::register_exit_006c4f40(finalize_audio_buffer_pool_006c3c70);
}

std::int32_t __cdecl start_audio_buffer_pool_006c3c00() {
    initialize_audio_buffer_pool_006c3c10();
    return register_audio_buffer_pool_exit_006c3c60();
}

void __cdecl bind_audio_buffer_pool_006c3c90() {
    audio_buffer_pool_00f9ddf0 = &audio_buffer_storage_00f9ddf8;
}

void __cdecl start_audio_buffer_pool_binding_006c3c80() {
    bind_audio_buffer_pool_006c3c90();
}

}
