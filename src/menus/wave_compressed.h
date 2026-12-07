#pragma once
#include "../platform/msvc_alias.h"

#include "wave_factory.h"
#include "core/crt_integer_math.h"

namespace nr2003::menus {

struct VorbisInfo;

#pragma pack(push, 1)
struct CompressedWaveState {
    WaveBuffer input;
    std::uint8_t decoder[0x2D0];
    VorbisInfo* info;
    std::int32_t bitstream;
    std::uint32_t pcm_total_low;
    std::int64_t byte_offset;
    std::uint32_t output_bytes;
    std::uint8_t valid;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(CompressedWaveState) == 0x2ED), "");
NR_ASSERT_LAYOUT_32((offsetof(CompressedWaveState, decoder) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(CompressedWaveState, info) == 0x2D4), "");
NR_ASSERT_LAYOUT_32((offsetof(CompressedWaveState, byte_offset) == 0x2E0), "");
NR_ASSERT_LAYOUT_32((offsetof(CompressedWaveState, valid) == 0x2EC), "");

struct CompressedWavePool { void* first; void* last; };
extern CompressedWavePool* compressed_wave_pool_00acc8ac;

std::uint32_t __cdecl read_compressed_callback_004f0ba0(void*, std::uint32_t,
    std::uint32_t, CompressedWaveState*);
std::int32_t __cdecl seek_compressed_callback_004f0c90(CompressedWaveState*, std::int64_t, std::int32_t);
std::int32_t __cdecl close_compressed_callback_004f0d40(CompressedWaveState*);
std::int32_t __cdecl tell_compressed_callback_004f0d50(CompressedWaveState*);
void __fastcall dispose_wave_block_004f0f90(WaveBlock*);
void check_wave_compressed_primitives();

}

namespace nr2003::server {
menus::CompressedWaveState* __cdecl allocate_compressed_state_004f0890(std::uint32_t);
menus::CompressedWaveState* __fastcall initialize_compressed_state_004f0870(menus::CompressedWaveState*);
void __cdecl free_compressed_state_004f08b0(menus::CompressedWaveState*, std::uint32_t);
bool __fastcall decode_compressed_wave_004f08d0(menus::CompressedWaveState*, void*, menus::WaveBuffer,
    std::uint16_t*, std::uint32_t*);
void __fastcall close_compressed_wave_004f0a00(menus::CompressedWaveState*);
}
