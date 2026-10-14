#include "wave_voice_mono_22050_16.h"

namespace nr2003::menus {

void* mono_22050_16_voice_table_006f3aa0[13] = {
    reinterpret_cast<void*>(destroy_mono_22050_16_voice_004f1960),
    reinterpret_cast<void*>(clone_mono_22050_16_voice_004f1660),
    reinterpret_cast<void*>(mono_22050_16_voice_length_004f16e0),
    reinterpret_cast<void*>(read_mono_22050_16_voice_004f1750),
    reinterpret_cast<void*>(skip_mono_22050_16_voice_004f1850),
    reinterpret_cast<void*>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void*>(seek_mono_22050_16_voice_004f18e0),
    reinterpret_cast<void*>(mono_22050_16_voice_position_004f1920),
    reinterpret_cast<void*>(voice_unit_004ecee0),
    reinterpret_cast<void*>(voice_false_004ecef0),
    reinterpret_cast<void*>(voice_true_004ecf00),
    reinterpret_cast<void*>(pcm_one_004ee140),
    reinterpret_cast<void*>(pcm_one_004ee150)
};

}
