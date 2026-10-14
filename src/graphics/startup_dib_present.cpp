#include "startup_dib.h"

#include <Windows.h>

namespace nr2003::graphics {

// NR2003.exe 005D7750..005D77D8, including the original GetLastError call.
__declspec(naked) void __fastcall present_startup_dib_005d7750(
    StartupDib*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t) {
    __asm {
        push ebx
        push esi
        mov esi, ecx
        push edi
        mov eax, [esi+4]
        push eax
        call dword ptr [GetDC]
        mov edx, [esp+18h]
        mov ebx, [esp+1ch]
        mov edi, eax
        mov eax, [esi+1ch]
        cmp edx, eax
        jne stretch
        mov ecx, [esi+20h]
        cmp ebx, ecx
        jne stretch
        mov edx, [esi+8]
        push 0cc0020h
        push 0
        push 0
        push edx
        push ecx
        mov ecx, [esp+24h]
        push eax
        mov eax, [esp+2ch]
        push eax
        push ecx
        push edi
        call dword ptr [BitBlt]
        jmp result
    stretch:
        mov ecx, [esi+20h]
        push 0cc0020h
        push ecx
        mov ecx, [esp+1ch]
        push eax
        mov eax, [esi+8]
        push 0
        push 0
        push eax
        push ebx
        push edx
        mov edx, [esp+30h]
        push ecx
        push edx
        push edi
        call dword ptr [StretchBlt]
    result:
        test eax, eax
        jne release
        call dword ptr [GetLastError]
    release:
        mov eax, [esi+4]
        push edi
        push eax
        call dword ptr [ReleaseDC]
        pop edi
        pop esi
        pop ebx
        ret 10h
    }
}

}
