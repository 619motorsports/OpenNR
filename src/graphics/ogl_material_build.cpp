#include "ogl_material_build.h"
#include <Windows.h>
#include <GL/gl.h>
namespace nr::graphics {
// rend_ogl.dll 10029490..100296DE. Preserve native public and pending words.
__declspec(naked) std::uint32_t __fastcall build_ogl_effect_material_10029490(void*, void*) {
    __asm {
    loc_10029490:
        push ecx
    loc_10029491:
        push ebx
    loc_10029492:
        push ebp
    loc_10029493:
        push edi
    loc_10029494:
        mov edi, 01h
    loc_10029499:
        mov ebx, ecx
    loc_1002949b:
        xor ebp, ebp
    loc_1002949d:
        mov dword ptr [esp + 0ch], edi
    loc_100294a1:
        call begin_ogl_effect_material_list_10029760
    loc_100294a6:
        cmp eax, edi
    loc_100294a8:
        jne loc_100296d8
    loc_100294ae:
        cmp dword ptr [ogl_material_state_100dc330 + 0ch], ebp
    loc_100294b4:
        je loc_100294c3
    loc_100294b6:
        push ebp
    loc_100294b7:
        call glDepthMask
    loc_100294bd:
        mov dword ptr [ogl_material_state_100dc330 + 0ch], ebp
    loc_100294c3:
        mov eax, dword ptr [ogl_material_state_100dc330 + 014h]
    loc_100294c8:
        push esi
    loc_100294c9:
        mov esi, 0203h
    loc_100294ce:
        cmp eax, esi
    loc_100294d0:
        je loc_100294df
    loc_100294d2:
        push esi
    loc_100294d3:
        call glDepthFunc
    loc_100294d9:
        mov dword ptr [ogl_material_state_100dc330 + 014h], esi
    loc_100294df:
        mov eax, dword ptr [ebx + 05ch]
    loc_100294e2:
        xor esi, esi
    loc_100294e4:
        push offset ogl_material_black_fog_10071a80
    loc_100294e9:
        push 0b66h
    loc_100294ee:
        mov ecx, dword ptr [eax + 01ch]
    loc_100294f1:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_100294f5:
        mov dword ptr [edx + 08h], esi
    loc_100294f8:
        mov eax, dword ptr [ebx + 05ch]
    loc_100294fb:
        mov ecx, dword ptr [eax + 01ch]
    loc_100294fe:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_10029502:
        mov dword ptr [edx + 0ch], esi
    loc_10029505:
        call glFogfv
    loc_1002950b:
        cmp dword ptr [ogl_material_state_100dc330 + 08h], esi
    loc_10029511:
        je loc_10029524
    loc_10029513:
        push 0bc0h
    loc_10029518:
        call glDisable
    loc_1002951e:
        mov dword ptr [ogl_material_state_100dc330 + 08h], esi
    loc_10029524:
        fld dword ptr [ogl_material_state_100dc330 + 018h]
    loc_1002952a:
        fcomp dword ptr [ogl_material_alpha_100667bc]
    loc_10029530:
        fnstsw ax
    loc_10029532:
        test ah, 044h
    loc_10029535:
        jnp loc_10029551
    loc_10029537:
        push 03b810204h
    loc_1002953c:
        push 0206h
    loc_10029541:
        call glAlphaFunc
    loc_10029547:
        mov dword ptr [ogl_material_state_100dc330 + 018h], 03b810204h
    loc_10029551:
        mov eax, dword ptr [ogl_material_state_100dc330 + 04h]
    loc_10029556:
        mov esi, glEnable
    loc_1002955c:
        cmp eax, edi
    loc_1002955e:
        je loc_1002956d
    loc_10029560:
        push 0be2h
    loc_10029565:
        call esi
    loc_10029567:
        mov dword ptr [ogl_material_state_100dc330 + 04h], edi
    loc_1002956d:
        push edi
    loc_1002956e:
        push edi
    loc_1002956f:
        call glBlendFunc
    loc_10029575:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 07fh]
    loc_1002957a:
        cmp eax, 04h
    loc_1002957d:
        je loc_10029627
    loc_10029583:
        cmp eax, 05h
    loc_10029586:
        je loc_10029627
    loc_1002958c:
        cmp eax, 06h
    loc_1002958f:
        jne loc_100296be
    loc_10029595:
        mov ebp, dword ptr [ogl_capabilities_10075d60 + 03fh]
    loc_1002959b:
        mov eax, dword ptr [ogl_material_state_100dc330 + 010h]
    loc_100295a0:
        mov esi, dword ptr [ogl_capabilities_10075d60 + 043h]
    loc_100295a6:
        cmp ebp, eax
    loc_100295a8:
        je loc_100295d4
    loc_100295aa:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 019h]
    loc_100295af:
        cmp eax, edi
    loc_100295b1:
        jle loc_100295cd
    loc_100295b3:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
    loc_100295b8:
        test eax, eax
    loc_100295ba:
        je loc_100295cd
    loc_100295bc:
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
    loc_100295c2:
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], ebp
    loc_100295c8:
        add ecx, ebp
    loc_100295ca:
        push ecx
    loc_100295cb:
        call eax
    loc_100295cd:
        mov eax, ebp
    loc_100295cf:
        mov dword ptr [ogl_material_state_100dc330 + 010h], eax
    loc_100295d4:
        cmp dword ptr [4*eax + ogl_material_state_100dc330 + 01ch], edi
    loc_100295db:
        je loc_100295fa
    loc_100295dd:
        push 0de1h
    loc_100295e2:
        call glEnable
    loc_100295e8:
        mov edx, dword ptr [ogl_material_state_100dc330 + 010h]
    loc_100295ee:
        mov dword ptr [4*edx + ogl_material_state_100dc330 + 01ch], edi
    loc_100295f5:
        mov eax, dword ptr [ogl_material_state_100dc330 + 010h]
    loc_100295fa:
        cmp esi, eax
    loc_100295fc:
        je loc_10029617
    loc_100295fe:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], edi
    loc_10029604:
        jle loc_10029611
    loc_10029606:
        push esi
    loc_10029607:
        mov ecx, offset ogl_capabilities_10075d60
    loc_1002960c:
        call select_ogl_material_unit_1002ddf0
    loc_10029611:
        mov dword ptr [ogl_material_state_100dc330 + 010h], esi
    loc_10029617:
        push edi
    loc_10029618:
        mov ecx, offset ogl_material_state_100dc330
    loc_1002961d:
        call set_ogl_material_texture_1002de20
    loc_10029622:
        jmp loc_100296c2
    loc_10029627:
        mov eax, dword ptr [ebx + 05ch]
    loc_1002962a:
        mov ecx, dword ptr [eax + 01ch]
    loc_1002962d:
        mov ecx, dword ptr [eax + 4*ecx + 08h]
    loc_10029631:
        test ecx, ecx
    loc_10029633:
        je loc_1002963e
    loc_10029635:
        mov edx, dword ptr [eax + 0f4h]
    loc_1002963b:
        mov dword ptr [ecx + 018h], edx
    loc_1002963e:
        mov eax, dword ptr [ogl_material_state_100dc330 + 010h]
    loc_10029643:
        cmp eax, edi
    loc_10029645:
        je loc_10029661
    loc_10029647:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], edi
    loc_1002964d:
        jle loc_1002965a
    loc_1002964f:
        push edi
    loc_10029650:
        mov ecx, offset ogl_capabilities_10075d60
    loc_10029655:
        call select_ogl_material_unit_1002ddf0
    loc_1002965a:
        mov eax, edi
    loc_1002965c:
        mov dword ptr [ogl_material_state_100dc330 + 010h], eax
    loc_10029661:
        cmp dword ptr [4*eax + ogl_material_state_100dc330 + 01ch], edi
    loc_10029668:
        je loc_10029682
    loc_1002966a:
        push 0de1h
    loc_1002966f:
        call esi
    loc_10029671:
        mov eax, dword ptr [ogl_material_state_100dc330 + 010h]
    loc_10029676:
        mov dword ptr [4*eax + ogl_material_state_100dc330 + 01ch], edi
    loc_1002967d:
        mov eax, dword ptr [ogl_material_state_100dc330 + 010h]
    loc_10029682:
        test eax, eax
    loc_10029684:
        je loc_100296a1
    loc_10029686:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], edi
    loc_1002968c:
        jle loc_1002969a
    loc_1002968e:
        push 00h
    loc_10029690:
        mov ecx, offset ogl_capabilities_10075d60
    loc_10029695:
        call select_ogl_material_unit_1002ddf0
    loc_1002969a:
        xor eax, eax
    loc_1002969c:
        mov dword ptr [ogl_material_state_100dc330 + 010h], eax
    loc_100296a1:
        cmp dword ptr [4*eax + ogl_material_state_100dc330 + 01ch], edi
    loc_100296a8:
        je loc_100296be
    loc_100296aa:
        push 0de1h
    loc_100296af:
        call esi
    loc_100296b1:
        mov ecx, dword ptr [ogl_material_state_100dc330 + 010h]
    loc_100296b7:
        mov dword ptr [4*ecx + ogl_material_state_100dc330 + 01ch], edi
    loc_100296be:
        mov esi, dword ptr [esp + 010h]
    loc_100296c2:
        push esi
    loc_100296c3:
        push ebp
    loc_100296c4:
        push edi
    loc_100296c5:
        push 04h
    loc_100296c7:
        push 06h
    loc_100296c9:
        push 00h
    loc_100296cb:
        mov ecx, ebx
    loc_100296cd:
        call finish_ogl_effect_material_10029980
    loc_100296d2:
        pop esi
    loc_100296d3:
        pop edi
    loc_100296d4:
        pop ebp
    loc_100296d5:
        pop ebx
    loc_100296d6:
        pop ecx
    loc_100296d7:
        _emit 0C3h
    loc_100296d8:
        pop edi
    loc_100296d9:
        pop ebp
    loc_100296da:
        xor eax, eax
    loc_100296dc:
        pop ebx
    loc_100296dd:
        pop ecx
    loc_100296de:
        _emit 0C3h
    }
}
// rend_ogl.dll 10029840..1002997A. Preserve native public and pending words.
__declspec(naked) std::uint32_t __fastcall finish_ogl_material_10029840(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
    loc_10029840:
        push ecx
    loc_10029841:
        mov eax, dword ptr [ogl_material_state_100dc330 + 010h]
    loc_10029846:
        push ebx
    loc_10029847:
        mov ebx, dword ptr [ogl_capabilities_10075d60 + 019h]
    loc_1002984d:
        push ebp
    loc_1002984e:
        push esi
    loc_1002984f:
        mov esi, 01h
    loc_10029854:
        xor ebp, ebp
    loc_10029856:
        cmp ebx, esi
    loc_10029858:
        mov dword ptr [esp + 0ch], ecx
    loc_1002985c:
        jle loc_100298bb
    loc_1002985e:
        push edi
    loc_1002985f:
        mov edi, glDisable
    loc_10029865:
        cmp esi, eax
    loc_10029867:
        je loc_10029893
    loc_10029869:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], 01h
    loc_10029870:
        jle loc_1002988c
    loc_10029872:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
    loc_10029877:
        cmp eax, ebp
    loc_10029879:
        je loc_1002988c
    loc_1002987b:
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
    loc_10029881:
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], esi
    loc_10029887:
        add ecx, esi
    loc_10029889:
        push ecx
    loc_1002988a:
        call eax
    loc_1002988c:
        mov eax, esi
    loc_1002988e:
        mov dword ptr [ogl_material_state_100dc330 + 010h], eax
    loc_10029893:
        cmp dword ptr [4*eax + ogl_material_state_100dc330 + 01ch], ebp
    loc_1002989a:
        je loc_100298b5
    loc_1002989c:
        push 0de1h
    loc_100298a1:
        call edi
    loc_100298a3:
        mov edx, dword ptr [ogl_material_state_100dc330 + 010h]
    loc_100298a9:
        mov dword ptr [4*edx + ogl_material_state_100dc330 + 01ch], ebp
    loc_100298b0:
        mov eax, dword ptr [ogl_material_state_100dc330 + 010h]
    loc_100298b5:
        inc esi
    loc_100298b6:
        cmp esi, ebx
    loc_100298b8:
        jl loc_10029865
    loc_100298ba:
        pop edi
    loc_100298bb:
        cmp eax, ebp
    loc_100298bd:
        je loc_100298e6
    loc_100298bf:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], 01h
    loc_100298c6:
        jle loc_100298e0
    loc_100298c8:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
    loc_100298cd:
        cmp eax, ebp
    loc_100298cf:
        je loc_100298e0
    loc_100298d1:
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
    loc_100298d7:
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], ebp
    loc_100298dd:
        push ecx
    loc_100298de:
        call eax
    loc_100298e0:
        mov dword ptr [ogl_material_state_100dc330 + 010h], ebp
    loc_100298e6:
        call glEndList
    loc_100298ec:
        push 01h
    loc_100298ee:
        push 01021h
    loc_100298f3:
        push offset ogl_material_finish_path_10071c88
    loc_100298f8:
        call consume_ogl_error_100143b3
    loc_100298fd:
        add esp, 0ch
    loc_10029900:
        test al, al
    loc_10029902:
        jne loc_10029953
    loc_10029904:
        mov edx, dword ptr [esp + 0ch]
    loc_10029908:
        mov esi, dword ptr [ogl_material_state_100dc330 + 01ch]
    loc_1002990e:
        mov eax, dword ptr [edx + 05ch]
    loc_10029911:
        mov ecx, dword ptr [eax + 01ch]
    loc_10029914:
        lea edx, [8*ecx]
    loc_1002991b:
        sub edx, ecx
    loc_1002991d:
        lea ecx, [eax + 4*edx + 024h]
    loc_10029921:
        xor edx, edx
    loc_10029923:
        cmp esi, 01h
    loc_10029926:
        pop esi
    loc_10029927:
        sete dl
    loc_1002992a:
        mov dword ptr [ecx + 04h], edx
    loc_1002992d:
        mov dl, byte ptr [esp + 018h]
    loc_10029931:
        mov byte ptr [ecx + 08h], dl
    loc_10029934:
        mov edx, dword ptr [esp + 014h]
    loc_10029938:
        mov dword ptr [ecx], edx
    loc_1002993a:
        mov edx, dword ptr [esp + 010h]
    loc_1002993e:
        mov dword ptr [ecx + 0ch], edx
    loc_10029941:
        mov ecx, dword ptr [eax + 01ch]
    loc_10029944:
        inc ecx
    loc_10029945:
        pop ebp
    loc_10029946:
        mov dword ptr [eax + 01ch], ecx
    loc_10029949:
        mov eax, 01h
    loc_1002994e:
        pop ebx
    loc_1002994f:
        pop ecx
    loc_10029950:
        ret 0ch
    loc_10029953:
        mov esi, dword ptr [esp + 0ch]
    loc_10029957:
        mov eax, dword ptr [esi + 05ch]
    loc_1002995a:
        mov ecx, dword ptr [eax + 01ch]
    loc_1002995d:
        mov eax, dword ptr [eax + 4*ecx + 08h]
    loc_10029961:
        mov ecx, eax
    loc_10029963:
        mov edx, dword ptr [eax]
    loc_10029965:
        call dword ptr [edx + 04h]
    loc_10029968:
        mov eax, dword ptr [esi + 05ch]
    loc_1002996b:
        pop esi
    loc_1002996c:
        mov ecx, dword ptr [eax + 01ch]
    loc_1002996f:
        mov dword ptr [eax + 4*ecx + 08h], ebp
    loc_10029973:
        pop ebp
    loc_10029974:
        xor eax, eax
    loc_10029976:
        pop ebx
    loc_10029977:
        pop ecx
    loc_10029978:
        ret 0ch
    }
}
// rend_ogl.dll 10029980..10029AC0. Preserve native public and pending words.
__declspec(naked) std::uint32_t __fastcall finish_ogl_effect_material_10029980(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
    loc_10029980:
        push ecx
    loc_10029981:
        mov eax, dword ptr [ogl_material_state_100dc330 + 010h]
    loc_10029986:
        push ebx
    loc_10029987:
        mov ebx, dword ptr [ogl_capabilities_10075d60 + 019h]
    loc_1002998d:
        push ebp
    loc_1002998e:
        push esi
    loc_1002998f:
        xor ebp, ebp
    loc_10029991:
        xor esi, esi
    loc_10029993:
        cmp ebx, ebp
    loc_10029995:
        mov dword ptr [esp + 0ch], ecx
    loc_10029999:
        jle loc_10029a04
    loc_1002999b:
        push edi
    loc_1002999c:
        mov edi, glDisable
    loc_100299a2:
        cmp esi, dword ptr [esp + 028h]
    loc_100299a6:
        je loc_100299fe
    loc_100299a8:
        cmp esi, dword ptr [esp + 02ch]
    loc_100299ac:
        je loc_100299fe
    loc_100299ae:
        cmp esi, eax
    loc_100299b0:
        je loc_100299dc
    loc_100299b2:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], 01h
    loc_100299b9:
        jle loc_100299d5
    loc_100299bb:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
    loc_100299c0:
        cmp eax, ebp
    loc_100299c2:
        je loc_100299d5
    loc_100299c4:
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
    loc_100299ca:
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], esi
    loc_100299d0:
        add ecx, esi
    loc_100299d2:
        push ecx
    loc_100299d3:
        call eax
    loc_100299d5:
        mov eax, esi
    loc_100299d7:
        mov dword ptr [ogl_material_state_100dc330 + 010h], eax
    loc_100299dc:
        cmp dword ptr [4*eax + ogl_material_state_100dc330 + 01ch], ebp
    loc_100299e3:
        je loc_100299fe
    loc_100299e5:
        push 0de1h
    loc_100299ea:
        call edi
    loc_100299ec:
        mov edx, dword ptr [ogl_material_state_100dc330 + 010h]
    loc_100299f2:
        mov dword ptr [4*edx + ogl_material_state_100dc330 + 01ch], ebp
    loc_100299f9:
        mov eax, dword ptr [ogl_material_state_100dc330 + 010h]
    loc_100299fe:
        inc esi
    loc_100299ff:
        cmp esi, ebx
    loc_10029a01:
        jl loc_100299a2
    loc_10029a03:
        pop edi
    loc_10029a04:
        cmp eax, ebp
    loc_10029a06:
        je loc_10029a2f
    loc_10029a08:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], 01h
    loc_10029a0f:
        jle loc_10029a29
    loc_10029a11:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
    loc_10029a16:
        cmp eax, ebp
    loc_10029a18:
        je loc_10029a29
    loc_10029a1a:
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
    loc_10029a20:
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], ebp
    loc_10029a26:
        push ecx
    loc_10029a27:
        call eax
    loc_10029a29:
        mov dword ptr [ogl_material_state_100dc330 + 010h], ebp
    loc_10029a2f:
        call glEndList
    loc_10029a35:
        push 01h
    loc_10029a37:
        push 01067h
    loc_10029a3c:
        push offset ogl_effect_finish_path_10071cc8
    loc_10029a41:
        call consume_ogl_error_100143b3
    loc_10029a46:
        add esp, 0ch
    loc_10029a49:
        test al, al
    loc_10029a4b:
        jne loc_10029a99
    loc_10029a4d:
        mov edx, dword ptr [esp + 0ch]
    loc_10029a51:
        pop esi
    loc_10029a52:
        pop ebp
    loc_10029a53:
        pop ebx
    loc_10029a54:
        mov ecx, dword ptr [edx + 05ch]
    loc_10029a57:
        mov eax, dword ptr [ecx + 01ch]
    loc_10029a5a:
        lea edx, [8*eax]
    loc_10029a61:
        sub edx, eax
    loc_10029a63:
        lea eax, [ecx + 4*edx + 024h]
    loc_10029a67:
        mov dl, byte ptr [esp + 014h]
    loc_10029a6b:
        mov byte ptr [eax + 08h], dl
    loc_10029a6e:
        mov edx, dword ptr [esp + 010h]
    loc_10029a72:
        mov dword ptr [eax], edx
    loc_10029a74:
        mov edx, dword ptr [esp + 08h]
    loc_10029a78:
        mov dword ptr [eax + 04h], 02h
    loc_10029a7f:
        mov dword ptr [eax + 0ch], edx
    loc_10029a82:
        mov edx, dword ptr [esp + 0ch]
    loc_10029a86:
        mov dword ptr [eax + 010h], edx
    loc_10029a89:
        mov eax, dword ptr [ecx + 01ch]
    loc_10029a8c:
        inc eax
    loc_10029a8d:
        mov dword ptr [ecx + 01ch], eax
    loc_10029a90:
        mov eax, 01h
    loc_10029a95:
        pop ecx
    loc_10029a96:
        ret 018h
    loc_10029a99:
        mov esi, dword ptr [esp + 0ch]
    loc_10029a9d:
        mov eax, dword ptr [esi + 05ch]
    loc_10029aa0:
        mov ecx, dword ptr [eax + 01ch]
    loc_10029aa3:
        mov eax, dword ptr [eax + 4*ecx + 08h]
    loc_10029aa7:
        mov ecx, eax
    loc_10029aa9:
        mov edx, dword ptr [eax]
    loc_10029aab:
        call dword ptr [edx + 04h]
    loc_10029aae:
        mov eax, dword ptr [esi + 05ch]
    loc_10029ab1:
        pop esi
    loc_10029ab2:
        mov ecx, dword ptr [eax + 01ch]
    loc_10029ab5:
        mov dword ptr [eax + 4*ecx + 08h], ebp
    loc_10029ab9:
        pop ebp
    loc_10029aba:
        xor eax, eax
    loc_10029abc:
        pop ebx
    loc_10029abd:
        pop ecx
    loc_10029abe:
        ret 018h
    }
}
// rend_ogl.dll 10029AD0..10029C43. Preserve native public and pending words.
__declspec(naked) std::uint32_t __fastcall build_ogl_base_material_10029ad0(void*, void*) {
    __asm {
    loc_10029ad0:
        sub esp, 010h
    loc_10029ad3:
        push ebx
    loc_10029ad4:
        push esi
    loc_10029ad5:
        mov esi, ecx
    loc_10029ad7:
        call begin_ogl_material_list_100296e0
    loc_10029adc:
        mov ebx, 01h
    loc_10029ae1:
        cmp eax, ebx
    loc_10029ae3:
        jne loc_10029c3c
    loc_10029ae9:
        mov eax, dword ptr [ogl_material_state_100dc330 + 010h]
    loc_10029aee:
        push ebp
    loc_10029aef:
        xor ebp, ebp
    loc_10029af1:
        push edi
    loc_10029af2:
        cmp eax, ebp
    loc_10029af4:
        je loc_10029b1d
    loc_10029af6:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 019h]
    loc_10029afb:
        cmp eax, ebx
    loc_10029afd:
        jle loc_10029b17
    loc_10029aff:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
    loc_10029b04:
        cmp eax, ebp
    loc_10029b06:
        je loc_10029b17
    loc_10029b08:
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
    loc_10029b0e:
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], ebp
    loc_10029b14:
        push ecx
    loc_10029b15:
        call eax
    loc_10029b17:
        mov dword ptr [ogl_material_state_100dc330 + 010h], ebp
    loc_10029b1d:
        mov eax, dword ptr [esi + 05ch]
    loc_10029b20:
        mov edx, dword ptr [eax + 01ch]
    loc_10029b23:
        mov eax, dword ptr [eax + 4*edx + 08h]
    loc_10029b27:
        mov dword ptr [eax + 08h], ebp
    loc_10029b2a:
        mov eax, dword ptr [esi + 05ch]
    loc_10029b2d:
        mov ecx, dword ptr [eax + 01ch]
    loc_10029b30:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_10029b34:
        mov eax, dword ptr [ogl_material_state_100dc330 + 0ch]
    loc_10029b39:
        cmp eax, ebp
    loc_10029b3b:
        mov dword ptr [edx + 0ch], ebx
    loc_10029b3e:
        je loc_10029b4d
    loc_10029b40:
        push ebp
    loc_10029b41:
        call glDepthMask
    loc_10029b47:
        mov dword ptr [ogl_material_state_100dc330 + 0ch], ebp
    loc_10029b4d:
        mov eax, dword ptr [ogl_material_state_100dc330 + 014h]
    loc_10029b52:
        mov edi, 0202h
    loc_10029b57:
        cmp eax, edi
    loc_10029b59:
        je loc_10029b68
    loc_10029b5b:
        push edi
    loc_10029b5c:
        call glDepthFunc
    loc_10029b62:
        mov dword ptr [ogl_material_state_100dc330 + 014h], edi
    loc_10029b68:
        lea eax, [esp + 010h]
    loc_10029b6c:
        mov dword ptr [esp + 010h], 03f800000h
    loc_10029b74:
        push eax
    loc_10029b75:
        push 0b66h
    loc_10029b7a:
        mov dword ptr [esp + 01ch], 03f800000h
    loc_10029b82:
        mov dword ptr [esp + 020h], 03f800000h
    loc_10029b8a:
        mov dword ptr [esp + 024h], 03f800000h
    loc_10029b92:
        call glFogfv
    loc_10029b98:
        mov ecx, dword ptr [ogl_material_state_100dc330 + 010h]
    loc_10029b9e:
        mov edi, glEnable
    loc_10029ba4:
        cmp dword ptr [4*ecx + ogl_material_state_100dc330 + 01ch], ebx
    loc_10029bab:
        je loc_10029bc1
    loc_10029bad:
        push 0de1h
    loc_10029bb2:
        call edi
    loc_10029bb4:
        mov edx, dword ptr [ogl_material_state_100dc330 + 010h]
    loc_10029bba:
        mov dword ptr [4*edx + ogl_material_state_100dc330 + 01ch], ebx
    loc_10029bc1:
        cmp dword ptr [ogl_material_state_100dc330 + 08h], ebp
    loc_10029bc7:
        je loc_10029bda
    loc_10029bc9:
        push 0bc0h
    loc_10029bce:
        call glDisable
    loc_10029bd4:
        mov dword ptr [ogl_material_state_100dc330 + 08h], ebp
    loc_10029bda:
        fld dword ptr [ogl_material_state_100dc330 + 018h]
    loc_10029be0:
        fcomp dword ptr [ogl_material_alpha_100667bc]
    loc_10029be6:
        fnstsw ax
    loc_10029be8:
        test ah, 044h
    loc_10029beb:
        jnp loc_10029c07
    loc_10029bed:
        push 03b810204h
    loc_10029bf2:
        push 0206h
    loc_10029bf7:
        call glAlphaFunc
    loc_10029bfd:
        mov dword ptr [ogl_material_state_100dc330 + 018h], 03b810204h
    loc_10029c07:
        cmp dword ptr [ogl_material_state_100dc330 + 04h], ebx
    loc_10029c0d:
        je loc_10029c1c
    loc_10029c0f:
        push 0be2h
    loc_10029c14:
        call edi
    loc_10029c16:
        mov dword ptr [ogl_material_state_100dc330 + 04h], ebx
    loc_10029c1c:
        push ebp
    loc_10029c1d:
        push 0306h
    loc_10029c22:
        call glBlendFunc
    loc_10029c28:
        push ebp
    loc_10029c29:
        push 02h
    loc_10029c2b:
        push 04h
    loc_10029c2d:
        mov ecx, esi
    loc_10029c2f:
        call finish_ogl_material_10029840
    loc_10029c34:
        pop edi
    loc_10029c35:
        pop ebp
    loc_10029c36:
        pop esi
    loc_10029c37:
        pop ebx
    loc_10029c38:
        add esp, 010h
    loc_10029c3b:
        _emit 0C3h
    loc_10029c3c:
        pop esi
    loc_10029c3d:
        xor eax, eax
    loc_10029c3f:
        pop ebx
    loc_10029c40:
        add esp, 010h
    loc_10029c43:
        _emit 0C3h
    }
}
// rend_ogl.dll 1002DDF0..1002DE11. Preserve native public and pending words.
__declspec(naked) std::uint32_t __fastcall select_ogl_material_unit_1002ddf0(void*, void*, std::uint32_t) {
    __asm {
    loc_1002ddf0:
        cmp dword ptr [ecx + 019h], 01h
    loc_1002ddf4:
        jle loc_1002de0f
    loc_1002ddf6:
        mov eax, dword ptr [ecx + 02bh]
    loc_1002ddf9:
        test eax, eax
    loc_1002ddfb:
        je loc_1002de0f
    loc_1002ddfd:
        mov edx, dword ptr [esp + 04h]
    loc_1002de01:
        mov dword ptr [ecx + 0ch], edx
    loc_1002de04:
        mov ecx, dword ptr [ecx + 027h]
    loc_1002de07:
        add ecx, edx
    loc_1002de09:
        mov dword ptr [esp + 04h], ecx
    loc_1002de0d:
        jmp eax
    loc_1002de0f:
        ret 04h
    }
}
// rend_ogl.dll 1002DE20..1002DE5D. Preserve native public and pending words.
__declspec(naked) std::uint32_t __fastcall set_ogl_material_texture_1002de20(void*, void*, std::uint32_t) {
    __asm {
    loc_1002de20:
        push esi
    loc_1002de21:
        mov esi, ecx
    loc_1002de23:
        push edi
    loc_1002de24:
        mov edi, dword ptr [esp + 0ch]
    loc_1002de28:
        mov eax, dword ptr [esi + 010h]
    loc_1002de2b:
        cmp dword ptr [esi + 4*eax + 01ch], edi
    loc_1002de2f:
        je loc_1002de59
    loc_1002de31:
        test edi, edi
    loc_1002de33:
        push 0de1h
    loc_1002de38:
        je loc_1002de4c
    loc_1002de3a:
        call glEnable
    loc_1002de40:
        mov ecx, dword ptr [esi + 010h]
    loc_1002de43:
        mov dword ptr [esi + 4*ecx + 01ch], edi
    loc_1002de47:
        pop edi
    loc_1002de48:
        pop esi
    loc_1002de49:
        ret 04h
    loc_1002de4c:
        call glDisable
    loc_1002de52:
        mov ecx, dword ptr [esi + 010h]
    loc_1002de55:
        mov dword ptr [esi + 4*ecx + 01ch], edi
    loc_1002de59:
        pop edi
    loc_1002de5a:
        pop esi
    loc_1002de5b:
        ret 04h
    }
}
}
