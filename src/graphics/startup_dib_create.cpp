#include "startup_dib.h"
#include "../core/crt_heap_startup.h"

#include <Windows.h>

namespace nr2003::graphics {

using nr2003::core::crt_stack_probe_006c5af0;

// NR2003.exe 005D77E0..005D794F. Failure paths preserve the original DC leak.
__declspec(naked) std::int32_t __fastcall create_startup_dib_005d77e0(
    StartupDib*, void*, void*, std::int32_t, std::int32_t, std::int32_t) {
    __asm {
        mov eax, 1000h
        call crt_stack_probe_006c5af0
        mov eax, [esp+1004h]
        push ebx
        mov edx, [esp+100ch]
        push ebp
        mov ebp, [esp+1014h]
        push esi
        mov esi, ecx
        mov ecx, [esp+101ch]
        push edi
        lea edi, [esp+10h]
        mov [esi+4], eax
        mov [esi+24h], ecx
        mov ecx, 0ah
        xor eax, eax
        rep stosd
        mov [esi+1ch], edx
        mov [esp+14h], edx
        imul edx, ebp
        mov edi, [esp+1020h]
        mov eax, ebp
        mov cx, [esi+24h]
        mov [esp+24h], edx
        neg eax
        xor ebx, ebx
        xor edx, edx
        cmp edi, 8
        mov [esp+18h], eax
        setne dl
        dec edx
        mov eax, 0c18h
        and edx, 0ffh
        mov [esp+1eh], cx
        mov [esp+28h], eax
        mov [esp+2ch], eax
        mov [esi+20h], ebp
        mov dword ptr [esp+10h], 28h
        mov word ptr [esp+1ch], 1
        mov [esp+20h], ebx
        mov [esp+30h], edx
        mov [esp+34h], ebx
        lea eax, [esp+39h]
        mov ecx, 100h
    palette:
        mov [eax+1], bl
        mov [eax], bl
        mov [eax-1], bl
        mov [eax+2], bl
        add eax, 4
        dec ecx
        jne palette
        mov eax, [esp+1014h]
        push eax
        call dword ptr [GetDC]
        lea edi, [esi+10h]
        push ebx
        push ebx
        push edi
        lea ecx, [esp+1ch]
        mov ebp, eax
        push ebx
        push ecx
        push ebp
        mov [edi], ebx
        call dword ptr [CreateDIBSection]
        mov ecx, [edi]
        mov [esi+18h], eax
        cmp ecx, ebx
        je failure
        cmp eax, ebx
        je failure
        push ebp
        call dword ptr [CreateCompatibleDC]
        cmp eax, ebx
        mov [esi+8], eax
        je delete_bitmap
        mov ecx, [esi+18h]
        push ecx
        push eax
        call dword ptr [SelectObject]
        cmp eax, ebx
        mov [esi+14h], eax
        je delete_bitmap
        mov eax, [esi+24h]
        mov ecx, [esi+1ch]
        mov edx, eax
        imul eax, ecx
        imul edx, ecx
        imul edx, [esi+20h]
        sar eax, 3
        mov [esi+28h], eax
        mov eax, [esi+4]
        sar edx, 3
        push ebp
        push eax
        mov [esi+0ch], edx
        call dword ptr [ReleaseDC]
        pop edi
        pop esi
        pop ebp
        mov eax, 1
        pop ebx
        add esp, 1000h
        ret 10h
    delete_bitmap:
        mov edx, [esi+18h]
        push edx
        call dword ptr [DeleteObject]
        mov eax, [esi+8]
        push eax
        call dword ptr [DeleteDC]
        mov [esi+18h], ebx
        mov [edi], ebx
    failure:
        pop edi
        pop esi
        pop ebp
        xor eax, eax
        pop ebx
        add esp, 1000h
        ret 10h
    }
}

}
