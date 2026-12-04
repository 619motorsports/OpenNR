#pragma once

#include "audio_buffer_layout.h"

namespace nr2003::menus {

extern BackendTwoPoolStorage backend_one_storage_00acc9ec;
extern IDirectSound* backend_one_sound_00acca08;
extern IDirectSoundBuffer* backend_one_primary_00acca0c;
extern IDirectSound3DListener* backend_one_listener_00acca10;
extern AudioBackend* backend_one_current_00acca14;
extern std::uint32_t backend_one_references_00acca18;
extern float backend_one_volume_applied_00748510;
extern void* const backend_one_table_006f3d34[5];
extern void* const backend_one_buffer_table_006f3d48[19];

std::int32_t __cdecl start_backend_one_pool_004f4c00();
void __cdecl initialize_backend_one_pool_004f4c10();
std::int32_t __cdecl register_backend_one_pool_exit_004f4c60();
void __cdecl finalize_backend_one_pool_004f4c70();
void __fastcall release_backend_one_004f4d00(AudioBackend*);
void __fastcall dispose_backend_one_004f4d40(AudioBackend*);
AudioBackend* __cdecl allocate_backend_one_004f4d50(std::uint32_t);
void __cdecl free_backend_one_004f4d70(AudioBackend*, std::uint32_t);
void* __fastcall create_backend_one_buffer_004f4d90(AudioBackend*, void*, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall update_backend_one_listener_004f4df0(AudioBackend*, void*, void*);
void __fastcall commit_backend_one_listener_004f4f70(AudioBackend*);
std::uint8_t __cdecl open_backend_one_004f4f80(HWND, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl close_backend_one_004f5130();
std::uint8_t __cdecl set_backend_one_format_004f5190(IDirectSoundBuffer*, std::uint16_t,
    std::uint16_t, std::uint32_t, std::uint16_t);
AudioBackend* __fastcall destroy_backend_one_004f5230(AudioBackend*, void*, std::uint8_t);
void* __fastcall initialize_backend_one_buffer_004f5250(void*, void*, IDirectSound*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void* __cdecl allocate_backend_one_buffer_004f5290(std::uint32_t);
void __cdecl free_backend_one_buffer_004f52b0(void*, std::uint32_t);
void* __fastcall destroy_backend_one_buffer_004f52d0(void*, void*, std::uint8_t);

}
