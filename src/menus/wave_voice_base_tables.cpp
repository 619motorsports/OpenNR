#include "wave_voice_methods.h"
#include "sound_dispatch_voice.h"

namespace nr2003::menus {

void* wave_voice_table_006f3938[11] = {
    reinterpret_cast<void*>(destroy_voice_base_004ecf10),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(voice_unit_004ecee0),
    reinterpret_cast<void*>(voice_false_004ecef0),
    reinterpret_cast<void*>(voice_true_004ecf00)
};

void* pcm_voice_table_006f39f4[13] = {
    reinterpret_cast<void*>(destroy_pcm_voice_004ee160),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(voice_unit_004ecee0),
    reinterpret_cast<void*>(voice_false_004ecef0),
    reinterpret_cast<void*>(voice_true_004ecf00),
    reinterpret_cast<void*>(pcm_one_004ee140),
    reinterpret_cast<void*>(pcm_one_004ee150)
};

// Main 006F3C0C, 13 entries.
void* const callback_voice_table_006f3c0c[] = {
    reinterpret_cast<void*>(destroy_callback_voice_004f32a0),
    reinterpret_cast<void*>(clone_callback_voice_004f30e0),
    reinterpret_cast<void*>(callback_voice_duration_004f31a0),
    reinterpret_cast<void*>(read_callback_voice_004f3230),
    reinterpret_cast<void*>(seek_callback_voice_004f3260),
    reinterpret_cast<void*>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void*>(callback_voice_noop_004f3280),
    reinterpret_cast<void*>(callback_voice_zero_004f3290),
    reinterpret_cast<void*>(voice_unit_004ecee0),
    reinterpret_cast<void*>(voice_false_004ecef0),
    reinterpret_cast<void*>(voice_true_004ecf00),
    reinterpret_cast<void*>(pcm_one_004ee140),
    reinterpret_cast<void*>(pcm_one_004ee150)
};

}
