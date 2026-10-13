#include "wave_voice_methods.h"

namespace nr2003::menus {

void* mono_11025_voice_table_006f3b3c[13] = {
    reinterpret_cast<void*>(destroy_mono_voice_004f2470),
    reinterpret_cast<void*>(clone_mono_voice_004f2110),
    reinterpret_cast<void*>(mono_voice_length_004f21d0),
    reinterpret_cast<void*>(read_mono_voice_004f21f0),
    reinterpret_cast<void*>(skip_mono_voice_004f2330),
    reinterpret_cast<void*>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void*>(seek_mono_voice_004f23f0),
    reinterpret_cast<void*>(mono_voice_position_004f2430),
    reinterpret_cast<void*>(voice_unit_004ecee0),
    reinterpret_cast<void*>(voice_false_004ecef0),
    reinterpret_cast<void*>(voice_true_004ecf00),
    reinterpret_cast<void*>(pcm_one_004ee140),
    reinterpret_cast<void*>(pcm_one_004ee150)
};

}
