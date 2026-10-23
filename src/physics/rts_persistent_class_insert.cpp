#include "rts_persistent_transfer.h"
#include "rts_profile.h"

namespace nr::physics {
// RTS 10002580: 568 bytes. Preserve original public words and nested call packets.
__declspec(naked) std::uint32_t* __thiscall RtsPersistentNameTree::insert_10002580(std::uint32_t*, const void*) {
    __asm {
        sub esp, 8h
        push ebx
        mov ebx, ecx
        push ebp
        mov dword ptr [esp + 0ch], ebx
        call persistent_name_pool_10002bf0
        push offset rts_profile_node_name_1002b190
        push 1h
        push 34h
        lea ecx, [eax + 34h]
        call RtsProfileOpaque::allocate_node_100027c0
        mov ebp, eax
        test ebp, ebp
        mov dword ptr [esp + 8h], ebp
        je allocation_failed
        push esi
        push edi
        mov ecx, ebp
        call RtsProfileOpaque::construct_tree_100027f0
        mov eax, dword ptr [esp + 20h]
        lea ecx, [ebp + 10h]
        push eax
        call RtsPersistentNamePair::copy_10002bc0
        mov edi, dword ptr [ebx + 0ch]
        add ebx, 4h
        test edi, edi
        mov esi, ebp
        mov cl, 1h
        je branch_07a
    branch_053:
        lea ecx, [edi + 10h]
        mov ebx, edi
        push ecx
        mov ecx, dword ptr [esp + 24h]
        call RtsPersistentNamePair::less_10002c90
        test al, al
        je branch_06d
        mov edi, dword ptr [edi + 8h]
        mov cl, 1h
        jmp branch_072
    branch_06d:
        mov edi, dword ptr [edi + 0ch]
        xor cl, cl
    branch_072:
        test edi, edi
        jne branch_053
        mov ebp, dword ptr [esp + 10h]
    branch_07a:
        lea eax, [ebp + 4h]
        test cl, cl
        mov dword ptr [eax], ebx
        je branch_088
        mov dword ptr [ebx + 8h], ebp
        jmp branch_08b
    branch_088:
        mov dword ptr [ebx + 0ch], ebp
    branch_08b:
        mov ebx, dword ptr [esp + 14h]
        mov dword ptr [ebp], 1h
        mov ecx, dword ptr [eax]
        lea edi, [ebx + 4h]
        cmp ecx, edi
        je publish_node
    balance_node:
        mov ecx, dword ptr [eax]
        cmp dword ptr [ecx], 1h
        jne publish_node
        mov edx, dword ptr [ecx + 4h]
        cmp ecx, dword ptr [edx + 8h]
        jne branch_16d
        mov edx, dword ptr [edx + 0ch]
        test edx, edx
        je branch_0e7
        cmp dword ptr [edx], 1h
        jne branch_0e7
    branch_0c6:
        mov dword ptr [ecx], 0h
        mov dword ptr [edx], 0h
        mov ecx, dword ptr [eax]
        mov edx, dword ptr [ecx + 4h]
        mov dword ptr [edx], 1h
        mov eax, dword ptr [eax]
        mov esi, dword ptr [eax + 4h]
        jmp branch_1fb
    branch_0e7:
        cmp esi, dword ptr [ecx + 0ch]
        jne branch_11e
        mov esi, ecx
        mov ecx, dword ptr [esi + 0ch]
        mov edx, dword ptr [ecx + 8h]
        mov dword ptr [esi + 0ch], edx
        mov eax, dword ptr [ecx + 8h]
        test eax, eax
        je branch_101
        mov dword ptr [eax + 4h], esi
    branch_101:
        mov edx, dword ptr [esi + 4h]
        lea eax, [esi + 4h]
        mov dword ptr [ecx + 4h], edx
        mov edx, dword ptr [eax]
        cmp esi, dword ptr [edx + 8h]
        jne branch_116
        mov dword ptr [edx + 8h], ecx
        jmp branch_119
    branch_116:
        mov dword ptr [edx + 0ch], ecx
    branch_119:
        mov dword ptr [ecx + 8h], esi
        mov dword ptr [eax], ecx
    branch_11e:
        mov ecx, dword ptr [eax]
        mov dword ptr [ecx], 0h
        mov edx, dword ptr [eax]
        mov ecx, dword ptr [edx + 4h]
        mov dword ptr [ecx], 1h
        mov edx, dword ptr [eax]
        mov eax, dword ptr [edx + 4h]
        mov ecx, dword ptr [eax + 8h]
        mov edx, dword ptr [ecx + 0ch]
        mov dword ptr [eax + 8h], edx
        mov edx, dword ptr [ecx + 0ch]
        test edx, edx
        je branch_149
        mov dword ptr [edx + 4h], eax
    branch_149:
        mov edx, dword ptr [eax + 4h]
        mov dword ptr [ecx + 4h], edx
        mov edx, dword ptr [eax + 4h]
        cmp eax, dword ptr [edx + 8h]
        jne branch_162
        mov dword ptr [edx + 8h], ecx
        mov dword ptr [ecx + 0ch], eax
        jmp branch_1f8
    branch_162:
        mov dword ptr [edx + 0ch], ecx
        mov dword ptr [ecx + 0ch], eax
        jmp branch_1f8
    branch_16d:
        mov edx, dword ptr [edx + 8h]
        test edx, edx
        je branch_17d
        cmp dword ptr [edx], 1h
        je branch_0c6
    branch_17d:
        cmp esi, dword ptr [ecx + 8h]
        jne branch_1b4
        mov esi, ecx
        mov ecx, dword ptr [esi + 8h]
        mov edx, dword ptr [ecx + 0ch]
        mov dword ptr [esi + 8h], edx
        mov eax, dword ptr [ecx + 0ch]
        test eax, eax
        je branch_197
        mov dword ptr [eax + 4h], esi
    branch_197:
        mov edx, dword ptr [esi + 4h]
        lea eax, [esi + 4h]
        mov dword ptr [ecx + 4h], edx
        mov edx, dword ptr [eax]
        cmp esi, dword ptr [edx + 8h]
        jne branch_1ac
        mov dword ptr [edx + 8h], ecx
        jmp branch_1af
    branch_1ac:
        mov dword ptr [edx + 0ch], ecx
    branch_1af:
        mov dword ptr [ecx + 0ch], esi
        mov dword ptr [eax], ecx
    branch_1b4:
        mov ecx, dword ptr [eax]
        mov dword ptr [ecx], 0h
        mov edx, dword ptr [eax]
        mov ecx, dword ptr [edx + 4h]
        mov dword ptr [ecx], 1h
        mov edx, dword ptr [eax]
        mov eax, dword ptr [edx + 4h]
        mov ecx, dword ptr [eax + 0ch]
        mov edx, dword ptr [ecx + 8h]
        mov dword ptr [eax + 0ch], edx
        mov edx, dword ptr [ecx + 8h]
        test edx, edx
        je branch_1df
        mov dword ptr [edx + 4h], eax
    branch_1df:
        mov edx, dword ptr [eax + 4h]
        mov dword ptr [ecx + 4h], edx
        mov edx, dword ptr [eax + 4h]
        cmp eax, dword ptr [edx + 8h]
        jne branch_1f2
        mov dword ptr [edx + 8h], ecx
        jmp branch_1f5
    branch_1f2:
        mov dword ptr [edx + 0ch], ecx
    branch_1f5:
        mov dword ptr [ecx + 8h], eax
    branch_1f8:
        mov dword ptr [eax + 4h], ecx
    branch_1fb:
        mov ecx, dword ptr [esi + 4h]
        lea eax, [esi + 4h]
        cmp ecx, edi
        jne balance_node
    publish_node:
        mov eax, dword ptr [ebx + 0ch]
        pop edi
        pop esi
        mov dword ptr [eax], 0h
        mov eax, dword ptr [ebx]
        inc eax
        mov dword ptr [ebx], eax
        mov eax, dword ptr [esp + 14h]
        mov dword ptr [eax], ebp
        pop ebp
        pop ebx
        add esp, 8h
        ret 8h
    allocation_failed:
        mov eax, dword ptr [esp + 14h]
        add ebx, 4h
        pop ebp
        mov dword ptr [eax], ebx
        pop ebx
        add esp, 8h
        ret 8h
    }
}

// RTS 100028F0: 564 bytes. Preserve original public words and nested call packets.
__declspec(naked) std::uint32_t* __thiscall RtsPersistentIdTree::insert_100028f0(std::uint32_t*, const void*) {
    __asm {
        push ebx
        push ebp
        mov ebp, ecx
        call persistent_id_pool_10002c20
        push offset rts_profile_node_name_1002b190
        push 1h
        push 18h
        lea ecx, [eax + 18h]
        call RtsProfileOpaque::allocate_node_100027c0
        mov ebx, eax
        test ebx, ebx
        je branch_226
        push esi
        push edi
        mov ecx, ebx
        call RtsProfileOpaque::construct_tree_100027f0
        mov esi, dword ptr [esp + 18h]
        lea edi, [ebp + 4h]
        mov dl, 1h
        mov eax, dword ptr [esi]
        mov ecx, dword ptr [esi + 4h]
        mov dword ptr [ebx + 10h], eax
        mov eax, dword ptr [ebp + 0ch]
        mov dword ptr [ebx + 14h], ecx
        mov ecx, ebx
        test eax, eax
        je branch_065
        mov esi, dword ptr [esi]
    branch_04c:
        mov edx, dword ptr [eax + 10h]
        mov edi, eax
        cmp esi, edx
        jge branch_05c
        mov eax, dword ptr [eax + 8h]
        mov dl, 1h
        jmp branch_061
    branch_05c:
        mov eax, dword ptr [eax + 0ch]
        xor dl, dl
    branch_061:
        test eax, eax
        jne branch_04c
    branch_065:
        lea eax, [ebx + 4h]
        test dl, dl
        mov dword ptr [eax], edi
        je branch_073
        mov dword ptr [edi + 8h], ebx
        jmp branch_076
    branch_073:
        mov dword ptr [edi + 0ch], ebx
    branch_076:
        mov dword ptr [ebx], 1h
        mov edx, dword ptr [eax]
        lea edi, [ebp + 4h]
        cmp edx, edi
        je branch_209
    branch_089:
        mov edx, dword ptr [eax]
        cmp dword ptr [edx], 1h
        jne branch_209
        mov esi, dword ptr [edx + 4h]
        cmp edx, dword ptr [esi + 8h]
        jne branch_153
        mov esi, dword ptr [esi + 0ch]
        test esi, esi
        je branch_0cd
        cmp dword ptr [esi], 1h
        jne branch_0cd
        mov dword ptr [edx], 0h
        mov dword ptr [esi], 0h
        mov edx, dword ptr [eax]
        mov ecx, dword ptr [edx + 4h]
        mov dword ptr [ecx], 1h
        mov edx, dword ptr [eax]
        mov ecx, dword ptr [edx + 4h]
        jmp branch_1fb
    branch_0cd:
        cmp ecx, dword ptr [edx + 0ch]
        jne branch_104
        mov ecx, edx
        mov edx, dword ptr [ecx + 0ch]
        mov eax, dword ptr [edx + 8h]
        mov dword ptr [ecx + 0ch], eax
        mov eax, dword ptr [edx + 8h]
        test eax, eax
        je branch_0e7
        mov dword ptr [eax + 4h], ecx
    branch_0e7:
        mov esi, dword ptr [ecx + 4h]
        lea eax, [ecx + 4h]
        mov dword ptr [edx + 4h], esi
        mov esi, dword ptr [eax]
        cmp ecx, dword ptr [esi + 8h]
        jne branch_0fc
        mov dword ptr [esi + 8h], edx
        jmp branch_0ff
    branch_0fc:
        mov dword ptr [esi + 0ch], edx
    branch_0ff:
        mov dword ptr [edx + 8h], ecx
        mov dword ptr [eax], edx
    branch_104:
        mov edx, dword ptr [eax]
        mov dword ptr [edx], 0h
        mov edx, dword ptr [eax]
        mov edx, dword ptr [edx + 4h]
        mov dword ptr [edx], 1h
        mov eax, dword ptr [eax]
        mov eax, dword ptr [eax + 4h]
        mov edx, dword ptr [eax + 8h]
        mov esi, dword ptr [edx + 0ch]
        mov dword ptr [eax + 8h], esi
        mov esi, dword ptr [edx + 0ch]
        test esi, esi
        je branch_12f
        mov dword ptr [esi + 4h], eax
    branch_12f:
        mov esi, dword ptr [eax + 4h]
        mov dword ptr [edx + 4h], esi
        mov esi, dword ptr [eax + 4h]
        cmp eax, dword ptr [esi + 8h]
        jne branch_148
        mov dword ptr [esi + 8h], edx
        mov dword ptr [edx + 0ch], eax
        jmp branch_1f8
    branch_148:
        mov dword ptr [esi + 0ch], edx
        mov dword ptr [edx + 0ch], eax
        jmp branch_1f8
    branch_153:
        mov esi, dword ptr [esi + 8h]
        test esi, esi
        je branch_17d
        cmp dword ptr [esi], 1h
        jne branch_17d
        mov dword ptr [edx], 0h
        mov dword ptr [esi], 0h
        mov ecx, dword ptr [eax]
        mov edx, dword ptr [ecx + 4h]
        mov dword ptr [edx], 1h
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax + 4h]
        jmp branch_1fb
    branch_17d:
        cmp ecx, dword ptr [edx + 8h]
        jne branch_1b4
        mov ecx, edx
        mov edx, dword ptr [ecx + 8h]
        mov eax, dword ptr [edx + 0ch]
        mov dword ptr [ecx + 8h], eax
        mov eax, dword ptr [edx + 0ch]
        test eax, eax
        je branch_197
        mov dword ptr [eax + 4h], ecx
    branch_197:
        mov esi, dword ptr [ecx + 4h]
        lea eax, [ecx + 4h]
        mov dword ptr [edx + 4h], esi
        mov esi, dword ptr [eax]
        cmp ecx, dword ptr [esi + 8h]
        jne branch_1ac
        mov dword ptr [esi + 8h], edx
        jmp branch_1af
    branch_1ac:
        mov dword ptr [esi + 0ch], edx
    branch_1af:
        mov dword ptr [edx + 0ch], ecx
        mov dword ptr [eax], edx
    branch_1b4:
        mov edx, dword ptr [eax]
        mov dword ptr [edx], 0h
        mov edx, dword ptr [eax]
        mov edx, dword ptr [edx + 4h]
        mov dword ptr [edx], 1h
        mov eax, dword ptr [eax]
        mov eax, dword ptr [eax + 4h]
        mov edx, dword ptr [eax + 0ch]
        mov esi, dword ptr [edx + 8h]
        mov dword ptr [eax + 0ch], esi
        mov esi, dword ptr [edx + 8h]
        test esi, esi
        je branch_1df
        mov dword ptr [esi + 4h], eax
    branch_1df:
        mov esi, dword ptr [eax + 4h]
        mov dword ptr [edx + 4h], esi
        mov esi, dword ptr [eax + 4h]
        cmp eax, dword ptr [esi + 8h]
        jne branch_1f2
        mov dword ptr [esi + 8h], edx
        jmp branch_1f5
    branch_1f2:
        mov dword ptr [esi + 0ch], edx
    branch_1f5:
        mov dword ptr [edx + 8h], eax
    branch_1f8:
        mov dword ptr [eax + 4h], edx
    branch_1fb:
        mov edx, dword ptr [ecx + 4h]
        lea eax, [ecx + 4h]
        cmp edx, edi
        jne branch_089
    branch_209:
        mov eax, dword ptr [ebp]
        mov ecx, dword ptr [ebp + 0ch]
        inc eax
        pop edi
        mov dword ptr [ebp], eax
        mov eax, dword ptr [esp + 10h]
        pop esi
        pop ebp
        mov dword ptr [eax], ebx
        mov dword ptr [ecx], 0h
        pop ebx
        ret 8h
    branch_226:
        mov eax, dword ptr [esp + 0ch]
        add ebp, 4h
        mov dword ptr [eax], ebp
        pop ebp
        pop ebx
        ret 8h
    }
}
}
