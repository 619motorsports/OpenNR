#pragma once
#include "../platform/msvc_alias.h"

#include "wave_compressed_playback.h"
#include "wave_voice_methods.h"

namespace nr2003::menus {

extern void* const compressed_voice_table_006f3a38[13];
WaveBuffer* __fastcall initialize_empty_wave_buffer_004f1250(WaveBuffer*);
void __fastcall dispose_compressed_voice_004f0fd0(WaveVoice*);
WaveVoice* __fastcall destroy_compressed_voice_004f1230(WaveVoice*, void*, std::uint8_t);
WaveVoice* __fastcall clone_compressed_voice_004f1020(WaveVoice*);
CompressedWaveState* __fastcall compressed_voice_state_004ed680(WaveVoice*);
void __fastcall rebuild_compressed_voice_state_004ed690(WaveVoice*, void*, WaveVoice*);
void __cdecl free_wave_voice_004f1100(WaveVoice*, std::uint32_t);

struct CompressedWavePoolStorage {
    CompressedWavePool pool;
    std::uint8_t* begin;
    std::uint32_t bytes;
    std::uint32_t stride;
    CompressedWaveState entries[32];
};
NR_ASSERT_LAYOUT_32((offsetof(CompressedWavePoolStorage, entries) == 0x14), "");
NR_ASSERT_LAYOUT_32((sizeof(CompressedWavePoolStorage) == 0x5DB4), "");
extern CompressedWavePoolStorage compressed_wave_storage_00ac6af8;

void __cdecl initialize_compressed_pool_004f0b10();
void __cdecl bind_compressed_pool_004f0b90();
std::int32_t __cdecl register_compressed_pool_exit_004f0b60();
void __cdecl finalize_compressed_pool_004f0b70();
std::int32_t __cdecl start_compressed_pool_004f0b00();
void __cdecl start_compressed_pool_binding_004f0b80();
void check_compressed_pool_storage();

}
