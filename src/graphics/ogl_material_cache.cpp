#include "ogl_material_factory.h"
namespace nr::graphics {
// rend_ogl.dll 1002E460..1002E4BC; retain the original published frame.
__declspec(naked) void** __fastcall find_ogl_material_cache_1002e460(void*, void*, void**, const void*) {
    __asm {
    loc_1002e460:
        push ebx
    loc_1002e461:
        mov ebx, ecx
    loc_1002e463:
        push esi
    loc_1002e464:
        push edi
    loc_1002e465:
        mov esi, dword ptr [ebx + 0ch]
    loc_1002e468:
        xor edi, edi
    loc_1002e46a:
        test esi, esi
    loc_1002e46c:
        je loc_1002e4ae
    loc_1002e46e:
        mov eax, dword ptr [esp + 014h]
    loc_1002e472:
        lea ecx, [esi + 010h]
    loc_1002e475:
        push eax
    loc_1002e476:
        call less_ogl_materials_10028c70
    loc_1002e47b:
        test al, al
    loc_1002e47d:
        je loc_1002e484
    loc_1002e47f:
        mov esi, dword ptr [esi + 0ch]
    loc_1002e482:
        jmp loc_1002e489
    loc_1002e484:
        mov edi, esi
    loc_1002e486:
        mov esi, dword ptr [esi + 08h]
    loc_1002e489:
        test esi, esi
    loc_1002e48b:
        jne loc_1002e46e
    loc_1002e48d:
        test edi, edi
    loc_1002e48f:
        je loc_1002e4ae
    loc_1002e491:
        lea ecx, [edi + 010h]
    loc_1002e494:
        push ecx
    loc_1002e495:
        mov ecx, dword ptr [esp + 018h]
    loc_1002e499:
        call less_ogl_materials_10028c70
    loc_1002e49e:
        test al, al
    loc_1002e4a0:
        jne loc_1002e4ae
    loc_1002e4a2:
        mov eax, dword ptr [esp + 010h]
    loc_1002e4a6:
        mov dword ptr [eax], edi
    loc_1002e4a8:
        pop edi
    loc_1002e4a9:
        pop esi
    loc_1002e4aa:
        pop ebx
    loc_1002e4ab:
        ret 08h
    loc_1002e4ae:
        mov eax, dword ptr [esp + 010h]
    loc_1002e4b2:
        add ebx, 04h
    loc_1002e4b5:
        pop edi
    loc_1002e4b6:
        pop esi
    loc_1002e4b7:
        mov dword ptr [eax], ebx
    loc_1002e4b9:
        pop ebx
    loc_1002e4ba:
        ret 08h
    }
}
// rend_ogl.dll 1002E4C0..1002E703; retain the original published frame.
__declspec(naked) void** __fastcall insert_ogl_material_cache_1002e4c0(void*, void*, void**, const void*) {
    __asm {
    loc_1002e4c0:
        sub esp, 08h
    loc_1002e4c3:
        push ebp
    loc_1002e4c4:
        push edi
    loc_1002e4c5:
        mov edi, ecx
    loc_1002e4c7:
        mov dword ptr [esp + 08h], edi
    loc_1002e4cb:
        call get_ogl_material_allocator_1002e7a0
    loc_1002e4d0:
        push offset ogl_node_label_1006a434
    loc_1002e4d5:
        push 01h
    loc_1002e4d7:
        push 018h
    loc_1002e4d9:
        lea ecx, [eax + 018h]
    loc_1002e4dc:
        call allocate_ogl_texture_node_100063e0
    loc_1002e4e1:
        mov ebp, eax
    loc_1002e4e3:
        test ebp, ebp
    loc_1002e4e5:
        mov dword ptr [esp + 0ch], ebp
    loc_1002e4e9:
        je loc_1002e6f3
    loc_1002e4ef:
        push ebx
    loc_1002e4f0:
        push esi
    loc_1002e4f1:
        mov ecx, ebp
    loc_1002e4f3:
        call initialize_ogl_texture_node_10006410
    loc_1002e4f8:
        mov ebx, dword ptr [esp + 020h]
    loc_1002e4fc:
        mov edx, dword ptr [esp + 010h]
    loc_1002e500:
        mov edi, dword ptr [edi + 0ch]
    loc_1002e503:
        mov esi, ebp
    loc_1002e505:
        mov eax, dword ptr [ebx]
    loc_1002e507:
        mov ecx, dword ptr [ebx + 04h]
    loc_1002e50a:
        mov dword ptr [ebp + 010h], eax
    loc_1002e50d:
        lea eax, [edx + 04h]
    loc_1002e510:
        mov dword ptr [ebp + 014h], ecx
    loc_1002e513:
        mov edx, eax
    loc_1002e515:
        test edi, edi
    loc_1002e517:
        mov cl, 01h
    loc_1002e519:
        je loc_1002e546
    loc_1002e51b:
        lea eax, [edi + 010h]
    loc_1002e51e:
        mov ecx, ebx
    loc_1002e520:
        push eax
    loc_1002e521:
        mov dword ptr [esp + 024h], edi
    loc_1002e525:
        call less_ogl_materials_10028c70
    loc_1002e52a:
        test al, al
    loc_1002e52c:
        je loc_1002e535
    loc_1002e52e:
        mov edi, dword ptr [edi + 08h]
    loc_1002e531:
        mov cl, 01h
    loc_1002e533:
        jmp loc_1002e53a
    loc_1002e535:
        mov edi, dword ptr [edi + 0ch]
    loc_1002e538:
        xor cl, cl
    loc_1002e53a:
        test edi, edi
    loc_1002e53c:
        jne loc_1002e51b
    loc_1002e53e:
        mov edx, dword ptr [esp + 020h]
    loc_1002e542:
        mov ebp, dword ptr [esp + 014h]
    loc_1002e546:
        lea eax, [ebp + 04h]
    loc_1002e549:
        test cl, cl
    loc_1002e54b:
        mov dword ptr [eax], edx
    loc_1002e54d:
        je loc_1002e554
    loc_1002e54f:
        mov dword ptr [edx + 08h], ebp
    loc_1002e552:
        jmp loc_1002e557
    loc_1002e554:
        mov dword ptr [edx + 0ch], ebp
    loc_1002e557:
        mov ebx, dword ptr [esp + 010h]
    loc_1002e55b:
        mov dword ptr [ebp], 01h
    loc_1002e562:
        mov ecx, dword ptr [eax]
    loc_1002e564:
        lea edi, [ebx + 04h]
    loc_1002e567:
        cmp ecx, edi
    loc_1002e569:
        je loc_1002e6d5
    loc_1002e56f:
        mov ecx, dword ptr [eax]
    loc_1002e571:
        cmp dword ptr [ecx], 01h
    loc_1002e574:
        jne loc_1002e6d5
    loc_1002e57a:
        mov edx, dword ptr [ecx + 04h]
    loc_1002e57d:
        cmp ecx, dword ptr [edx + 08h]
    loc_1002e580:
        jne loc_1002e639
    loc_1002e586:
        mov edx, dword ptr [edx + 0ch]
    loc_1002e589:
        test edx, edx
    loc_1002e58b:
        je loc_1002e5b3
    loc_1002e58d:
        cmp dword ptr [edx], 01h
    loc_1002e590:
        jne loc_1002e5b3
    loc_1002e592:
        mov dword ptr [ecx], 00h
    loc_1002e598:
        mov dword ptr [edx], 00h
    loc_1002e59e:
        mov ecx, dword ptr [eax]
    loc_1002e5a0:
        mov edx, dword ptr [ecx + 04h]
    loc_1002e5a3:
        mov dword ptr [edx], 01h
    loc_1002e5a9:
        mov eax, dword ptr [eax]
    loc_1002e5ab:
        mov esi, dword ptr [eax + 04h]
    loc_1002e5ae:
        jmp loc_1002e6c7
    loc_1002e5b3:
        cmp esi, dword ptr [ecx + 0ch]
    loc_1002e5b6:
        jne loc_1002e5ea
    loc_1002e5b8:
        mov esi, ecx
    loc_1002e5ba:
        mov ecx, dword ptr [esi + 0ch]
    loc_1002e5bd:
        mov edx, dword ptr [ecx + 08h]
    loc_1002e5c0:
        mov dword ptr [esi + 0ch], edx
    loc_1002e5c3:
        mov eax, dword ptr [ecx + 08h]
    loc_1002e5c6:
        test eax, eax
    loc_1002e5c8:
        je loc_1002e5cd
    loc_1002e5ca:
        mov dword ptr [eax + 04h], esi
    loc_1002e5cd:
        mov edx, dword ptr [esi + 04h]
    loc_1002e5d0:
        lea eax, [esi + 04h]
    loc_1002e5d3:
        mov dword ptr [ecx + 04h], edx
    loc_1002e5d6:
        mov edx, dword ptr [eax]
    loc_1002e5d8:
        cmp esi, dword ptr [edx + 08h]
    loc_1002e5db:
        jne loc_1002e5e2
    loc_1002e5dd:
        mov dword ptr [edx + 08h], ecx
    loc_1002e5e0:
        jmp loc_1002e5e5
    loc_1002e5e2:
        mov dword ptr [edx + 0ch], ecx
    loc_1002e5e5:
        mov dword ptr [ecx + 08h], esi
    loc_1002e5e8:
        mov dword ptr [eax], ecx
    loc_1002e5ea:
        mov ecx, dword ptr [eax]
    loc_1002e5ec:
        mov dword ptr [ecx], 00h
    loc_1002e5f2:
        mov edx, dword ptr [eax]
    loc_1002e5f4:
        mov ecx, dword ptr [edx + 04h]
    loc_1002e5f7:
        mov dword ptr [ecx], 01h
    loc_1002e5fd:
        mov edx, dword ptr [eax]
    loc_1002e5ff:
        mov eax, dword ptr [edx + 04h]
    loc_1002e602:
        mov ecx, dword ptr [eax + 08h]
    loc_1002e605:
        mov edx, dword ptr [ecx + 0ch]
    loc_1002e608:
        mov dword ptr [eax + 08h], edx
    loc_1002e60b:
        mov edx, dword ptr [ecx + 0ch]
    loc_1002e60e:
        test edx, edx
    loc_1002e610:
        je loc_1002e615
    loc_1002e612:
        mov dword ptr [edx + 04h], eax
    loc_1002e615:
        mov edx, dword ptr [eax + 04h]
    loc_1002e618:
        mov dword ptr [ecx + 04h], edx
    loc_1002e61b:
        mov edx, dword ptr [eax + 04h]
    loc_1002e61e:
        cmp eax, dword ptr [edx + 08h]
    loc_1002e621:
        jne loc_1002e62e
    loc_1002e623:
        mov dword ptr [edx + 08h], ecx
    loc_1002e626:
        mov dword ptr [ecx + 0ch], eax
    loc_1002e629:
        jmp loc_1002e6c4
    loc_1002e62e:
        mov dword ptr [edx + 0ch], ecx
    loc_1002e631:
        mov dword ptr [ecx + 0ch], eax
    loc_1002e634:
        jmp loc_1002e6c4
    loc_1002e639:
        mov edx, dword ptr [edx + 08h]
    loc_1002e63c:
        test edx, edx
    loc_1002e63e:
        je loc_1002e649
    loc_1002e640:
        cmp dword ptr [edx], 01h
    loc_1002e643:
        je loc_1002e592
    loc_1002e649:
        cmp esi, dword ptr [ecx + 08h]
    loc_1002e64c:
        jne loc_1002e680
    loc_1002e64e:
        mov esi, ecx
    loc_1002e650:
        mov ecx, dword ptr [esi + 08h]
    loc_1002e653:
        mov edx, dword ptr [ecx + 0ch]
    loc_1002e656:
        mov dword ptr [esi + 08h], edx
    loc_1002e659:
        mov eax, dword ptr [ecx + 0ch]
    loc_1002e65c:
        test eax, eax
    loc_1002e65e:
        je loc_1002e663
    loc_1002e660:
        mov dword ptr [eax + 04h], esi
    loc_1002e663:
        mov edx, dword ptr [esi + 04h]
    loc_1002e666:
        lea eax, [esi + 04h]
    loc_1002e669:
        mov dword ptr [ecx + 04h], edx
    loc_1002e66c:
        mov edx, dword ptr [eax]
    loc_1002e66e:
        cmp esi, dword ptr [edx + 08h]
    loc_1002e671:
        jne loc_1002e678
    loc_1002e673:
        mov dword ptr [edx + 08h], ecx
    loc_1002e676:
        jmp loc_1002e67b
    loc_1002e678:
        mov dword ptr [edx + 0ch], ecx
    loc_1002e67b:
        mov dword ptr [ecx + 0ch], esi
    loc_1002e67e:
        mov dword ptr [eax], ecx
    loc_1002e680:
        mov ecx, dword ptr [eax]
    loc_1002e682:
        mov dword ptr [ecx], 00h
    loc_1002e688:
        mov edx, dword ptr [eax]
    loc_1002e68a:
        mov ecx, dword ptr [edx + 04h]
    loc_1002e68d:
        mov dword ptr [ecx], 01h
    loc_1002e693:
        mov edx, dword ptr [eax]
    loc_1002e695:
        mov eax, dword ptr [edx + 04h]
    loc_1002e698:
        mov ecx, dword ptr [eax + 0ch]
    loc_1002e69b:
        mov edx, dword ptr [ecx + 08h]
    loc_1002e69e:
        mov dword ptr [eax + 0ch], edx
    loc_1002e6a1:
        mov edx, dword ptr [ecx + 08h]
    loc_1002e6a4:
        test edx, edx
    loc_1002e6a6:
        je loc_1002e6ab
    loc_1002e6a8:
        mov dword ptr [edx + 04h], eax
    loc_1002e6ab:
        mov edx, dword ptr [eax + 04h]
    loc_1002e6ae:
        mov dword ptr [ecx + 04h], edx
    loc_1002e6b1:
        mov edx, dword ptr [eax + 04h]
    loc_1002e6b4:
        cmp eax, dword ptr [edx + 08h]
    loc_1002e6b7:
        jne loc_1002e6be
    loc_1002e6b9:
        mov dword ptr [edx + 08h], ecx
    loc_1002e6bc:
        jmp loc_1002e6c1
    loc_1002e6be:
        mov dword ptr [edx + 0ch], ecx
    loc_1002e6c1:
        mov dword ptr [ecx + 08h], eax
    loc_1002e6c4:
        mov dword ptr [eax + 04h], ecx
    loc_1002e6c7:
        mov ecx, dword ptr [esi + 04h]
    loc_1002e6ca:
        lea eax, [esi + 04h]
    loc_1002e6cd:
        cmp ecx, edi
    loc_1002e6cf:
        jne loc_1002e56f
    loc_1002e6d5:
        mov eax, dword ptr [ebx + 0ch]
    loc_1002e6d8:
        pop esi
    loc_1002e6d9:
        mov dword ptr [eax], 00h
    loc_1002e6df:
        mov eax, dword ptr [ebx]
    loc_1002e6e1:
        inc eax
    loc_1002e6e2:
        mov dword ptr [ebx], eax
    loc_1002e6e4:
        mov eax, dword ptr [esp + 018h]
    loc_1002e6e8:
        pop ebx
    loc_1002e6e9:
        pop edi
    loc_1002e6ea:
        mov dword ptr [eax], ebp
    loc_1002e6ec:
        pop ebp
    loc_1002e6ed:
        add esp, 08h
    loc_1002e6f0:
        ret 08h
    loc_1002e6f3:
        mov eax, dword ptr [esp + 014h]
    loc_1002e6f7:
        add edi, 04h
    loc_1002e6fa:
        mov dword ptr [eax], edi
    loc_1002e6fc:
        pop edi
    loc_1002e6fd:
        pop ebp
    loc_1002e6fe:
        add esp, 08h
    loc_1002e701:
        ret 08h
    }
}
// rend_ogl.dll 10028B70..10028C6D; retain the original published frame.
__declspec(naked) std::uint32_t __fastcall equal_ogl_materials_10028b70(const void*, void*, const void*) {
    __asm {
    loc_10028b70:
        mov eax, dword ptr [esp + 04h]
    loc_10028b74:
        push ebx
    loc_10028b75:
        mov ebx, dword ptr [ecx]
    loc_10028b77:
        push esi
    loc_10028b78:
        mov edx, dword ptr [eax]
    loc_10028b7a:
        push edi
    loc_10028b7b:
        mov ecx, dword ptr [ebx + 020h]
    loc_10028b7e:
        xor ecx, dword ptr [edx + 020h]
    loc_10028b81:
        test ecx, 0ffffffdfh
    loc_10028b87:
        jne loc_10028c66
    loc_10028b8d:
        mov eax, dword ptr [ebx + 0e8h]
    loc_10028b93:
        mov ecx, dword ptr [edx + 0e8h]
    loc_10028b99:
        cmp eax, ecx
    loc_10028b9b:
        jne loc_10028c66
    loc_10028ba1:
        fld dword ptr [ebx + 0e0h]
    loc_10028ba7:
        fcomp dword ptr [edx + 0e0h]
    loc_10028bad:
        fnstsw ax
    loc_10028baf:
        test ah, 044h
    loc_10028bb2:
        jp loc_10028c66
    loc_10028bb8:
        fld dword ptr [ebx + 0e4h]
    loc_10028bbe:
        fcomp dword ptr [edx + 0e4h]
    loc_10028bc4:
        fnstsw ax
    loc_10028bc6:
        test ah, 044h
    loc_10028bc9:
        jp loc_10028c66
    loc_10028bcf:
        mov ecx, dword ptr [ebx + 0ech]
    loc_10028bd5:
        mov eax, dword ptr [edx + 0ech]
    loc_10028bdb:
        cmp ecx, eax
    loc_10028bdd:
        jne loc_10028c66
    loc_10028be3:
        mov ecx, 04h
    loc_10028be8:
        lea edi, [edx + 0b0h]
    loc_10028bee:
        lea esi, [ebx + 0b0h]
    loc_10028bf4:
        xor eax, eax
    loc_10028bf6:
        repe cmpsd
    loc_10028bf8:
        jne loc_10028c66
    loc_10028bfa:
        mov ecx, 04h
    loc_10028bff:
        lea edi, [edx + 0c0h]
    loc_10028c05:
        lea esi, [ebx + 0c0h]
    loc_10028c0b:
        xor eax, eax
    loc_10028c0d:
        repe cmpsd
    loc_10028c0f:
        jne loc_10028c66
    loc_10028c11:
        mov ecx, 04h
    loc_10028c16:
        lea edi, [edx + 0d0h]
    loc_10028c1c:
        lea esi, [ebx + 0d0h]
    loc_10028c22:
        xor eax, eax
    loc_10028c24:
        repe cmpsd
    loc_10028c26:
        jne loc_10028c66
    loc_10028c28:
        mov ecx, dword ptr [ebx + 0f0h]
    loc_10028c2e:
        mov eax, dword ptr [edx + 0f0h]
    loc_10028c34:
        cmp ecx, eax
    loc_10028c36:
        jne loc_10028c66
    loc_10028c38:
        fld dword ptr [ebx + 0f4h]
    loc_10028c3e:
        fcomp dword ptr [edx + 0f4h]
    loc_10028c44:
        fnstsw ax
    loc_10028c46:
        test ah, 044h
    loc_10028c49:
        jp loc_10028c66
    loc_10028c4b:
        fld dword ptr [ebx + 0f8h]
    loc_10028c51:
        fcomp dword ptr [edx + 0f8h]
    loc_10028c57:
        fnstsw ax
    loc_10028c59:
        test ah, 044h
    loc_10028c5c:
        jp loc_10028c66
    loc_10028c5e:
        pop edi
    loc_10028c5f:
        pop esi
    loc_10028c60:
        mov al, 01h
    loc_10028c62:
        pop ebx
    loc_10028c63:
        ret 04h
    loc_10028c66:
        pop edi
    loc_10028c67:
        pop esi
    loc_10028c68:
        xor al, al
    loc_10028c6a:
        pop ebx
    loc_10028c6b:
        ret 04h
    }
}
// rend_ogl.dll 10028C70..10028E67; retain the original published frame.
__declspec(naked) std::uint32_t __fastcall less_ogl_materials_10028c70(const void*, void*, const void*) {
    __asm {
    loc_10028c70:
        mov eax, dword ptr [esp + 04h]
    loc_10028c74:
        push ebx
    loc_10028c75:
        mov ebx, dword ptr [ecx]
    loc_10028c77:
        push esi
    loc_10028c78:
        mov edx, dword ptr [eax]
    loc_10028c7a:
        push edi
    loc_10028c7b:
        mov eax, dword ptr [ebx + 020h]
    loc_10028c7e:
        mov ecx, dword ptr [edx + 020h]
    loc_10028c81:
        cmp eax, ecx
    loc_10028c83:
        jge loc_10028c8d
    loc_10028c85:
        pop edi
    loc_10028c86:
        pop esi
    loc_10028c87:
        mov al, 01h
    loc_10028c89:
        pop ebx
    loc_10028c8a:
        ret 04h
    loc_10028c8d:
        jle loc_10028c97
    loc_10028c8f:
        pop edi
    loc_10028c90:
        pop esi
    loc_10028c91:
        xor al, al
    loc_10028c93:
        pop ebx
    loc_10028c94:
        ret 04h
    loc_10028c97:
        fld dword ptr [ebx + 0e0h]
    loc_10028c9d:
        fcomp dword ptr [edx + 0e0h]
    loc_10028ca3:
        fnstsw ax
    loc_10028ca5:
        test ah, 05h
    loc_10028ca8:
        jp loc_10028cb2
    loc_10028caa:
        pop edi
    loc_10028cab:
        pop esi
    loc_10028cac:
        mov al, 01h
    loc_10028cae:
        pop ebx
    loc_10028caf:
        ret 04h
    loc_10028cb2:
        fld dword ptr [ebx + 0e0h]
    loc_10028cb8:
        fcomp dword ptr [edx + 0e0h]
    loc_10028cbe:
        fnstsw ax
    loc_10028cc0:
        and eax, 04100h
    loc_10028cc5:
        jne loc_10028ccf
    loc_10028cc7:
        pop edi
    loc_10028cc8:
        pop esi
    loc_10028cc9:
        xor al, al
    loc_10028ccb:
        pop ebx
    loc_10028ccc:
        ret 04h
    loc_10028ccf:
        fld dword ptr [ebx + 0e4h]
    loc_10028cd5:
        fcomp dword ptr [edx + 0e4h]
    loc_10028cdb:
        fnstsw ax
    loc_10028cdd:
        test ah, 05h
    loc_10028ce0:
        jp loc_10028cea
    loc_10028ce2:
        pop edi
    loc_10028ce3:
        pop esi
    loc_10028ce4:
        mov al, 01h
    loc_10028ce6:
        pop ebx
    loc_10028ce7:
        ret 04h
    loc_10028cea:
        fld dword ptr [ebx + 0e4h]
    loc_10028cf0:
        fcomp dword ptr [edx + 0e4h]
    loc_10028cf6:
        fnstsw ax
    loc_10028cf8:
        and eax, 04100h
    loc_10028cfd:
        jne loc_10028d07
    loc_10028cff:
        pop edi
    loc_10028d00:
        pop esi
    loc_10028d01:
        xor al, al
    loc_10028d03:
        pop ebx
    loc_10028d04:
        ret 04h
    loc_10028d07:
        mov eax, dword ptr [ebx + 0ech]
    loc_10028d0d:
        mov ecx, dword ptr [edx + 0ech]
    loc_10028d13:
        cmp eax, ecx
    loc_10028d15:
        jge loc_10028d1f
    loc_10028d17:
        pop edi
    loc_10028d18:
        pop esi
    loc_10028d19:
        mov al, 01h
    loc_10028d1b:
        pop ebx
    loc_10028d1c:
        ret 04h
    loc_10028d1f:
        jle loc_10028d29
    loc_10028d21:
        pop edi
    loc_10028d22:
        pop esi
    loc_10028d23:
        xor al, al
    loc_10028d25:
        pop ebx
    loc_10028d26:
        ret 04h
    loc_10028d29:
        mov eax, dword ptr [ebx + 0e8h]
    loc_10028d2f:
        mov ecx, dword ptr [edx + 0e8h]
    loc_10028d35:
        cmp eax, ecx
    loc_10028d37:
        jge loc_10028d41
    loc_10028d39:
        pop edi
    loc_10028d3a:
        pop esi
    loc_10028d3b:
        mov al, 01h
    loc_10028d3d:
        pop ebx
    loc_10028d3e:
        ret 04h
    loc_10028d41:
        jle loc_10028d4b
    loc_10028d43:
        pop edi
    loc_10028d44:
        pop esi
    loc_10028d45:
        xor al, al
    loc_10028d47:
        pop ebx
    loc_10028d48:
        ret 04h
    loc_10028d4b:
        mov eax, dword ptr [ebx + 0f0h]
    loc_10028d51:
        mov ecx, dword ptr [edx + 0f0h]
    loc_10028d57:
        cmp eax, ecx
    loc_10028d59:
        jge loc_10028d63
    loc_10028d5b:
        pop edi
    loc_10028d5c:
        pop esi
    loc_10028d5d:
        mov al, 01h
    loc_10028d5f:
        pop ebx
    loc_10028d60:
        ret 04h
    loc_10028d63:
        jle loc_10028d6d
    loc_10028d65:
        pop edi
    loc_10028d66:
        pop esi
    loc_10028d67:
        xor al, al
    loc_10028d69:
        pop ebx
    loc_10028d6a:
        ret 04h
    loc_10028d6d:
        fld dword ptr [ebx + 0f4h]
    loc_10028d73:
        fcomp dword ptr [edx + 0f4h]
    loc_10028d79:
        fnstsw ax
    loc_10028d7b:
        test ah, 05h
    loc_10028d7e:
        jp loc_10028d88
    loc_10028d80:
        pop edi
    loc_10028d81:
        pop esi
    loc_10028d82:
        mov al, 01h
    loc_10028d84:
        pop ebx
    loc_10028d85:
        ret 04h
    loc_10028d88:
        fld dword ptr [ebx + 0f4h]
    loc_10028d8e:
        fcomp dword ptr [edx + 0f4h]
    loc_10028d94:
        fnstsw ax
    loc_10028d96:
        and eax, 04100h
    loc_10028d9b:
        jne loc_10028da5
    loc_10028d9d:
        pop edi
    loc_10028d9e:
        pop esi
    loc_10028d9f:
        xor al, al
    loc_10028da1:
        pop ebx
    loc_10028da2:
        ret 04h
    loc_10028da5:
        fld dword ptr [ebx + 0f8h]
    loc_10028dab:
        fcomp dword ptr [edx + 0f8h]
    loc_10028db1:
        fnstsw ax
    loc_10028db3:
        test ah, 05h
    loc_10028db6:
        jp loc_10028dc0
    loc_10028db8:
        pop edi
    loc_10028db9:
        pop esi
    loc_10028dba:
        mov al, 01h
    loc_10028dbc:
        pop ebx
    loc_10028dbd:
        ret 04h
    loc_10028dc0:
        fld dword ptr [ebx + 0f8h]
    loc_10028dc6:
        fcomp dword ptr [edx + 0f8h]
    loc_10028dcc:
        fnstsw ax
    loc_10028dce:
        and eax, 04100h
    loc_10028dd3:
        jne loc_10028ddd
    loc_10028dd5:
        pop edi
    loc_10028dd6:
        pop esi
    loc_10028dd7:
        xor al, al
    loc_10028dd9:
        pop ebx
    loc_10028dda:
        ret 04h
    loc_10028ddd:
        mov ecx, 010h
    loc_10028de2:
        lea edi, [edx + 0b0h]
    loc_10028de8:
        lea esi, [ebx + 0b0h]
    loc_10028dee:
        xor eax, eax
    loc_10028df0:
        repe cmpsb
    loc_10028df2:
        je loc_10028df9
    loc_10028df4:
        sbb eax, eax
    loc_10028df6:
        sbb eax, -01h
    loc_10028df9:
        test eax, eax
    loc_10028dfb:
        jge loc_10028e05
    loc_10028dfd:
        pop edi
    loc_10028dfe:
        pop esi
    loc_10028dff:
        mov al, 01h
    loc_10028e01:
        pop ebx
    loc_10028e02:
        ret 04h
    loc_10028e05:
        jle loc_10028e0f
    loc_10028e07:
        pop edi
    loc_10028e08:
        pop esi
    loc_10028e09:
        xor al, al
    loc_10028e0b:
        pop ebx
    loc_10028e0c:
        ret 04h
    loc_10028e0f:
        mov ecx, 010h
    loc_10028e14:
        lea edi, [edx + 0c0h]
    loc_10028e1a:
        lea esi, [ebx + 0c0h]
    loc_10028e20:
        xor eax, eax
    loc_10028e22:
        repe cmpsb
    loc_10028e24:
        je loc_10028e2b
    loc_10028e26:
        sbb eax, eax
    loc_10028e28:
        sbb eax, -01h
    loc_10028e2b:
        test eax, eax
    loc_10028e2d:
        jge loc_10028e37
    loc_10028e2f:
        pop edi
    loc_10028e30:
        pop esi
    loc_10028e31:
        mov al, 01h
    loc_10028e33:
        pop ebx
    loc_10028e34:
        ret 04h
    loc_10028e37:
        jle loc_10028e41
    loc_10028e39:
        pop edi
    loc_10028e3a:
        pop esi
    loc_10028e3b:
        xor al, al
    loc_10028e3d:
        pop ebx
    loc_10028e3e:
        ret 04h
    loc_10028e41:
        mov ecx, 010h
    loc_10028e46:
        lea edi, [edx + 0d0h]
    loc_10028e4c:
        lea esi, [ebx + 0d0h]
    loc_10028e52:
        xor eax, eax
    loc_10028e54:
        repe cmpsb
    loc_10028e56:
        je loc_10028e5d
    loc_10028e58:
        sbb eax, eax
    loc_10028e5a:
        sbb eax, -01h
    loc_10028e5d:
        test eax, eax
    loc_10028e5f:
        pop edi
    loc_10028e60:
        pop esi
    loc_10028e61:
        setl al
    loc_10028e64:
        pop ebx
    loc_10028e65:
        ret 04h
    }
}
}
