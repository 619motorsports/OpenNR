#include "startup_dib.h"

#include <Windows.h>

namespace nr2003::graphics {

// NR2003.exe 005D7950..005D7993. The previous bitmap field remains unchanged.
__declspec(naked) void __fastcall clear_startup_dib_005d7950(StartupDib*, void*) {
    __asm {
        push esi
        mov esi, ecx
        mov eax, [esi+8]
        test eax, eax
        je bitmap
        mov ecx, [esi+14h]
        push ecx
        push eax
        call dword ptr [SelectObject]
        mov edx, [esi+8]
        push edx
        call dword ptr [DeleteDC]
        mov dword ptr [esi+8], 0
    bitmap:
        mov eax, [esi+18h]
        test eax, eax
        je done
        push eax
        call dword ptr [DeleteObject]
        mov dword ptr [esi+10h], 0
        mov dword ptr [esi+18h], 0
    done:
        pop esi
        ret
    }
}

}
