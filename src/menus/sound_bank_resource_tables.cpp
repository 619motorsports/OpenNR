#include "sound_bank_resource.h"
#include "audio_backend_two.h"

#pragma section(".rdata", read)

#if !defined(NR2003_SERVER_AUDIO)
namespace nr2003::menus {

__declspec(allocate(".rdata")) void* sound_bank_base_table_006f38fc[15] = {
    reinterpret_cast<void*>(delete_sound_bank_base_004eceb0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(sound_bank_sentinel_004eb190),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(finish_sound_bank_voice_004ebe10),
    reinterpret_cast<void*>(reset_sound_bank_children_004eb160),
    reinterpret_cast<void*>(forward_sound_bank_value_004ec020),
    reinterpret_cast<void*>(sound_bank_child_metric_004ec170),
    reinterpret_cast<void*>(update_sound_bank_weights_004eb260),
    reinterpret_cast<void*>(sound_bank_active_004eb470),
    reinterpret_cast<void*>(sound_bank_enabled_004eb4c0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(sound_bank_unit_scale_004ecea0),
    reinterpret_cast<void*>(finish_sound_bank_base_004ec2a0)
};
__declspec(allocate(".rdata")) void* sound_bank_zero_table_006f396c[15] = {
    reinterpret_cast<void*>(delete_sound_bank_zero_004ecf30),
    reinterpret_cast<void*>(clone_sound_bank_zero_004ecc00),
    reinterpret_cast<void*>(sound_bank_sentinel_004eb190),
    reinterpret_cast<void*>(process_sound_bank_zero_004ec530),
    reinterpret_cast<void*>(finish_sound_bank_voice_004ebe10),
    reinterpret_cast<void*>(reset_sound_bank_children_004eb160),
    reinterpret_cast<void*>(forward_sound_bank_value_004ec020),
    reinterpret_cast<void*>(sound_bank_child_metric_004ec170),
    reinterpret_cast<void*>(update_sound_bank_weights_004eb260),
    reinterpret_cast<void*>(sound_bank_active_004eb470),
    reinterpret_cast<void*>(sound_bank_enabled_004eb4c0),
    reinterpret_cast<void*>(sound_bank_zero_rate_004ecb70),
    reinterpret_cast<void*>(sound_bank_zero_blend_004ecba0),
    reinterpret_cast<void*>(sound_bank_zero_metric_004ec610),
    reinterpret_cast<void*>(render_sound_bank_zero_004ec640)
};
__declspec(allocate(".rdata")) void* sound_bank_one_table_006f39b0[15] = {
    reinterpret_cast<void*>(delete_sound_bank_one_004ecf60),
    reinterpret_cast<void*>(clone_sound_bank_one_004ece80),
    reinterpret_cast<void*>(sound_bank_sentinel_004eb190),
    reinterpret_cast<void*>(process_sound_bank_one_004ecd60),
    reinterpret_cast<void*>(finish_sound_bank_voice_004ebe10),
    reinterpret_cast<void*>(reset_sound_bank_children_004eb160),
    reinterpret_cast<void*>(forward_sound_bank_value_004ec020),
    reinterpret_cast<void*>(sound_bank_child_metric_004ec170),
    reinterpret_cast<void*>(update_sound_bank_weights_004eb260),
    reinterpret_cast<void*>(sound_bank_active_004eb470),
    reinterpret_cast<void*>(sound_bank_enabled_004eb4c0),
    reinterpret_cast<void*>(sound_bank_one_rate_004ecdb0),
    reinterpret_cast<void*>(sound_bank_one_blend_004ecde0),
    reinterpret_cast<void*>(sound_bank_unit_scale_004ecea0),
    reinterpret_cast<void*>(finish_sound_bank_base_004ec2a0)
};

}

#else
namespace nr2003::server {

void __cdecl pure_call_006c45d0();

__declspec(allocate(".rdata")) void* sound_bank_base_table_006f28fc[15] = {
    reinterpret_cast<void*>(delete_sound_bank_base_004ec9c0),
    reinterpret_cast<void*>(pure_call_006c45d0),
    reinterpret_cast<void*>(sound_bank_sentinel_004eaca0),
    reinterpret_cast<void*>(pure_call_006c45d0),
    reinterpret_cast<void*>(finish_sound_bank_voice_004eb920),
    reinterpret_cast<void*>(reset_sound_bank_children_004eac70),
    reinterpret_cast<void*>(forward_sound_bank_value_004ebb30),
    reinterpret_cast<void*>(sound_bank_child_metric_004ebc80),
    reinterpret_cast<void*>(update_sound_bank_weights_004ead70),
    reinterpret_cast<void*>(sound_bank_active_004eaf80),
    reinterpret_cast<void*>(sound_bank_enabled_004eafd0),
    reinterpret_cast<void*>(pure_call_006c45d0),
    reinterpret_cast<void*>(pure_call_006c45d0),
    reinterpret_cast<void*>(sound_bank_unit_scale_004ec9b0),
    reinterpret_cast<void*>(finish_sound_bank_base_004ebdb0)
};
__declspec(allocate(".rdata")) void* sound_bank_zero_table_006f296c[15] = {
    reinterpret_cast<void*>(delete_sound_bank_zero_004eca40),
    reinterpret_cast<void*>(clone_sound_bank_zero_004ec710),
    reinterpret_cast<void*>(sound_bank_sentinel_004eaca0),
    reinterpret_cast<void*>(process_sound_bank_zero_004ec040),
    reinterpret_cast<void*>(finish_sound_bank_voice_004eb920),
    reinterpret_cast<void*>(reset_sound_bank_children_004eac70),
    reinterpret_cast<void*>(forward_sound_bank_value_004ebb30),
    reinterpret_cast<void*>(sound_bank_child_metric_004ebc80),
    reinterpret_cast<void*>(update_sound_bank_weights_004ead70),
    reinterpret_cast<void*>(sound_bank_active_004eaf80),
    reinterpret_cast<void*>(sound_bank_enabled_004eafd0),
    reinterpret_cast<void*>(sound_bank_zero_rate_004ec680),
    reinterpret_cast<void*>(sound_bank_zero_blend_004ec6b0),
    reinterpret_cast<void*>(sound_bank_zero_metric_004ec120),
    reinterpret_cast<void*>(render_sound_bank_zero_004ec150)
};
__declspec(allocate(".rdata")) void* sound_bank_one_table_006f29b0[15] = {
    reinterpret_cast<void*>(delete_sound_bank_one_004eca70),
    reinterpret_cast<void*>(clone_sound_bank_one_004ec990),
    reinterpret_cast<void*>(sound_bank_sentinel_004eaca0),
    reinterpret_cast<void*>(process_sound_bank_one_004ec870),
    reinterpret_cast<void*>(finish_sound_bank_voice_004eb920),
    reinterpret_cast<void*>(reset_sound_bank_children_004eac70),
    reinterpret_cast<void*>(forward_sound_bank_value_004ebb30),
    reinterpret_cast<void*>(sound_bank_child_metric_004ebc80),
    reinterpret_cast<void*>(update_sound_bank_weights_004ead70),
    reinterpret_cast<void*>(sound_bank_active_004eaf80),
    reinterpret_cast<void*>(sound_bank_enabled_004eafd0),
    reinterpret_cast<void*>(sound_bank_one_rate_004ec8c0),
    reinterpret_cast<void*>(sound_bank_one_blend_004ec8f0),
    reinterpret_cast<void*>(sound_bank_unit_scale_004ec9b0),
    reinterpret_cast<void*>(finish_sound_bank_base_004ebdb0)
};

}
#endif
