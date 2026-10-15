#include "audio_root.h"
#include "audio_buffer_layout.h"
#include "../physics/track_coordinates.h"

namespace nr2003::menus {

void __fastcall update_audio_root_voice_004f34e0(AudioRoot* root, void*, void** input) {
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
        fld dword ptr [audio_channel_gain_00a57330 + ecx * 4]
        fmul dword ptr [eax + 3ch]
        fmul dword ptr [eax + 20h]
        fstp dword ptr [eax + 2ch]
    }
    auto* bytes = static_cast<std::uint8_t*>(voice);
    *reinterpret_cast<volatile std::uint32_t*>(bytes + 0x40) = 0x3f800000;
    *reinterpret_cast<volatile std::uint32_t*>(bytes + 0x44) = 0;
}

}
