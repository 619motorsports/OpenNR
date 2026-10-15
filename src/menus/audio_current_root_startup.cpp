#include "audio_device_lifetime.h"
#include "../core/crt_startup.h"

namespace nr2003::menus {

void __cdecl initialize_current_audio_root_004ee220() {
    *static_cast<AudioRoot* volatile*>(&audio_root_current_00a6bfe8) = nullptr;
}

void __cdecl dispose_current_audio_root_004ee240() {
    auto* root = *static_cast<AudioRoot* volatile*>(&audio_root_current_00a6bfe8);
    if (root && --static_cast<volatile AudioRoot*>(root)->references == 0) {
        using Destroy = void* (__fastcall*)(AudioRoot*, void*, std::uint8_t);
        reinterpret_cast<Destroy>(static_cast<volatile AudioRoot*>(root)->table[0])(root, nullptr, 1);
    }
}

std::int32_t __cdecl register_current_audio_root_exit_004ee230() {
    return nr2003::core::register_exit_006c4f40(dispose_current_audio_root_004ee240);
}

std::int32_t __cdecl start_current_audio_root_004ee210() {
    initialize_current_audio_root_004ee220();
    return register_current_audio_root_exit_004ee230();
}

}
