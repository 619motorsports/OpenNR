#include "track_model_spanning.h"
#include "rts_persistent_fields.h"
#include "core/crt_diagnostic_output.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using U = std::uint32_t;
// RTS publishes argument homes during nested transfer calls.
__declspec(naked) U __fastcall archive_spanning_005e2250(void*, void*, Archive*) {
    __asm {
        push ecx
        push ebx
        push ebp
        push esi
        mov esi, dword ptr [esp + 14h]
        push edi
        mov edi, ecx
        push esi
        mov dword ptr [esp + 14h], edi
        call nr2003::menus::archive_vertex_list_005e0be0
        mov ebx, 1h
        cmp eax, ebx
        je branch_5e2278
    branch_5e226e:
        pop edi
        pop esi
        pop ebp
        xor eax, eax
        pop ebx
        pop ecx
        ret 4h
    branch_5e2278:
        lea eax, [esp + 18h]
        push 4h
        push eax
        mov ecx, esi
        mov dword ptr [esp + 20h], ebx
        call Archive::transferBytes
        test eax, eax
        jne branch_5e2296
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret 4h
    branch_5e2296:
        mov eax, dword ptr [esi + 5h]
        test eax, eax
        jne branch_5e22ad
        cmp dword ptr [esp + 18h], ebx
        je branch_5e22ad
        pop edi
        pop esi
        pop ebp
        xor eax, eax
        pop ebx
        pop ecx
        ret 4h
    branch_5e22ad:
        lea ebx, [edi + 70h]
        push 4h
        push ebx
        mov ecx, esi
        call Archive::transferBytes
        test eax, eax
        jne branch_5e22c6
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret 4h
    branch_5e22c6:
        lea ebp, [edi + 74h]
        push 4h
        push ebp
        mov ecx, esi
        call Archive::transferBytes
        test eax, eax
        jne branch_5e22df
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret 4h
    branch_5e22df:
        cmp dword ptr [ebx], 4098h
        jbe branch_5e22f1
        pop edi
        pop esi
        pop ebp
        xor eax, eax
        pop ebx
        pop ecx
        ret 4h
    branch_5e22f1:
        mov ecx, dword ptr [ebp]
        lea eax, [edi + 78h]
        shl ecx, 2h
        push ecx
        push eax
        mov ecx, esi
        call Archive::transferPointerButNotData
        test eax, eax
        jne branch_5e230f
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret 4h
    branch_5e230f:
        mov eax, dword ptr [edi + 78h]
        test eax, eax
        je branch_5e2348
        mov eax, dword ptr [ebp]
        xor edi, edi
        test eax, eax
        jbe branch_5e2344
    branch_5e231f:
        mov edx, dword ptr [esp + 10h]
        lea eax, [edx + 78h]
        mov eax, dword ptr [edx + 78h]
        lea ecx, [eax + 4*edi]
        push ecx
        mov ecx, esi
        call Archive::transferPersistentObject
        test eax, eax
        je branch_5e226e
        mov eax, dword ptr [ebp]
        inc edi
        cmp edi, eax
        jb branch_5e231f
    branch_5e2344:
        mov edi, dword ptr [esp + 10h]
    branch_5e2348:
        mov edx, dword ptr [esp + 10h]
        lea ebp, [edi + 7ch]
        mov ecx, esi
        lea eax, [edx + 74h]
        mov eax, dword ptr [edx + 74h]
        shl eax, 2h
        push eax
        push ebp
        call Archive::transferPointerButNotData
        test eax, eax
        jne branch_5e236d
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret 4h
    branch_5e236d:
        cmp dword ptr [ebp], 0h
        je branch_5e23ae
        mov ecx, dword ptr [esp + 10h]
        xor edi, edi
        lea eax, [ecx + 74h]
        mov ecx, dword ptr [ecx + 74h]
        test ecx, ecx
        jbe branch_5e23ae
    branch_5e2383:
        mov edx, dword ptr [ebx]
        mov eax, dword ptr [ebp]
        shl edx, 3h
        lea ecx, [eax + 4*edi]
        push edx
        push ecx
        mov ecx, esi
        call Archive::transferPointer
        test eax, eax
        je branch_5e226e
        mov edx, dword ptr [esp + 10h]
        inc edi
        mov ecx, dword ptr [edx + 74h]
        lea eax, [edx + 74h]
        cmp edi, ecx
        jb branch_5e2383
    branch_5e23ae:
        mov ebp, dword ptr [esp + 10h]
        mov ecx, dword ptr [ebp + 74h]
        lea eax, [ebp + 80h]
        shl ecx, 2h
        push ecx
        push eax
        mov ecx, esi
        call Archive::transferPointerButNotData
        test eax, eax
        jne branch_5e23d3
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret 4h
    branch_5e23d3:
        mov edx, dword ptr [ebp + 74h]
        lea eax, [ebp + 84h]
        shl edx, 2h
        push edx
        push eax
        mov ecx, esi
        call Archive::transferPointerButNotData
        test eax, eax
        jne branch_5e23f4
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret 4h
    branch_5e23f4:
        mov ecx, dword ptr [ebp + 74h]
        lea eax, [ebp + 88h]
        shl ecx, 2h
        push ecx
        push eax
        mov ecx, esi
        call Archive::transferPointerButNotData
        test eax, eax
        jne branch_5e2415
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret 4h
    branch_5e2415:
        mov edx, dword ptr [ebp + 74h]
        lea eax, [ebp + 8ch]
        shl edx, 2h
        push edx
        push eax
        mov ecx, esi
        call Archive::transferPointerButNotData
        test eax, eax
        jne branch_5e2436
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret 4h
    branch_5e2436:
        mov eax, dword ptr [ebp + 74h]
        xor edi, edi
        test eax, eax
        jbe branch_5e24db
    branch_5e2443:
        mov eax, dword ptr [ebp + 80h]
        test eax, eax
        je branch_5e2466
        mov ecx, dword ptr [ebx]
        lea edx, [eax + 4*edi]
        shl ecx, 3h
        push ecx
        push edx
        mov ecx, esi
        call Archive::transferPointer
        test eax, eax
        je branch_5e226e
    branch_5e2466:
        mov eax, dword ptr [ebp + 84h]
        test eax, eax
        je branch_5e2489
        mov ecx, dword ptr [ebx]
        lea edx, [eax + 4*edi]
        shl ecx, 3h
        push ecx
        push edx
        mov ecx, esi
        call Archive::transferPointer
        test eax, eax
        je branch_5e226e
    branch_5e2489:
        mov eax, dword ptr [ebp + 88h]
        test eax, eax
        je branch_5e24ac
        mov ecx, dword ptr [ebx]
        lea edx, [eax + 4*edi]
        shl ecx, 3h
        push ecx
        push edx
        mov ecx, esi
        call Archive::transferPointer
        test eax, eax
        je branch_5e226e
    branch_5e24ac:
        mov eax, dword ptr [ebp + 8ch]
        test eax, eax
        je branch_5e24cf
        mov ecx, dword ptr [ebx]
        lea edx, [eax + 4*edi]
        shl ecx, 3h
        push ecx
        push edx
        mov ecx, esi
        call Archive::transferPointer
        test eax, eax
        je branch_5e226e
    branch_5e24cf:
        mov eax, dword ptr [ebp + 74h]
        inc edi
        cmp edi, eax
        jb branch_5e2443
    branch_5e24db:
        mov ecx, dword ptr [ebp + 74h]
        lea eax, [ebp + 90h]
        shl ecx, 2h
        push ecx
        push eax
        mov ecx, esi
        call Archive::transferPointerButNotData
        test eax, eax
        jne branch_5e24fc
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret 4h
    branch_5e24fc:
        mov edx, dword ptr [ebp + 74h]
        lea eax, [ebp + 94h]
        shl edx, 2h
        push edx
        push eax
        mov ecx, esi
        call Archive::transferPointerButNotData
        test eax, eax
        jne branch_5e251d
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret 4h
    branch_5e251d:
        mov eax, dword ptr [esp + 10h]
        add ebp, 98h
        mov ecx, dword ptr [eax + 74h]
        shl ecx, 2h
        push ecx
        push ebp
        mov ecx, esi
        call Archive::transferPointerButNotData
        test eax, eax
        jne branch_5e2542
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret 4h
    branch_5e2542:
        mov ecx, dword ptr [esp + 10h]
        xor edi, edi
        mov eax, dword ptr [ecx + 74h]
        test eax, eax
        jbe branch_5e25c9
    branch_5e254f:
        mov eax, dword ptr [ecx + 90h]
        test eax, eax
        je branch_5e2576
        mov edx, dword ptr [ebx]
        lea eax, [eax + 4*edi]
        shl edx, 3h
        push edx
        push eax
        mov ecx, esi
        call Archive::transferPointer
        test eax, eax
        je branch_5e226e
        mov ecx, dword ptr [esp + 10h]
    branch_5e2576:
        mov eax, dword ptr [ecx + 94h]
        test eax, eax
        je branch_5e259d
        mov ecx, dword ptr [ebx]
        lea edx, [eax + 4*edi]
        shl ecx, 3h
        push ecx
        push edx
        mov ecx, esi
        call Archive::transferPointer
        test eax, eax
        je branch_5e226e
        mov ecx, dword ptr [esp + 10h]
    branch_5e259d:
        mov eax, dword ptr [ebp]
        test eax, eax
        je branch_5e25c1
        mov ecx, dword ptr [ebx]
        lea edx, [eax + 4*edi]
        shl ecx, 3h
        push ecx
        push edx
        mov ecx, esi
        call Archive::transferPointer
        test eax, eax
        je branch_5e226e
        mov ecx, dword ptr [esp + 10h]
    branch_5e25c1:
        mov eax, dword ptr [ecx + 74h]
        inc edi
        cmp edi, eax
        jb branch_5e254f
    branch_5e25c9:
        mov eax, dword ptr [ebx]
        add ecx, 0ch
        push eax
        push esi
        call nr2003::menus::archive_vertex_channels_005e0c40
        dec eax
        pop edi
        neg eax
        sbb eax, eax
        pop esi
        pop ebp
        inc eax
        pop ebx
        pop ecx
        ret 4h
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
