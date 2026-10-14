#include "crt_locale.h"

#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl upper_char_006c6c02(std::int32_t) {
    __asm {
        push ebx
        xor ebx, ebx
        cmp dword ptr [locale_identifier_00f9f3a8], ebx
        jne short loc_6c6c20
        mov eax, dword ptr [esp + 0x8]
        cmp eax, 0x61
        jl short loc_6c6c6f
        cmp eax, 0x7a
        jg short loc_6c6c6f
        sub eax, 0x20
        pop ebx
        ret
    loc_6c6c20:
        push esi
        mov esi, offset locale_readers_00faec90
        push edi
        push esi
        call dword ptr [InterlockedIncrement]
        cmp dword ptr [locale_writers_00faec8c], ebx
        mov edi, dword ptr [InterlockedDecrement]
        je short loc_6c6c4a
        push esi
        call edi
        push 0x13
        call crt_lock_006d0236
        pop ecx
        push 0x1
        pop ebx
    loc_6c6c4a:
        push dword ptr [esp + 0x10]
        call locale_upper_006c6c71
        test ebx, ebx
        pop ecx
        mov dword ptr [esp + 0x10], eax
        je short loc_6c6c66
        push 0x13
        call crt_unlock_006d0297
        pop ecx
        jmp short loc_6c6c69
    loc_6c6c66:
        push esi
        call edi
    loc_6c6c69:
        mov eax, dword ptr [esp + 0x10]
        pop edi
        pop esi
    loc_6c6c6f:
        pop ebx
        ret
    }
}

}
