#include "audio_root.h"
#include "audio_buffer_layout.h"
#include "../physics/track_coordinates.h"

namespace nr2003 {
namespace {

void update_audio_root_voice(menus::AudioRoot* root, void** input, const float* gains) {
    using nr::physics::track_one_006e97d8;
    auto* voice = *static_cast<void* const volatile*>(input);
    __asm {
        mov eax, voice
        cmp byte ptr [eax + 153h], 0
        je unity_gain
        mov ecx, root
        fld dword ptr [ecx + 0ch]
        jmp store_gain
    unity_gain:
        fld dword ptr [track_one_006e97d8]
    store_gain:
        fstp dword ptr [eax + 3ch]
        mov ecx, [eax + 24h]
        mov edx, gains
        fld dword ptr [edx + ecx * 4]
        fmul dword ptr [eax + 3ch]
        fmul dword ptr [eax + 20h]
        fstp dword ptr [eax + 2ch]
    }
    auto* bytes = static_cast<std::uint8_t*>(voice);
    *reinterpret_cast<volatile std::uint32_t*>(bytes + 0x40) = 0x3f800000;
    *reinterpret_cast<volatile std::uint32_t*>(bytes + 0x44) = 0;
}

}

#if !defined(NR2003_SERVER_AUDIO)
namespace menus {
void __fastcall update_audio_root_voice_004f34e0(AudioRoot* root, void*, void** input) {
    update_audio_root_voice(root, input, audio_channel_gain_00a57330);
}
}

#else
namespace server {
extern unsigned char server_zero_state_00760000[0x84f000];

// Server 004F2FF0..004F3032 uses its own gain table.
void __fastcall update_audio_root_voice_004f2ff0(menus::AudioRoot* root, void*, void** input) {
    update_audio_root_voice(root, input,
        reinterpret_cast<const float*>(server_zero_state_00760000 + (0x00a563a0 - 0x00760000)));
}
}
#endif
}
