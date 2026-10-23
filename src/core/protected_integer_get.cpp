#include "protected_integer_lifecycle.h"
#include "network/context_protocol.h"

namespace nr2003::core {
// Main 005A57F0, 38 bytes. Both lock words remain pending through unlock.
__declspec(naked) std::uint32_t __fastcall load_integer_record_005a57f0(void*) {
    __asm {
        push esi
        mov esi,ecx
        push edi
        lea edi,[esi+0ch]
        push edi
        call network::lock_protected_005f5890
        mov eax,[esi+8]
        mov esi,[esi]
        push edi
        mov esi,[esi]
        mov edx,[eax]
        xor esi,edx
        call network::unlock_protected_005f58a0
        add esp,8
        mov eax,esi
        pop edi
        pop esi
        ret
    }
}
}
