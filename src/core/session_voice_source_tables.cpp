#include "session_voice_interfaces.h"

namespace nr2003::core {
// Main 006F3B70..006F3BA3 and 006F3BD8..006F3C0B. Adjacent tables bound both owners.
void* const session_voice_table_006f3b70[13] = {
    reinterpret_cast<void*>(&delete_source_nonmono_004f2700), reinterpret_cast<void*>(&clone_source_nonmono_004f24f0),
    reinterpret_cast<void*>(&source_nonmono_length_004f25b0), reinterpret_cast<void*>(&read_source_nonmono_004f2610),
    reinterpret_cast<void*>(&skip_source_nonmono_004f2660), reinterpret_cast<void*>(&menus::reset_pcm_cursor_004edc60),
    reinterpret_cast<void*>(&seek_source_nonmono_004f26b0), reinterpret_cast<void*>(&source_nonmono_position_004f26c0),
    reinterpret_cast<void*>(&menus::voice_unit_004ecee0), reinterpret_cast<void*>(&source_nonmono_stereo_004f26f0),
    reinterpret_cast<void*>(&menus::voice_true_004ecf00), reinterpret_cast<void*>(&source_nonmono_width_004f26d0),
    reinterpret_cast<void*>(&source_nonmono_format_004f26e0)
};
void* const session_voice_table_006f3bd8[13] = {
    reinterpret_cast<void*>(&delete_source_mono_004f3050), reinterpret_cast<void*>(&clone_source_mono_004f2e70),
    reinterpret_cast<void*>(&source_mono_length_004f2f30), reinterpret_cast<void*>(&read_source_mono_004f2f90),
    reinterpret_cast<void*>(&skip_source_mono_004f2fd0), reinterpret_cast<void*>(&menus::reset_pcm_cursor_004edc60),
    reinterpret_cast<void*>(&seek_source_mono_004f3010), reinterpret_cast<void*>(&source_mono_position_004f3020),
    reinterpret_cast<void*>(&menus::voice_unit_004ecee0), reinterpret_cast<void*>(&menus::voice_false_004ecef0),
    reinterpret_cast<void*>(&menus::voice_true_004ecf00), reinterpret_cast<void*>(&source_mono_width_004f3030),
    reinterpret_cast<void*>(&source_mono_format_004f3040)
};
// Main 006F3BA4..006F3BD7 lies between the two complete 22050 Hz tables.
void* const session_voice_table_006f3ba4[13] = {
    reinterpret_cast<void*>(&delete_source_5512_004f2df0), reinterpret_cast<void*>(&clone_source_5512_004f2780),
    reinterpret_cast<void*>(&source_5512_length_004f2840), reinterpret_cast<void*>(&read_source_5512_004f28a0),
    reinterpret_cast<void*>(&skip_source_5512_004f2d20), reinterpret_cast<void*>(&menus::reset_pcm_cursor_004edc60),
    reinterpret_cast<void*>(&seek_source_5512_004f2db0), reinterpret_cast<void*>(&source_5512_position_004f2dc0),
    reinterpret_cast<void*>(&menus::voice_unit_004ecee0), reinterpret_cast<void*>(&menus::voice_false_004ecef0),
    reinterpret_cast<void*>(&menus::voice_true_004ecf00), reinterpret_cast<void*>(&source_5512_width_004f2dd0),
    reinterpret_cast<void*>(&source_5512_format_004f2de0)
};
static_assert(sizeof(session_voice_table_006f3ba4) == 52);
static_assert(sizeof(session_voice_table_006f3b70) == 52 && sizeof(session_voice_table_006f3bd8) == 52);
}
