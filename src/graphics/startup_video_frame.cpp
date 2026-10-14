#include "startup_video.h"

namespace nr2003::graphics {

// NR2003.exe 4E8120..4E818F; native paths remain unrun.
__declspec(naked) bool __cdecl draw_startup_video_frame_004e8120(StartupBinkMovie*, StartupBinkBuffer*) {
    __asm {
        push esi
        push edi
        mov edi, dword ptr [esp + 0ch]
        push edi
        call dword ptr [BinkDoFrame]
        mov esi, dword ptr [esp + 010h]
        push esi
        call dword ptr [BinkBufferLock]
        test eax, eax
        je loc_4e815e
        mov eax, dword ptr [esi + 010h]
        mov ecx, dword ptr [esi + 04h]
        mov edx, dword ptr [esi + 018h]
        push eax
        mov eax, dword ptr [esi + 014h]
        push 00h
        push 00h
        push ecx
        push edx
        push eax
        push edi
        call dword ptr [BinkCopyToBuffer]
        push esi
        call dword ptr [BinkBufferUnlock]
    loc_4e815e:
        mov ecx, dword ptr [esi + 010h]
        push ecx
        push edi
        call dword ptr [BinkGetRects]
        lea edx, [edi + 034h]
        push eax
        push edx
        push esi
        call dword ptr [BinkBufferBlit]
        mov eax, dword ptr [edi + 0ch]
        mov ecx, dword ptr [edi + 08h]
        cmp eax, ecx
        jne loc_4e8184
        pop edi
        xor al, al
        pop esi
        ret
    loc_4e8184:
        push edi
        call dword ptr [BinkNextFrame]
        pop edi
        mov al, 01h
        pop esi
        ret
    }
}

}
