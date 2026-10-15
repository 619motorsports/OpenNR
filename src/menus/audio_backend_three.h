#pragma once

#include "audio_buffer_layout.h"

namespace nr2003::menus {

extern BackendTwoPoolStorage backend_three_storage_00acc9bc;
extern IDirectSound* backend_three_sound_00acc9d8;
extern IDirectSoundBuffer* backend_three_primary_00acc9dc;
extern IDirectSound3DListener* backend_three_listener_00acc9e0;
extern AudioBackend* backend_three_current_00acc9e4;
extern std::uint32_t backend_three_references_00acc9e8;
extern float backend_three_volume_applied_0074850c;
extern void* const backend_three_table_006f3cd4[5];
extern void* const backend_three_buffer_table_006f3ce8[19];
extern const GUID backend_three_listener_properties_006faaa0;
extern const GUID backend_three_buffer_properties_006faab0;
extern const GUID backend_three_class_006faae0;
extern const GUID audio_property_iid_006fb1b0;
extern const GUID backend_three_fallback_class_006fb240;
extern const float backend_three_gain_scale_006ed6e4;

std::int32_t __cdecl start_backend_three_pool_004f4380();
void __cdecl initialize_backend_three_pool_004f4390();
std::int32_t __cdecl register_backend_three_pool_exit_004f43e0();
void __cdecl finalize_backend_three_pool_004f43f0();
void __fastcall release_backend_three_004f4480(AudioBackend*);
void __fastcall dispose_backend_three_004f44c0(AudioBackend*);
AudioBackend* __cdecl allocate_backend_three_004f44d0(std::uint32_t);
void __cdecl free_backend_three_004f44f0(AudioBackend*, std::uint32_t);
void* __fastcall create_backend_three_buffer_004f4510(AudioBackend*, void*, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall update_backend_three_listener_004f4570(AudioBackend*, void*, void*);
void __fastcall commit_backend_three_listener_004f46f0(AudioBackend*);
std::uint8_t __cdecl open_backend_three_004f4700(HWND, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl close_backend_three_004f48f0();
std::uint8_t __cdecl set_backend_three_format_004f4950(IDirectSoundBuffer*, std::uint16_t,
    std::uint16_t, std::uint32_t, std::uint16_t);
AudioBackend* __fastcall destroy_backend_three_004f49f0(AudioBackend*, void*, std::uint8_t);
void* __fastcall initialize_backend_three_buffer_004f4a10(void*, void*, IDirectSound*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void* __cdecl allocate_backend_three_buffer_004f4aa0(std::uint32_t);
void __cdecl free_backend_three_buffer_004f4ac0(void*, std::uint32_t);
void* __fastcall destroy_backend_three_buffer_004f4be0(void*, void*, std::uint8_t);
std::uint8_t __fastcall set_backend_three_gain_004f4ae0(void*, void*, float);
std::uint8_t __fastcall prepare_backend_three_properties_004f4b30(void*);

}
