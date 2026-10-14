#include "wave_voice_mono_5500.h"

namespace nr2003::menus {

void* const mono_5500_voice_table_006f3b08[13] = {
    reinterpret_cast<void*>(destroy_mono_5500_voice_004f2090),
    reinterpret_cast<void*>(clone_mono_5500_voice_004f1d20),
    reinterpret_cast<void*>(mono_5500_voice_length_004f1de0),
    reinterpret_cast<void*>(read_mono_5500_voice_004f1e00),
    reinterpret_cast<void*>(skip_mono_5500_voice_004f1f50),
    reinterpret_cast<void*>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void*>(seek_mono_5500_voice_004f2010),
    reinterpret_cast<void*>(mono_5500_voice_position_004f2050),
    reinterpret_cast<void*>(voice_unit_004ecee0),
    reinterpret_cast<void*>(voice_false_004ecef0),
    reinterpret_cast<void*>(voice_true_004ecf00),
    reinterpret_cast<void*>(pcm_one_004ee140),
    reinterpret_cast<void*>(pcm_one_004ee150)
};

}
