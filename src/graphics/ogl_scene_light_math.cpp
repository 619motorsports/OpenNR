#include "ogl_scene_lighting.h"
#include <Windows.h>
#include <GL/gl.h>
namespace nr::graphics {
// rend_ogl.dll 10058430, 252 bytes; published vectors and native x87 state.
__declspec(naked) void __cdecl multiply_ogl_light_quaternions_10058430(void*, void*, void*) {
    __asm {
    loc_10058430:
        sub esp, 018h
    loc_10058433:
        mov ecx, dword ptr [esp + 024h]
    loc_10058437:
        mov eax, dword ptr [esp + 020h]
    loc_1005843b:
        mov edx, dword ptr [esp + 01ch]
    loc_1005843f:
        push ebx
    loc_10058440:
        fld dword ptr [ecx + 0ch]
    loc_10058443:
        fmul dword ptr [eax + 0ch]
    loc_10058446:
        fld dword ptr [eax + 08h]
    loc_10058449:
        fmul dword ptr [ecx + 08h]
    loc_1005844c:
        fld dword ptr [ecx + 04h]
    loc_1005844f:
        fmul dword ptr [eax + 04h]
    loc_10058452:
        faddp st(1), st(0)
    loc_10058454:
        fld dword ptr [eax]
    loc_10058456:
        fmul dword ptr [ecx]
    loc_10058458:
        faddp st(1), st(0)
    loc_1005845a:
        fsubp st(1), st(0)
    loc_1005845c:
        fstp dword ptr [esp + 028h]
    loc_10058460:
        fld dword ptr [ecx + 0ch]
    loc_10058463:
        fld st(0)
    loc_10058465:
        fmul dword ptr [eax]
    loc_10058467:
        fstp dword ptr [esp + 04h]
    loc_1005846b:
        fld st(0)
    loc_1005846d:
        fmul dword ptr [eax + 04h]
    loc_10058470:
        fstp dword ptr [esp + 08h]
    loc_10058474:
        fmul dword ptr [eax + 08h]
    loc_10058477:
        fstp dword ptr [esp + 0ch]
    loc_1005847b:
        fld dword ptr [ecx + 04h]
    loc_1005847e:
        fmul dword ptr [eax]
    loc_10058480:
        fld dword ptr [eax + 04h]
    loc_10058483:
        fmul dword ptr [ecx]
    loc_10058485:
        fsubp st(1), st(0)
    loc_10058487:
        fstp dword ptr [esp + 018h]
    loc_1005848b:
        fld dword ptr [eax + 04h]
    loc_1005848e:
        fmul dword ptr [ecx + 08h]
    loc_10058491:
        fld dword ptr [eax + 08h]
    loc_10058494:
        fmul dword ptr [ecx + 04h]
    loc_10058497:
        fsubp st(1), st(0)
    loc_10058499:
        fstp dword ptr [esp + 010h]
    loc_1005849d:
        fld dword ptr [eax + 08h]
    loc_100584a0:
        fmul dword ptr [ecx]
    loc_100584a2:
        fld dword ptr [eax]
    loc_100584a4:
        fmul dword ptr [ecx + 08h]
    loc_100584a7:
        fsubp st(1), st(0)
    loc_100584a9:
        fstp dword ptr [esp + 014h]
    loc_100584ad:
        fld dword ptr [eax + 0ch]
    loc_100584b0:
        fld st(0)
    loc_100584b2:
        fmul dword ptr [ecx]
    loc_100584b4:
        lea eax, [esp + 04h]
    loc_100584b8:
        mov dword ptr [esp + 024h], eax
    loc_100584bc:
        fstp dword ptr [edx]
    loc_100584be:
        fld st(0)
    loc_100584c0:
        fmul dword ptr [ecx + 04h]
    loc_100584c3:
        fstp dword ptr [edx + 04h]
    loc_100584c6:
        fmul dword ptr [ecx + 08h]
    loc_100584c9:
        fstp dword ptr [edx + 08h]
    loc_100584cc:
        mov eax, dword ptr [esp + 020h]
    loc_100584d0:
        mov ebx, dword ptr [esp + 020h]
    loc_100584d4:
        mov ecx, dword ptr [esp + 024h]
    loc_100584d8:
        fld dword ptr [ebx]
    loc_100584da:
        fadd dword ptr [ecx]
    loc_100584dc:
        fld dword ptr [ebx + 04h]
    loc_100584df:
        fadd dword ptr [ecx + 04h]
    loc_100584e2:
        fld dword ptr [ebx + 08h]
    loc_100584e5:
        fadd dword ptr [ecx + 08h]
    loc_100584e8:
        fxch st(2)
    loc_100584ea:
        fstp dword ptr [eax]
    loc_100584ec:
        fstp dword ptr [eax + 04h]
    loc_100584ef:
        fstp dword ptr [eax + 08h]
    loc_100584f2:
        lea ecx, [esp + 010h]
    loc_100584f6:
        mov dword ptr [esp + 024h], ecx
    loc_100584fa:
        mov eax, dword ptr [esp + 020h]
    loc_100584fe:
        mov ebx, dword ptr [esp + 020h]
    loc_10058502:
        mov ecx, dword ptr [esp + 024h]
    loc_10058506:
        fld dword ptr [ebx]
    loc_10058508:
        fadd dword ptr [ecx]
    loc_1005850a:
        fld dword ptr [ebx + 04h]
    loc_1005850d:
        fadd dword ptr [ecx + 04h]
    loc_10058510:
        fld dword ptr [ebx + 08h]
    loc_10058513:
        fadd dword ptr [ecx + 08h]
    loc_10058516:
        fxch st(2)
    loc_10058518:
        fstp dword ptr [eax]
    loc_1005851a:
        fstp dword ptr [eax + 04h]
    loc_1005851d:
        fstp dword ptr [eax + 08h]
    loc_10058520:
        mov eax, dword ptr [esp + 028h]
    loc_10058524:
        pop ebx
    loc_10058525:
        mov dword ptr [edx + 0ch], eax
    loc_10058528:
        add esp, 018h
    loc_1005852b:
        _emit 0c3h
    }
}
// rend_ogl.dll 100585E0, 223 bytes; published vectors and native x87 state.
__declspec(naked) void __cdecl make_ogl_light_quaternion_100585e0(void*, void*, void*, void*) {
    __asm {
    loc_100585e0:
        sub esp, 028h
    loc_100585e3:
        fld dword ptr [esp + 030h]
    loc_100585e7:
        fmul dword ptr [ogl_region_offset_scale_10065558]
    loc_100585ed:
        push esi
    loc_100585ee:
        fstp dword ptr [esp + 034h]
    loc_100585f2:
        fld dword ptr [esp + 034h]
    loc_100585f6:
        fsincos
    loc_100585f8:
        fstp dword ptr [esp + 08h]
    loc_100585fc:
        fstp dword ptr [esp + 04h]
    loc_10058600:
        fld dword ptr [esp + 04h]
    loc_10058604:
        mov esi, dword ptr [esp + 030h]
    loc_10058608:
        mov eax, dword ptr [esp + 08h]
    loc_1005860c:
        fstp dword ptr [esi + 08h]
    loc_1005860f:
        fld dword ptr [esp + 038h]
    loc_10058613:
        fmul dword ptr [ogl_region_offset_scale_10065558]
    loc_10058619:
        mov dword ptr [esi + 0ch], eax
    loc_1005861c:
        fstp dword ptr [esp + 034h]
    loc_10058620:
        fld dword ptr [esp + 034h]
    loc_10058624:
        fsincos
    loc_10058626:
        fstp dword ptr [esp + 038h]
    loc_1005862a:
        fstp dword ptr [esp + 030h]
    loc_1005862e:
        fld dword ptr [esp + 03ch]
    loc_10058632:
        fmul dword ptr [ogl_region_offset_scale_10065558]
    loc_10058638:
        mov ecx, dword ptr [esp + 030h]
    loc_1005863c:
        mov edx, dword ptr [esp + 038h]
    loc_10058640:
        mov dword ptr [esp + 010h], ecx
    loc_10058644:
        mov dword ptr [esp + 018h], edx
    loc_10058648:
        fstp dword ptr [esp + 034h]
    loc_1005864c:
        fld dword ptr [esp + 034h]
    loc_10058650:
        fsincos
    loc_10058652:
        fstp dword ptr [esp + 038h]
    loc_10058656:
        fstp dword ptr [esp + 030h]
    loc_1005865a:
        mov eax, dword ptr [esp + 030h]
    loc_1005865e:
        mov ecx, dword ptr [esp + 038h]
    loc_10058662:
        mov dword ptr [esp + 01ch], eax
    loc_10058666:
        lea edx, [esp + 01ch]
    loc_1005866a:
        mov dword ptr [esp + 028h], ecx
    loc_1005866e:
        lea eax, [esp + 0ch]
    loc_10058672:
        push edx
    loc_10058673:
        lea ecx, [esp + 010h]
    loc_10058677:
        push eax
    loc_10058678:
        push ecx
    loc_10058679:
        mov dword ptr [esp + 02ch], 00h
    loc_10058681:
        mov dword ptr [esp + 030h], 00h
    loc_10058689:
        mov dword ptr [esp + 018h], 00h
    loc_10058691:
        mov dword ptr [esp + 020h], 00h
    loc_10058699:
        mov dword ptr [esi], 00h
    loc_1005869f:
        mov dword ptr [esi + 04h], 00h
    loc_100586a6:
        call multiply_ogl_light_quaternions_10058430
    loc_100586ab:
        lea edx, [esp + 018h]
    loc_100586af:
        push edx
    loc_100586b0:
        push esi
    loc_100586b1:
        push esi
    loc_100586b2:
        call multiply_ogl_light_quaternions_10058430
    loc_100586b7:
        add esp, 018h
    loc_100586ba:
        pop esi
    loc_100586bb:
        add esp, 028h
    loc_100586be:
        _emit 0c3h
    }
}
// rend_ogl.dll 100588A0, 171 bytes; published vectors and native x87 state.
__declspec(naked) void __cdecl extract_ogl_light_angles_100588a0(void*, void*, void*, void*) {
    __asm {
    loc_100588a0:
        mov ecx, dword ptr [esp + 010h]
    loc_100588a4:
        mov edx, dword ptr [esp + 04h]
    loc_100588a8:
        mov eax, dword ptr [esp + 08h]
    loc_100588ac:
        fld dword ptr [ecx + 0ch]
    loc_100588af:
        fld dword ptr [ecx]
    loc_100588b1:
        fpatan
    loc_100588b3:
        fstp dword ptr [edx]
    loc_100588b5:
        fld dword ptr [ecx + 0ch]
    loc_100588b8:
        fld dword ptr [ecx]
    loc_100588ba:
        fld st(0)
    loc_100588bc:
        fmul st(0), st(1)
    loc_100588be:
        fld st(2)
    loc_100588c0:
        fmul st(0), st(3)
    loc_100588c2:
        faddp st(1), st(0)
    loc_100588c4:
        fsqrt
    loc_100588c6:
        fstp st(2)
    loc_100588c8:
        fstp st(0)
    loc_100588ca:
        fld dword ptr [ecx + 018h]
    loc_100588cd:
        fchs
    loc_100588cf:
        fld st(1)
    loc_100588d1:
        fpatan
    loc_100588d3:
        fstp dword ptr [eax]
    loc_100588d5:
        fcom qword ptr [ogl_scene_light_view_100673c8]
    loc_100588db:
        fnstsw ax
    loc_100588dd:
        test ah, 05h
    loc_100588e0:
        jp loc_10058915
    loc_100588e2:
        fstp st(0)
    loc_100588e4:
        fld dword ptr [ecx + 014h]
    loc_100588e7:
        fld dword ptr [ecx + 08h]
    loc_100588ea:
        fpatan
    loc_100588ec:
        fsubr dword ptr [edx]
    loc_100588ee:
        mov edx, dword ptr [esp + 0ch]
    loc_100588f2:
        fld st(0)
    loc_100588f4:
        fstp dword ptr [edx]
    loc_100588f6:
        fld dword ptr [ecx + 018h]
    loc_100588f9:
        fcomp dword ptr [ogl_image_zero_10065820]
    loc_100588ff:
        fnstsw ax
    loc_10058901:
        and eax, 04100h
    loc_10058906:
        jne loc_10058912
    loc_10058908:
        fld dword ptr [ogl_scene_light_view_100673c0]
    loc_1005890e:
        fsub st(0), st(1)
    loc_10058910:
        fstp dword ptr [edx]
    loc_10058912:
        fstp st(0)
    loc_10058914:
        _emit 0c3h
    loc_10058915:
        fdivr dword ptr [ogl_upload_one_100653d0]
    loc_1005891b:
        fld st(0)
    loc_1005891d:
        fmul dword ptr [ecx + 0ch]
    loc_10058920:
        fchs
    loc_10058922:
        fxch st(1)
    loc_10058924:
        fmul dword ptr [ecx]
    loc_10058926:
        fld st(0)
    loc_10058928:
        fmul dword ptr [ecx + 014h]
    loc_1005892b:
        fld st(2)
    loc_1005892d:
        fmul dword ptr [ecx + 08h]
    loc_10058930:
        faddp st(1), st(0)
    loc_10058932:
        fchs
    loc_10058934:
        fxch st(1)
    loc_10058936:
        fmul dword ptr [ecx + 010h]
    loc_10058939:
        fxch st(2)
    loc_1005893b:
        fmul dword ptr [ecx + 04h]
    loc_1005893e:
        mov ecx, dword ptr [esp + 0ch]
    loc_10058942:
        faddp st(2), st(0)
    loc_10058944:
        fxch st(1)
    loc_10058946:
        fpatan
    loc_10058948:
        fstp dword ptr [ecx]
    loc_1005894a:
        _emit 0c3h
    }
}
// rend_ogl.dll 10057E50, 101 bytes; published vectors and native x87 state.
__declspec(naked) void __cdecl normalize_ogl_light_direction_10057e50(void*) {
    __asm {
    loc_10057e50:
        mov ecx, dword ptr [esp + 04h]
    loc_10057e54:
        fld dword ptr [ecx + 08h]
    loc_10057e57:
        fld dword ptr [ecx + 04h]
    loc_10057e5a:
        fld dword ptr [ecx]
    loc_10057e5c:
        fld st(0)
    loc_10057e5e:
        fmul st(0), st(1)
    loc_10057e60:
        fld st(2)
    loc_10057e62:
        fmul st(0), st(3)
    loc_10057e64:
        faddp st(1), st(0)
    loc_10057e66:
        fld st(3)
    loc_10057e68:
        fmul st(0), st(4)
    loc_10057e6a:
        faddp st(1), st(0)
    loc_10057e6c:
        fsqrt
    loc_10057e6e:
        fstp st(3)
    loc_10057e70:
        fstp st(0)
    loc_10057e72:
        fstp st(0)
    loc_10057e74:
        fld st(0)
    loc_10057e76:
        fabs
    loc_10057e78:
        fld dword ptr [ogl_scene_light_view_100673bc]
    loc_10057e7e:
        fcompp
    loc_10057e80:
        fnstsw ax
    loc_10057e82:
        and eax, 04100h
    loc_10057e87:
        jne loc_10057e9a
    loc_10057e89:
        xor eax, eax
    loc_10057e8b:
        mov dword ptr [ecx], 03f800000h
    loc_10057e91:
        fstp st(0)
    loc_10057e93:
        mov dword ptr [ecx + 04h], eax
    loc_10057e96:
        mov dword ptr [ecx + 08h], eax
    loc_10057e99:
        _emit 0c3h
    loc_10057e9a:
        fdivr dword ptr [ogl_upload_one_100653d0]
    loc_10057ea0:
        fld st(0)
    loc_10057ea2:
        fmul dword ptr [ecx]
    loc_10057ea4:
        fstp dword ptr [ecx]
    loc_10057ea6:
        fld st(0)
    loc_10057ea8:
        fmul dword ptr [ecx + 04h]
    loc_10057eab:
        fstp dword ptr [ecx + 04h]
    loc_10057eae:
        fmul dword ptr [ecx + 08h]
    loc_10057eb1:
        fstp dword ptr [ecx + 08h]
    loc_10057eb4:
        _emit 0c3h
    }
}
// rend_ogl.dll 10059860, 20 bytes; published vectors and native x87 state.
__declspec(naked) void __cdecl acos_ogl_light_st0_10059860() {
    __asm {
    loc_10059860:
        sub esp, 08h
    loc_10059863:
        fst qword ptr [esp]
    loc_10059866:
        call classify_ogl_light_double_1005b4b8
    loc_1005986b:
        call acos_ogl_light_kernel_1005987d
    loc_10059870:
        add esp, 08h
    loc_10059873:
        _emit 0c3h
    }
}
// rend_ogl.dll 1005987D, 174 bytes; published vectors and native x87 state.
__declspec(naked) void __cdecl acos_ogl_light_kernel_1005987d() {
    __asm {
    loc_1005987d:
        push edx
    loc_1005987e:
        wait
    loc_1005987f:
        fnstcw word ptr [esp]
    loc_10059882:
        je loc_100598f1
    loc_10059884:
        cmp word ptr [esp], 027fh
    loc_1005988a:
        je loc_10059891
    loc_1005988c:
        call ogl_pow_set_precision_1005b445
    loc_10059891:
        cmp eax, 03ff00000h
    loc_10059896:
        jae loc_100598c5
    loc_10059898:
        fld1
    loc_1005989a:
        fadd st(0), st(1)
    loc_1005989c:
        fld1
    loc_1005989e:
        fsub st(0), st(2)
    loc_100598a0:
        fmulp st(1), st(0)
    loc_100598a2:
        fsqrt
    loc_100598a4:
        fxch st(1)
    loc_100598a6:
        fpatan
    loc_100598a8:
        cmp dword ptr [ogl_pow_fast_mode_1017a978], 00h
    loc_100598af:
        jne ogl_pow_control_exit_1005b4ce
    loc_100598b5:
        mov edx, 0dh
    loc_100598ba:
        lea ecx, [ogl_scene_light_view_100724d0]
    loc_100598c0:
        jmp exit_ogl_light_math_1005b4db
    loc_100598c5:
        ja loc_100598ff
    loc_100598c7:
        mov eax, dword ptr [esp + 0ch]
    loc_100598cb:
        mov ecx, eax
    loc_100598cd:
        and eax, 0fffffh
    loc_100598d2:
        or eax, dword ptr [esp + 08h]
    loc_100598d6:
        jne loc_100598ff
    loc_100598d8:
        and ecx, 080000000h
    loc_100598de:
        fstp st(0)
    loc_100598e0:
        je loc_100598e6
    loc_100598e2:
        fldpi
    loc_100598e4:
        jmp loc_100598a8
    loc_100598e6:
        fldz
    loc_100598e8:
        jmp loc_100598a8
    loc_100598ea:
        call classify_ogl_light_nan_1005b45c
    loc_100598ef:
        jmp loc_1005990c
    loc_100598f1:
        test eax, 0fffffh
    loc_100598f6:
        jne loc_100598ea
    loc_100598f8:
        cmp dword ptr [esp + 08h], 00h
    loc_100598fd:
        jne loc_100598ea
    loc_100598ff:
        fstp st(0)
    loc_10059901:
        fld tbyte ptr [ogl_pow_nan_10072870]
    loc_10059907:
        mov eax, 01h
    loc_1005990c:
        cmp dword ptr [ogl_pow_fast_mode_1017a978], 00h
    loc_10059913:
        jne ogl_pow_control_exit_1005b4ce
    loc_10059919:
        mov edx, 0dh
    loc_1005991e:
        lea ecx, [ogl_scene_light_view_100724d0]
    loc_10059924:
        call ogl_pow_unary_error_frame_1005b3e7
    loc_10059929:
        pop edx
    loc_1005992a:
        _emit 0c3h
    }
}
}
