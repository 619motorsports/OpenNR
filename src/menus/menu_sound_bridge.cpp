#include "menu_voice_lifecycle.h"
#include "../network/session_transition.h"

namespace nr2003::menus {
using network::release_session_object_holder_004ed160;

// The caller's gain word is the actual temporary holder, including its final value.
__declspec(naked) std::uint32_t __fastcall play_menu_resource_sound_00619cc0(void*, void*, std::uint32_t) {
    __asm {
        mov eax, [esp+4]
        mov ecx, [ecx+0Ch]
        push 0
        push 0
        push 0
        push 0
        push 3Fh
        push eax
        push 0
        push 0
        push 0
        push ecx
        lea ecx, [esp+2Ch]
        call create_menu_voice_holder_004ed0d0
        lea ecx, [esp+4]
        call release_session_object_holder_004ed160
        ret 4
    }
}
}
