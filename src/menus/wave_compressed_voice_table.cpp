#include "wave_compressed_lifetime.h"

namespace nr2003::menus {

void* const compressed_voice_table_006f3a38[13] = {
    reinterpret_cast<void*>(destroy_compressed_voice_004f1230),
    reinterpret_cast<void*>(clone_compressed_voice_004f1020),
    reinterpret_cast<void*>(compressed_voice_length_004f10c0),
    reinterpret_cast<void*>(read_compressed_voice_004f1120),
    reinterpret_cast<void*>(skip_compressed_voice_004f1140),
    reinterpret_cast<void*>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void*>(seek_compressed_voice_004f11a0),
    reinterpret_cast<void*>(compressed_voice_position_004f11e0),
    reinterpret_cast<void*>(voice_unit_004ecee0),
    reinterpret_cast<void*>(voice_false_004ecef0),
    reinterpret_cast<void*>(voice_true_004ecf00),
    reinterpret_cast<void*>(pcm_one_004ee140),
    reinterpret_cast<void*>(pcm_one_004ee150)
};

}
