#pragma once

#include "audio_root.h"
#include <Windows.h>
#include <mmsystem.h>
#include <dsound.h>

namespace nr2003::menus {

struct AudioBackend { void** table; };
static_assert(sizeof(AudioBackend) == 4);
struct BackendTwoPoolStorage {
    void* first;
    void* last;
    std::uint8_t* begin;
    std::uint32_t bytes;
    std::uint32_t stride;
    AudioBackend entries[2];
};
static_assert(offsetof(BackendTwoPoolStorage, entries) == 20);
static_assert(sizeof(BackendTwoPoolStorage) == 28);
static_assert(sizeof(DSCAPS) == 96);
static_assert(offsetof(DSCAPS, dwMinSecondarySampleRate) == 8);
static_assert(sizeof(DSBUFFERDESC) == 36);
static_assert(sizeof(WAVEFORMATEX) == 18);
static_assert(sizeof(GUID) == 16);

extern BackendTwoPoolStorage backend_two_storage_00acc98c;
extern IDirectSound* backend_two_sound_00acc9a8;
extern IDirectSoundBuffer* backend_two_primary_00acc9ac;
extern IDirectSound3DListener* backend_two_listener_00acc9b0;
extern AudioBackend* backend_two_current_00acc9b4;
extern std::uint32_t backend_two_references_00acc9b8;
extern void* const backend_two_table_006f3c70[5];
extern void* const audio_backend_base_table_006ff9b4[5];
extern const GUID listener_iid_006fb200;

AudioBackend* __fastcall initialize_audio_backend_base_006c3970(AudioBackend*);
void __fastcall dispose_audio_backend_base_006c3980(AudioBackend*);
AudioBackend* __fastcall destroy_audio_backend_base_006c3990(AudioBackend*, void*, std::uint8_t);
void __cdecl delete_no_track_object_00401cf0(void*);
void __cdecl pure_call_006c4ac0();
AudioBackend* __cdecl allocate_backend_two_004f3d70(std::uint32_t);
void __cdecl free_backend_two_004f3d90(AudioBackend*, std::uint32_t);
void __cdecl initialize_backend_two_pool_004f3c30();
void __cdecl finalize_backend_two_pool_004f3c90();
std::int32_t __cdecl register_backend_two_pool_exit_004f3c80();
std::int32_t __cdecl start_backend_two_pool_004f3c20();
void __fastcall dispose_backend_two_004f3d60(AudioBackend*);
AudioBackend* __fastcall destroy_backend_two_004f4250(AudioBackend*, void*, std::uint8_t);
void __fastcall release_backend_two_004f3d20(AudioBackend*);
void* __fastcall create_backend_two_buffer_004f3db0(AudioBackend*, void*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall update_backend_two_listener_004f3e10(AudioBackend*, void*, void*);
void __fastcall commit_backend_two_listener_004f3f90(AudioBackend*);
std::uint8_t __cdecl open_backend_two_004f3fa0(HWND, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl close_backend_two_004f4150();
std::uint8_t __cdecl set_backend_two_format_004f41b0(IDirectSoundBuffer*, std::uint16_t,
    std::uint16_t, std::uint32_t, std::uint16_t);
HRESULT __stdcall create_direct_sound_0061bb40(const GUID*, IDirectSound**, IUnknown*);
void __cdecl set_audio_rate_limits_006c3b10(std::uint32_t, std::uint32_t);
void check_backend_two_pool();

}
