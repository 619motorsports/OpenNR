#pragma once

#include "wave_voice.h"

namespace nr2003::menus {

struct WaveVoicePoolStorage {
    WaveVoicePool pool;
    std::uint8_t* begin;
    std::uint32_t bytes;
    std::uint32_t stride;
    std::uint8_t entries[0x11400];
};
static_assert(offsetof(WaveVoicePoolStorage, entries) == 0x14);
static_assert(sizeof(WaveVoicePoolStorage) == 0x11414);
extern WaveVoicePoolStorage wave_voice_storage_00a57438;

void __cdecl initialize_voice_pool_004ed270();
void __cdecl bind_voice_pool_004ed2f0();
void __cdecl free_wave_voice_004f21b0(WaveVoice*, std::uint32_t);
void check_wave_voice_pool();

}
