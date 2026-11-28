#include "wave_voice_pool.h"
#include "core/crt_startup.h"

namespace nr2003::menus {


// Main 004ED270..004ED2BB reloads the stored stride after each link write.
__declspec(noinline) void __cdecl initialize_voice_pool_004ed270() {
    initialize_wave_pool_links<sizeof(WaveVoice)>(wave_voice_storage_00a57438);
}

// Main 004ED260 registers the single RET at 004ED2D0.
static void __cdecl finish_voice_pool_004ed2d0() {}

std::int32_t __cdecl start_voice_pool_004ed260() {
    initialize_voice_pool_004ed270();
    return core::register_exit_006c4f40(finish_voice_pool_004ed2d0);
}

// Main 004ED2F0..004ED2FA publishes the shared pool owner.
__declspec(noinline) void __cdecl bind_voice_pool_004ed2f0() {
    *static_cast<WaveVoicePool* volatile*>(&wave_voice_pool_00a57430) = &wave_voice_storage_00a57438.pool;
}

// Main 004F21B0..004F21C1 publishes the new tail before its previous link.
__declspec(noinline) void __cdecl free_wave_voice_004f21b0(WaveVoice* voice, std::uint32_t) {
    return_wave_pool_item(*static_cast<WaveVoicePool* volatile&>(wave_voice_pool_00a57430), voice);
}

}
