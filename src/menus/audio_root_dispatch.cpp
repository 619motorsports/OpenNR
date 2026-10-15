#include "audio_root.h"

namespace nr2003::menus {

std::uint32_t __cdecl audio_root_groups_match_004f3c00(std::uint32_t first, std::uint32_t second) {
    return !second || !first || first == second;
}

void __fastcall dispatch_audio_root_voice_004f3470(AudioRoot* root, void*, void** input) {
    auto* voice = static_cast<std::uint8_t*>(*static_cast<void* const volatile*>(input));
    if (voice) {
        const auto voice_group = *reinterpret_cast<volatile std::uint32_t*>(voice + 0x48);
        const auto group = static_cast<volatile AudioRoot*>(root)->group;
        if (audio_root_groups_match_004f3c00(group, voice_group)) {
            const float* position = nullptr;
            if (static_cast<volatile AudioRoot*>(root)->listener) {
                position = *reinterpret_cast<const float* const volatile*>(voice + 0x14e);
                if (!position && !*reinterpret_cast<volatile std::uint8_t*>(voice + 0x152)) {
                    position = *reinterpret_cast<const float* const volatile*>(voice + 0x14);
                }
            }
            if (position) update_audio_root_spatial_voice_004f3530(root, nullptr, input);
            else update_audio_root_voice_004f34e0(root, nullptr, input);
        } else {
            *reinterpret_cast<volatile std::uint32_t*>(voice + 0x2c) = 0;
            *reinterpret_cast<volatile std::uint32_t*>(voice + 0x3c) = 0;
        }
    }
}

}
