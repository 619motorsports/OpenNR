#include "audio_root.h"

namespace nr2003::menus {

std::uint8_t __cdecl begin_audio_device_004ee810(std::int32_t mode) {
    std::uint8_t started = 0;
    if (!audio_root_current_00a6bfe8) {
        auto* root = allocate_audio_root_004f33b0(0x18);
        if (root) {
            root = initialize_audio_root_004f3360(root, nullptr, nullptr, 0, 1.0f, 0.0f);
            if (root) ++root->references;
        }
        auto* old = audio_root_current_00a6bfe8;
        using Destroy = AudioRoot* (__fastcall*)(AudioRoot*, void*, std::uint8_t);
        if (old != root) {
            if (old && --old->references == 0) reinterpret_cast<Destroy>(old->table[0])(old, nullptr, 1);
            audio_root_current_00a6bfe8 = root;
            if (root) ++root->references;
        }
        if (root && --root->references == 0) reinterpret_cast<Destroy>(root->table[0])(root, nullptr, 1);
    }
    if (!audio_backend_00a6c244) {
        switch (mode) {
        case 1: audio_backend_00a6c244 = create_audio_backend_004f4c80(); break;
        case 2: audio_backend_00a6c244 = create_audio_backend_004f3ca0(); break;
        case 3: audio_backend_00a6c244 = create_audio_backend_004f4400(); break;
        default: audio_backend_00a6c244 = nullptr; break;
        }
        if (audio_backend_00a6c244 || mode == 0) {
            audio_mode_00a6c24c = mode;
            audio_requested_mode_00a6c250 = mode;
            started = 1;
        } else {
            audio_mode_00a6c24c = 0;
            audio_requested_mode_00a6c250 = 0;
        }
    }
    audio_channel_count_00a6c1f8 = 0;
    audio_started_00a6c240 = started;
    return started;
}

}
