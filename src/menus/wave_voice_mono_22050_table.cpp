#include "wave_voice_mono_22050.h"

namespace nr2003::menus {

void* mono_22050_voice_table_006f3ad4[13] = {
    reinterpret_cast<void*>(destroy_mono_22050_voice_004f1ca0),
    reinterpret_cast<void*>(clone_mono_22050_voice_004f19e0),
    reinterpret_cast<void*>(mono_22050_voice_length_004f1aa0),
    reinterpret_cast<void*>(read_mono_22050_voice_004f1ac0),
    reinterpret_cast<void*>(skip_mono_22050_voice_004f1ba0),
    reinterpret_cast<void*>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void*>(seek_mono_22050_voice_004f1c20),
    reinterpret_cast<void*>(mono_22050_voice_position_004f1c60),
    reinterpret_cast<void*>(voice_unit_004ecee0),
    reinterpret_cast<void*>(voice_false_004ecef0),
    reinterpret_cast<void*>(voice_true_004ecf00),
    reinterpret_cast<void*>(pcm_one_004ee140),
    reinterpret_cast<void*>(pcm_one_004ee150)
};

}
