#include "audio_root.h"

namespace nr2003::server {
void __fastcall update_audio_root_voice_004f2ff0(menus::AudioRoot*, void*, void**);
void __fastcall update_audio_root_spatial_voice_004f3040(menus::AudioRoot*, void*, void**);
}

namespace nr2003::menus {

#if !defined(NR2003_SERVER_AUDIO)
std::uint32_t __cdecl audio_root_groups_match_004f3c00(std::uint32_t first, std::uint32_t second) {
    return !second || !first || first == second;
}
#endif

namespace {
template<auto Spatial, auto Nonspatial>
void dispatch_audio_root_voice(AudioRoot* root, void** input) {
    auto* voice = static_cast<std::uint8_t*>(*static_cast<void* const volatile*>(input));
    if (voice) {
        const auto voice_group = *reinterpret_cast<volatile std::uint32_t*>(voice + 0x48);
        const auto group = static_cast<volatile AudioRoot*>(root)->group;
        if (!voice_group || !group || voice_group == group) {
            const float* position = nullptr;
            if (static_cast<volatile AudioRoot*>(root)->listener) {
                position = *reinterpret_cast<const float* const volatile*>(voice + 0x14e);
                if (!position && !*reinterpret_cast<volatile std::uint8_t*>(voice + 0x152)) {
                    position = *reinterpret_cast<const float* const volatile*>(voice + 0x14);
                }
            }
            if (position) Spatial(root, nullptr, input);
            else Nonspatial(root, nullptr, input);
        } else {
            *reinterpret_cast<volatile std::uint32_t*>(voice + 0x2c) = 0;
            *reinterpret_cast<volatile std::uint32_t*>(voice + 0x3c) = 0;
        }
    }
}
}

#if !defined(NR2003_SERVER_AUDIO)
void __fastcall dispatch_audio_root_voice_004f3470(AudioRoot* root, void*, void** input) {
    dispatch_audio_root_voice<update_audio_root_spatial_voice_004f3530, update_audio_root_voice_004f34e0>(root, input);
}
#endif

}

#if defined(NR2003_SERVER_AUDIO)
namespace nr2003::server {

// Server 004F2F80..004F2FF0 and scalar group check 004F3710.
void __fastcall dispatch_audio_root_voice_004f2f80(menus::AudioRoot* root, void*, void** input) {
    menus::dispatch_audio_root_voice<update_audio_root_spatial_voice_004f3040,
        update_audio_root_voice_004f2ff0>(root, input);
}

}
#endif
