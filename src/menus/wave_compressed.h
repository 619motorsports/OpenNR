#pragma once

#include "wave_factory.h"

namespace nr2003::core {
std::int64_t __stdcall divide_signed64_006c6b50(std::int64_t, std::int64_t);
}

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
static_assert(sizeof(CompressedWaveState) == 0x2ED);
static_assert(offsetof(CompressedWaveState, decoder) == 4);
static_assert(offsetof(CompressedWaveState, info) == 0x2D4);
static_assert(offsetof(CompressedWaveState, byte_offset) == 0x2E0);
static_assert(offsetof(CompressedWaveState, valid) == 0x2EC);

struct CompressedWavePool { void* first; void* last; };
extern CompressedWavePool* compressed_wave_pool_00acc8ac;

std::uint32_t __cdecl read_compressed_callback_004f0ba0(void*, std::uint32_t,
    std::uint32_t, CompressedWaveState*);
std::int32_t __cdecl seek_compressed_callback_004f0c90(CompressedWaveState*, std::int64_t, std::int32_t);
std::int32_t __cdecl close_compressed_callback_004f0d40(CompressedWaveState*);
std::int32_t __cdecl tell_compressed_callback_004f0d50(CompressedWaveState*);
void __fastcall dispose_wave_block_004f0f90(WaveBlock*);
void check_wave_compressed_primitives();

struct VorbisCallbacks {
    decltype(&read_compressed_callback_004f0ba0) read;
    decltype(&seek_compressed_callback_004f0c90) seek;
    decltype(&close_compressed_callback_004f0d40) close;
    decltype(&tell_compressed_callback_004f0d50) tell;
};
static_assert(sizeof(VorbisCallbacks) == 16);

std::int32_t __cdecl vorbis_open_callbacks_006befac(CompressedWaveState*, void*,
    const char*, std::int32_t, VorbisCallbacks);
VorbisInfo* __cdecl vorbis_info_006befa6(void*, std::int32_t);
std::int64_t __cdecl vorbis_pcm_total_006befa0(void*, std::int32_t);
std::int32_t __cdecl vorbis_clear_006befb8(void*);

}
