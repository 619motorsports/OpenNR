#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>
#include <Windows.h>
#include <mmsystem.h>

class PapyFile;

namespace nr2003::menus {

struct PapyFile;
struct WaveBlock { std::uint32_t references; std::int32_t size; };
struct WaveBuffer { WaveBlock* block; };
NR_ASSERT_LAYOUT_32((sizeof(WaveBlock) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(WaveBuffer) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(WAVEFORMATEX) == 18), "");
NR_ASSERT_LAYOUT_32((sizeof(MMIOINFO) == 0x48), "");
NR_ASSERT_LAYOUT_32((sizeof(MMCKINFO) == 0x14), "");

WaveBuffer* __fastcall copy_wave_buffer_004ee120(WaveBuffer*, void*, const WaveBuffer*);
WaveBuffer* __fastcall copy_wave_buffer_004ee190(WaveBuffer*, void*, const WaveBuffer*);
WaveBuffer* __fastcall initialize_wave_buffer_004ee1b0(WaveBuffer*, void*, WaveBlock*);
WaveBlock* __fastcall initialize_wave_block_004ee1d0(WaveBlock*, void*, std::int32_t, const std::uint8_t*);
bool __cdecl open_wave_memory_004ede40(const WaveBuffer*, HMMIO*);
void __cdecl close_wave_memory_004ee100(HMMIO*);
bool __cdecl read_wave_file_004edc80(PapyFile*, WaveBuffer*, std::int32_t);
bool __cdecl read_wave_header_004edea0(const HMMIO*, MMCKINFO*, WAVEFORMATEX*);
bool __cdecl read_wave_data_004edff0(const HMMIO*, MMCKINFO*, WaveBuffer*);
bool __cdecl decode_wave_input_004edda0(const WaveBuffer*, WaveBuffer*, std::uint16_t*,
    std::uint16_t*, std::uint32_t*, std::uint16_t*);
void check_wave_input_primitives();

}

namespace nr2003::server {

bool __cdecl read_wave_file_004ed790(::PapyFile*, menus::WaveBuffer*, std::int32_t);
bool __cdecl decode_wave_input_004ed8b0(const menus::WaveBuffer*, menus::WaveBuffer*,
    std::uint16_t*, std::uint16_t*, std::uint32_t*, std::uint16_t*);
menus::WaveBuffer* __fastcall copy_wave_buffer_004edc30(menus::WaveBuffer*, void*, const menus::WaveBuffer*);
menus::WaveBuffer* __fastcall copy_wave_buffer_004edca0(menus::WaveBuffer*, void*, const menus::WaveBuffer*);

}
