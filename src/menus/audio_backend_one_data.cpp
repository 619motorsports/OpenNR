#include "audio_backend_one.h"

namespace nr2003::menus {

BackendTwoPoolStorage backend_one_storage_00acc9ec{};
IDirectSound* backend_one_sound_00acca08 = nullptr;
IDirectSoundBuffer* backend_one_primary_00acca0c = nullptr;
IDirectSound3DListener* backend_one_listener_00acca10 = nullptr;
AudioBackend* backend_one_current_00acca14 = nullptr;
std::uint32_t backend_one_references_00acca18 = 0;
float backend_one_volume_applied_00748510 = 1.0f;

void* const backend_one_table_006f3d34[5] = {
    reinterpret_cast<void*>(release_backend_one_004f4d00),
    reinterpret_cast<void*>(create_backend_one_buffer_004f4d90),
    reinterpret_cast<void*>(update_backend_one_listener_004f4df0),
    reinterpret_cast<void*>(commit_backend_one_listener_004f4f70),
    reinterpret_cast<void*>(destroy_backend_one_004f5230)
};
void* const backend_one_buffer_table_006f3d48[19] = {
    reinterpret_cast<void*>(destroy_backend_one_buffer_004f52d0),
    reinterpret_cast<void*>(attach_audio_buffer_voice_006c4650),
    reinterpret_cast<void*>(detach_audio_buffer_voice_006c46a0),
    reinterpret_cast<void*>(audio_buffer_voice_slot_004f42f0),
    reinterpret_cast<void*>(update_audio_buffer_voice_006c46d0),
    reinterpret_cast<void*>(mark_audio_buffer_004f4300),
    reinterpret_cast<void*>(restore_native_audio_buffer_006c4200),
    reinterpret_cast<void*>(audio_buffer_ready_004f4310),
    reinterpret_cast<void*>(set_audio_buffer_volume_006c3ff0),
    reinterpret_cast<void*>(set_audio_buffer_rate_006c4020),
    reinterpret_cast<void*>(set_audio_buffer_pan_006c4050),
    reinterpret_cast<void*>(set_audio_buffer_position_006c4080),
    reinterpret_cast<void*>(set_audio_buffer_velocity_006c4120),
    reinterpret_cast<void*>(set_audio_buffer_distance_006c4190),
    reinterpret_cast<void*>(accept_audio_buffer_gain_004f4320),
    reinterpret_cast<void*>(disable_audio_buffer_spatial_006c41c0),
    reinterpret_cast<void*>(enable_audio_buffer_spatial_006c41e0),
    reinterpret_cast<void*>(process_native_audio_buffer_006c4270),
    reinterpret_cast<void*>(audio_buffer_relative_rate_004f4330)
};

}
