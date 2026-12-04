#include "audio_registration_state.h"
#include "../core/crt_startup.h"

namespace nr2003::menus {

void __cdecl initialize_audio_registration_ring_004ee6e0() {
    initialize_audio_reference_ring(audio_registration_ring_00a6bff0,
        audio_registration_head_00a6c1f0, audio_registration_tail_00a6c1f4);
}

void __cdecl initialize_audio_completed_ring_004ee780() {
    initialize_audio_reference_ring(audio_completed_ring_00a6bd80, audio_completed_head_00a6bf80, audio_completed_tail_00a6bf84);
}

void __cdecl dispose_audio_registration_ring_004ee740() {
    dispose_audio_reference_ring(audio_registration_ring_00a6bff0);
}

void __cdecl dispose_audio_completed_ring_004ee7e0() {
    dispose_audio_reference_ring(audio_completed_ring_00a6bd80);
}

std::int32_t __cdecl register_audio_registration_ring_exit_004ee730() {
    return nr2003::core::register_exit_006c4f40(dispose_audio_registration_ring_004ee740);
}

std::int32_t __cdecl start_audio_registration_ring_004ee6d0() {
    initialize_audio_registration_ring_004ee6e0();
    return register_audio_registration_ring_exit_004ee730();
}

std::int32_t __cdecl register_audio_completed_ring_exit_004ee7d0() {
    return nr2003::core::register_exit_006c4f40(dispose_audio_completed_ring_004ee7e0);
}

std::int32_t __cdecl start_audio_completed_ring_004ee770() {
    initialize_audio_completed_ring_004ee780();
    return register_audio_completed_ring_exit_004ee7d0();
}

}
