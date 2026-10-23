#include "game_server_track_frame.h"

namespace nr2003::core {

// Main 0052E0A0, 44 bytes. FISTP uses the current x87 rounding mode and native scratch home.
__declspec(naked) void TrackFrameModel::activate_bank_0052e0a0(std::uint32_t) {
    __asm {
        push ecx
        push esi
        mov esi,ecx
        mov ecx,offset server_model_bank_00c74e20
        mov eax,[esi + 5B2h]
        push eax
        call activate_bank_model_00578ec0
        fld dword ptr [esp + 0Ch]
        fistp dword ptr [esp + 4]
        mov ecx,[esp + 4]
        mov [esi + 1B12h],ecx
        pop esi
        pop ecx
        ret 4
    }
}

// Main 0052E0D0, 18 bytes.
void TrackFrameModel::detach_bank_0052e0d0() {
    const auto index = server_packet_field<std::uint32_t>(reinterpret_cast<std::uint8_t*>(this), 0x5b2);
    reinterpret_cast<ServerModelBank*>(server_model_bank_00c74e20)->detach_model_00578f20(index);
}

}
