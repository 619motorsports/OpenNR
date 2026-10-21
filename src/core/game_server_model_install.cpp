#include "game_server_lobby.h"
#include "../physics/model_damage_totals.h"

namespace nr2003::core {
// Main 004F5E70..004F5EEF, 128 bytes. Keep the real 232-byte scratch and both argument pairs pending across copies.
__declspec(naked) void __cdecl install_server_model_004f5e70(void*,std::uint8_t*) {
    using nr::physics::model_records_00acca30;
    __asm {
        sub esp,0e8h
        push ebx
        push ebp
        mov ebp,[esp+0f4h]
        push esi
        push edi
        push ebp
        mov eax,[ebp+0a8h]
        mov ecx,eax
        shl ecx,4
        add ecx,eax
        shl ecx,5
        add ecx,eax
        lea edx,[eax+ecx*4]
        lea eax,[esp+14h]
        push eax
        lea ebx,[model_records_00acca30+edx*4]
        call build_server_model_profile_00411a50
        lea edi,[ebx+1235h]
        mov ecx,39h
        lea esi,[esp+18h]
        push 1
        rep movsd
        movsw
        lea edi,[ebx+1186h]
        mov ecx,2bh
        mov esi,ebp
        push ebx
        rep movsd
        movsw
        movsb
        call activate_server_model_004f5ab0
        mov ecx,[esp+110h]
        add esp,10h
        mov [ebx+138fh],ecx
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp,0e8h
        ret
    }
}
}
