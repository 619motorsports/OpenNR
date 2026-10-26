#include "wave_voice_pool.h"

namespace nr2003::menus {

WaveVoicePoolStorage wave_voice_storage_00a57438{};

// Main 004ED270..004ED2BB reloads the stored stride after each link write.
__declspec(noinline) void __cdecl initialize_voice_pool_004ed270() {
    volatile auto* storage = &wave_voice_storage_00a57438;
    const auto base = reinterpret_cast<std::uint32_t>(storage);
    auto cursor = base + 0x14u;
    std::uint32_t stride = 0x2E;
    storage->begin = reinterpret_cast<std::uint8_t*>(cursor);
    storage->bytes = 0x11400;
    storage->stride = stride;
    do {
        *reinterpret_cast<volatile std::uint32_t*>(cursor) = cursor + stride;
        stride = storage->stride;
        cursor += stride;
    } while (cursor < base + 0x11414u);
    cursor -= stride;
    *reinterpret_cast<volatile std::uint32_t*>(cursor) = 0;
    auto* first = storage->begin;
    storage->pool.first = first;
    storage->pool.last = reinterpret_cast<void*>(cursor);
}

// Main 004ED2F0..004ED2FA publishes the shared pool owner.
__declspec(noinline) void __cdecl bind_voice_pool_004ed2f0() {
    *static_cast<WaveVoicePool* volatile*>(&wave_voice_pool_00a57430) = &wave_voice_storage_00a57438.pool;
}

// Main 004F21B0..004F21C1 publishes the new tail before its previous link.
__declspec(noinline) void __cdecl free_wave_voice_004f21b0(WaveVoice* voice, std::uint32_t) {
    volatile auto* pool = *static_cast<WaveVoicePool* volatile*>(&wave_voice_pool_00a57430);
    auto* last = pool->last;
    pool->last = voice;
    *reinterpret_cast<WaveVoice* volatile*>(last) = voice;
}

}
