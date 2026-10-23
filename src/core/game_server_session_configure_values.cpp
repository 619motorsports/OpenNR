#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "game_server_session_configure.h"

namespace nr2003::core {
// Main 0054FB50, 46 bytes. Unlock can rewrite the actual native result word.
__declspec(naked) void __fastcall load_session_float_0054fb50(void*) {
    __asm {
        push ecx
        push esi
        mov esi,ecx
        push edi
        lea edi,[esi+0Ch]
        push edi
        call network::lock_protected_005f5890
        mov eax,[esi+8]
        mov esi,[esi]
        push edi
        mov ecx,[esi]
        mov edx,[eax]
        xor ecx,edx
        mov [esp+10h],ecx
        call network::unlock_protected_005f58a0
        fld dword ptr [esp+10h]
        add esp,8
        pop edi
        pop esi
        pop ecx
        ret
    }
}
}
