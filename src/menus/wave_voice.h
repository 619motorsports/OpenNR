#pragma once
#include "../platform/msvc_alias.h"

#include "wave_factory.h"

namespace nr2003::menus {

#pragma pack(push, 1)
struct WaveVoice {
    void** table;
    std::uint32_t argument_04;
    float scale;
    float root_scale;
    WaveBuffer input;
    std::uint8_t* data;
    std::uint8_t* cursor;
    std::uint32_t unknown_1c;
    std::uint32_t unknown_20;
    std::uint32_t unknown_24;
    std::uint8_t unknown_28;
    std::uint16_t unknown_29;
    std::uint16_t unknown_2b;
    std::uint8_t argument_2d;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(WaveVoice) == 0x2E), "");
NR_ASSERT_LAYOUT_32((offsetof(WaveVoice, scale) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(WaveVoice, root_scale) == 0x0C), "");
NR_ASSERT_LAYOUT_32((offsetof(WaveVoice, input) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(WaveVoice, argument_2d) == 0x2D), "");

struct WaveVoicePool { void* first; void* last; };
NR_ASSERT_LAYOUT_32((sizeof(WaveVoicePool) == 8), "");
extern WaveVoicePool* wave_voice_pool_00a57430;
extern void* wave_voice_table_006f3938[11];
extern void* pcm_voice_table_006f39f4[13];
extern void* mono_11025_voice_table_006f3b3c[13];

WaveVoice* __fastcall initialize_voice_base_004ecf90(WaveVoice*, void*, float, std::int32_t);
void __fastcall set_voice_scale_004ecfc0(WaveVoice*, void*, float);
WaveVoice* __fastcall initialize_pcm_voice_004edb70(WaveVoice*, void*, float, WaveBuffer, std::int32_t);
void check_wave_voice();

}
