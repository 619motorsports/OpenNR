#include "audio_backend_three.h"

namespace nr2003::menus {

BackendTwoPoolStorage backend_three_storage_00acc9bc{};
IDirectSound* backend_three_sound_00acc9d8 = nullptr;
IDirectSoundBuffer* backend_three_primary_00acc9dc = nullptr;
IDirectSound3DListener* backend_three_listener_00acc9e0 = nullptr;
AudioBackend* backend_three_current_00acc9e4 = nullptr;
std::uint32_t backend_three_references_00acc9e8 = 0;
float backend_three_volume_applied_0074850c = 1.0f;
const GUID backend_three_listener_properties_006faaa0 = {0x0306A6A8, 0xB224, 0x11D2,
    {0x99, 0xE5, 0, 0, 0xE8, 0xD8, 0xC7, 0x22}};
const GUID backend_three_buffer_properties_006faab0 = {0x0306A6A7, 0xB224, 0x11D2,
    {0x99, 0xE5, 0, 0, 0xE8, 0xD8, 0xC7, 0x22}};
const GUID backend_three_class_006faae0 = {0x4FF53B81, 0x1CE0, 0x11D3,
    {0xAA, 0xB8, 0, 0xA0, 0xC9, 0x59, 0x49, 0xD5}};
const GUID audio_property_iid_006fb1b0 = {0x31EFAC30, 0x515C, 0x11D0,
    {0xA9, 0xAA, 0, 0xAA, 0, 0x61, 0xBE, 0x93}};
const GUID backend_three_fallback_class_006fb240 = {0x47D4D946, 0x62E8, 0x11CF,
    {0x93, 0xBC, 0x44, 0x45, 0x53, 0x54, 0, 0}};
const float backend_three_gain_scale_006ed6e4 = -10000.0f;

void* const backend_three_table_006f3cd4[5] = {
    reinterpret_cast<void*>(release_backend_three_004f4480),
    reinterpret_cast<void*>(create_backend_three_buffer_004f4510),
    reinterpret_cast<void*>(update_backend_three_listener_004f4570),
    reinterpret_cast<void*>(commit_backend_three_listener_004f46f0),
    reinterpret_cast<void*>(destroy_backend_three_004f49f0)
};
void* const backend_three_buffer_table_006f3ce8[19] = {
    reinterpret_cast<void*>(destroy_backend_three_buffer_004f4be0),
    reinterpret_cast<void*>(attach_audio_buffer_voice_006c4650),
    reinterpret_cast<void*>(detach_audio_buffer_voice_006c46a0),
    reinterpret_cast<void*>(audio_buffer_voice_slot_004f42f0),
    reinterpret_cast<void*>(update_audio_buffer_voice_006c46d0),
    reinterpret_cast<void*>(mark_audio_buffer_004f4300),
    reinterpret_cast<void*>(restore_native_audio_buffer_006c4200),
    reinterpret_cast<void*>(prepare_backend_three_properties_004f4b30),
    reinterpret_cast<void*>(set_audio_buffer_volume_006c3ff0),
    reinterpret_cast<void*>(set_audio_buffer_rate_006c4020),
    reinterpret_cast<void*>(set_audio_buffer_pan_006c4050),
    reinterpret_cast<void*>(set_audio_buffer_position_006c4080),
    reinterpret_cast<void*>(set_audio_buffer_velocity_006c4120),
    reinterpret_cast<void*>(set_audio_buffer_distance_006c4190),
    reinterpret_cast<void*>(set_backend_three_gain_004f4ae0),
    reinterpret_cast<void*>(disable_audio_buffer_spatial_006c41c0),
    reinterpret_cast<void*>(enable_audio_buffer_spatial_006c41e0),
    reinterpret_cast<void*>(process_native_audio_buffer_006c4270),
    reinterpret_cast<void*>(audio_buffer_relative_rate_004f4330)
};

}
