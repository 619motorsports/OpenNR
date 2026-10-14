#include "audio_buffer_layout.h"

namespace nr2003::menus {

#define BUFFER_COMMON_SLOTS \
    reinterpret_cast<void*>(attach_audio_buffer_voice_006c4650), \
    reinterpret_cast<void*>(detach_audio_buffer_voice_006c46a0), \
    reinterpret_cast<void*>(audio_buffer_voice_slot_004f42f0), \
    reinterpret_cast<void*>(update_audio_buffer_voice_006c46d0), \
    reinterpret_cast<void*>(mark_audio_buffer_004f4300)
#define BUFFER_NATIVE_SLOTS \
    reinterpret_cast<void*>(restore_native_audio_buffer_006c4200), \
    reinterpret_cast<void*>(audio_buffer_ready_004f4310), \
    reinterpret_cast<void*>(set_audio_buffer_volume_006c3ff0), \
    reinterpret_cast<void*>(set_audio_buffer_rate_006c4020), \
    reinterpret_cast<void*>(set_audio_buffer_pan_006c4050), \
    reinterpret_cast<void*>(set_audio_buffer_position_006c4080), \
    reinterpret_cast<void*>(set_audio_buffer_velocity_006c4120), \
    reinterpret_cast<void*>(set_audio_buffer_distance_006c4190), \
    reinterpret_cast<void*>(accept_audio_buffer_gain_004f4320), \
    reinterpret_cast<void*>(disable_audio_buffer_spatial_006c41c0), \
    reinterpret_cast<void*>(enable_audio_buffer_spatial_006c41e0), \
    reinterpret_cast<void*>(process_native_audio_buffer_006c4270), \
    reinterpret_cast<void*>(audio_buffer_relative_rate_004f4330)

void* const backend_two_buffer_table_006f3c88[19] = {
    reinterpret_cast<void*>(destroy_backend_two_buffer_004f4360), BUFFER_COMMON_SLOTS, BUFFER_NATIVE_SLOTS};
void* const native_audio_buffer_table_006ff9d0[19] = {
    reinterpret_cast<void*>(destroy_native_audio_buffer_006c45d0), BUFFER_COMMON_SLOTS, BUFFER_NATIVE_SLOTS};
void* const audio_buffer_base_table_006ffa20[19] = {
    reinterpret_cast<void*>(destroy_audio_buffer_base_006c4960), BUFFER_COMMON_SLOTS,
    reinterpret_cast<void*>(restore_audio_buffer_base_006c4940),
    reinterpret_cast<void*>(pure_call_006c4ac0), reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0), reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0), reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0), reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0), reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(audio_buffer_base_rate_006c4950)};

#undef BUFFER_COMMON_SLOTS
#undef BUFFER_NATIVE_SLOTS

}
