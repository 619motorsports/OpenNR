#pragma once
#include "../platform/msvc_alias.h"

#include "audio_backend_two.h"

namespace nr2003::menus {

struct ListenerSnapshot { float matrix[9]; float position[3]; };
NR_ASSERT_LAYOUT_32((sizeof(ListenerSnapshot) == 48), "");
NR_ASSERT_LAYOUT_32((offsetof(ListenerSnapshot, position) == 36), "");
extern ListenerSnapshot listener_snapshot_00f9ddbc;
extern std::int32_t listener_mode_00748430;
extern float audio_volume_00748504;
extern float audio_volume_applied_00748508;
extern std::uint32_t audio_min_rate_0075ca34;
extern std::uint32_t audio_max_rate_0075ca38;
extern const GUID direct_sound_class_006fc530;
extern const GUID direct_sound_iid_006fb220;
extern const GUID vendor_audio_iid_006fc550;
extern const std::uint64_t audio_volume_threshold_006f3c68;
extern const std::uint64_t audio_volume_scale_006ee688;

void __cdecl initialize_audio_com_0061bb20();
HRESULT __stdcall direct_sound_fallback_0061b830(const GUID*, IDirectSound**, IUnknown*);
std::int32_t __cdecl current_listener_mode_004efd80();
std::int32_t __cdecl convert_audio_volume_006c3b70(float);
std::uint32_t __cdecl transform_listener_vector_005f6dc0(float*, const float*, const float*);
void update_backend_listener(void* handle, IDirectSound3DListener* volatile& listener_source,
    IDirectSoundBuffer* volatile& primary_source, const volatile std::int32_t& mode,
    volatile ListenerSnapshot& snapshot, const volatile float& volume, volatile float& applied);
std::int32_t convert_audio_volume_bits(std::uint32_t volume_bits);
namespace audio_transform_detail {
void __cdecl dot(float*,const volatile float*,const volatile float*,const volatile float*,
    const volatile float*,const volatile float*,const volatile float*);
}
void* __cdecl allocate_backend_two_buffer_004f42b0(std::uint32_t);
void* __fastcall initialize_backend_two_buffer_004f4270(void*, void*, IDirectSound*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void check_audio_volume();

}
