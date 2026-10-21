#pragma once

#include "session_voice_load.h"
#include "../menus/wave_voice.h"

namespace nr2003::core {
void* __cdecl create_session_voice_004ed9c0(void*, std::uint32_t, const WAVEFORMATEX*,
    std::uint32_t, std::uint32_t, std::uint32_t*, std::uint16_t*, std::uint16_t*);
menus::WaveBuffer* __fastcall clear_session_wave_buffer_004f1250(menus::WaveBuffer*);
menus::WaveVoice* __cdecl allocate_session_voice_004f2860(std::uint32_t);
menus::WaveVoice* __cdecl allocate_session_voice_004f2f50(std::uint32_t);
menus::WaveVoice* __cdecl allocate_session_voice_004f25d0(std::uint32_t);
menus::WaveVoice* __fastcall initialize_session_voice_004f2720(menus::WaveVoice*, void*, std::uint32_t, std::uint32_t, void*);
menus::WaveVoice* __fastcall initialize_session_voice_004f2e10(menus::WaveVoice*, void*, std::uint32_t, std::uint32_t, void*);
menus::WaveVoice* __fastcall initialize_session_voice_004f2490(menus::WaveVoice*, void*, std::uint32_t, std::uint32_t, void*);
extern void* const session_voice_table_006f3ba4[];
extern void* const session_voice_table_006f3bd8[];
extern void* const session_voice_table_006f3b70[];
}
