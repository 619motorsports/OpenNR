#include "audio_root.h"

namespace nr2003::menus {

AudioRoot* __fastcall initialize_audio_root_004f3360(AudioRoot* root, void*,
    const float* listener, std::uint32_t group, float gain, float offset) {
    root->group = group;
    root->references = 0;
    root->listener = listener;
    root->table = const_cast<void**>(audio_root_table_006f3c40);
    set_audio_root_gain_004f33f0(root, nullptr, gain);
    set_audio_root_offset_004f3440(root, nullptr, offset);
    return root;
}

void __fastcall dispose_audio_root_004f33a0(AudioRoot* root) {
    root->table = const_cast<void**>(audio_root_table_006f3c40);
}

AudioRoot* __fastcall destroy_audio_root_004f3810(AudioRoot* root, void*, std::uint8_t flags) {
    dispose_audio_root_004f33a0(root);
    if (flags & 1) free_audio_root_004f33d0(root, 0x18);
    return root;
}

}
