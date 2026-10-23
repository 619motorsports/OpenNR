#include "ogl_scene_lighting.h"
#include <Windows.h>
#include <GL/gl.h>
namespace nr::graphics {
// rend_ogl.dll 10051A70, 640 bytes; published vectors and native x87 state.
__declspec(naked) void __fastcall update_ogl_directional_light_10051a70(void*, void*, void*, void*, void*) {
    __asm {
    loc_10051a70:
        sub esp, 044h
    loc_10051a73:
        mov eax, dword ptr [ecx + 02bf45h]
    loc_10051a79:
        mov dword ptr [esp + 024h], 00h
    loc_10051a81:
        mov dword ptr [esp + 028h], 00h
    loc_10051a89:
        mov dword ptr [esp + 02ch], 00h
    loc_10051a91:
        mov dword ptr [esp + 030h], 03f800000h
    loc_10051a99:
        mov dword ptr [esp + 034h], 00h
    loc_10051aa1:
        mov dword ptr [esp + 038h], 00h
    loc_10051aa9:
        mov dword ptr [esp + 03ch], 00h
    loc_10051ab1:
        mov dword ptr [esp + 040h], 03f800000h
    loc_10051ab9:
        mov eax, dword ptr [eax]
    loc_10051abb:
        fld dword ptr [eax + 024h]
    loc_10051abe:
        fld dword ptr [eax + 028h]
    loc_10051ac1:
        fld dword ptr [eax + 014h]
    loc_10051ac4:
        mov edx, dword ptr [eax + 0ch]
    loc_10051ac7:
        mov ecx, dword ptr [eax + 02ch]
    loc_10051aca:
        fst dword ptr [esp + 014h]
    loc_10051ace:
        fld dword ptr [eax + 020h]
    loc_10051ad1:
        mov dword ptr [esp + 0ch], edx
    loc_10051ad5:
        mov edx, dword ptr [eax + 018h]
    loc_10051ad8:
        fst dword ptr [esp + 08h]
    loc_10051adc:
        _emit 089h
        _emit 054h
        _emit 024h
        _emit 00h
    loc_10051ae0:
        mov dword ptr [esp + 020h], ecx
    loc_10051ae4:
        _emit 0d9h
        _emit 044h
        _emit 024h
        _emit 00h
    loc_10051ae8:
        fcomp dword ptr [ogl_upload_one_100653d0]
    loc_10051aee:
        mov ecx, dword ptr [eax + 010h]
    loc_10051af1:
        mov dword ptr [esp + 010h], ecx
    loc_10051af5:
        mov ecx, dword ptr [eax + 01ch]
    loc_10051af8:
        mov dword ptr [esp + 04h], ecx
    loc_10051afc:
        fnstsw ax
    loc_10051afe:
        and eax, 04100h
    loc_10051b03:
        jne loc_10051b0d
    loc_10051b05:
        _emit 0c7h
        _emit 044h
        _emit 024h
        _emit 00h
        _emit 00h
        _emit 00h
        _emit 080h
        _emit 03fh
    loc_10051b0d:
        fld dword ptr [esp + 04h]
    loc_10051b11:
        fcomp dword ptr [ogl_upload_one_100653d0]
    loc_10051b17:
        fnstsw ax
    loc_10051b19:
        and eax, 04100h
    loc_10051b1e:
        jne loc_10051b28
    loc_10051b20:
        mov dword ptr [esp + 04h], 03f800000h
    loc_10051b28:
        fcomp dword ptr [ogl_upload_one_100653d0]
    loc_10051b2e:
        fnstsw ax
    loc_10051b30:
        and eax, 04100h
    loc_10051b35:
        jne loc_10051b3f
    loc_10051b37:
        mov dword ptr [esp + 08h], 03f800000h
    loc_10051b3f:
        fld dword ptr [esp + 0ch]
    loc_10051b43:
        fcomp dword ptr [ogl_upload_one_100653d0]
    loc_10051b49:
        fnstsw ax
    loc_10051b4b:
        and eax, 04100h
    loc_10051b50:
        jne loc_10051b5a
    loc_10051b52:
        mov dword ptr [esp + 0ch], 03f800000h
    loc_10051b5a:
        fld dword ptr [esp + 010h]
    loc_10051b5e:
        fcomp dword ptr [ogl_upload_one_100653d0]
    loc_10051b64:
        fnstsw ax
    loc_10051b66:
        and eax, 04100h
    loc_10051b6b:
        jne loc_10051b75
    loc_10051b6d:
        mov dword ptr [esp + 010h], 03f800000h
    loc_10051b75:
        fcomp dword ptr [ogl_upload_one_100653d0]
    loc_10051b7b:
        fnstsw ax
    loc_10051b7d:
        and eax, 04100h
    loc_10051b82:
        jne loc_10051b8c
    loc_10051b84:
        mov dword ptr [esp + 014h], 03f800000h
    loc_10051b8c:
        push esi
    loc_10051b8d:
        mov esi, dword ptr [esp + 04ch]
    loc_10051b91:
        fxch st(1)
    loc_10051b93:
        fchs
    loc_10051b95:
        fstp dword ptr [esi]
    loc_10051b97:
        push edi
    loc_10051b98:
        mov edi, dword ptr [glLightfv]
    loc_10051b9e:
        fchs
    loc_10051ba0:
        fstp dword ptr [esi + 04h]
    loc_10051ba3:
        fld dword ptr [esp + 028h]
    loc_10051ba7:
        push esi
    loc_10051ba8:
        push 01203h
    loc_10051bad:
        fchs
    loc_10051baf:
        fstp dword ptr [esi + 08h]
    loc_10051bb2:
        push 04000h
    loc_10051bb7:
        mov dword ptr [esi + 0ch], 00h
    loc_10051bbe:
        call edi
    loc_10051bc0:
        mov edx, dword ptr [esp + 08h]
    loc_10051bc4:
        mov eax, dword ptr [esp + 0ch]
    loc_10051bc8:
        mov ecx, dword ptr [esp + 010h]
    loc_10051bcc:
        mov dword ptr [esp + 03ch], edx
    loc_10051bd0:
        lea edx, [esp + 03ch]
    loc_10051bd4:
        mov dword ptr [esp + 040h], eax
    loc_10051bd8:
        push edx
    loc_10051bd9:
        push 01200h
    loc_10051bde:
        push 04000h
    loc_10051be3:
        mov dword ptr [esp + 050h], ecx
    loc_10051be7:
        mov dword ptr [esp + 054h], 03f800000h
    loc_10051bef:
        call edi
    loc_10051bf1:
        mov eax, dword ptr [esp + 014h]
    loc_10051bf5:
        mov ecx, dword ptr [esp + 018h]
    loc_10051bf9:
        mov edx, dword ptr [esp + 01ch]
    loc_10051bfd:
        mov dword ptr [esp + 02ch], eax
    loc_10051c01:
        lea eax, [esp + 02ch]
    loc_10051c05:
        mov dword ptr [esp + 030h], ecx
    loc_10051c09:
        push eax
    loc_10051c0a:
        push 01201h
    loc_10051c0f:
        push 04000h
    loc_10051c14:
        mov dword ptr [esp + 040h], edx
    loc_10051c18:
        mov dword ptr [esp + 044h], 03f800000h
    loc_10051c20:
        call edi
    loc_10051c22:
        lea ecx, [esp + 02ch]
    loc_10051c26:
        push ecx
    loc_10051c27:
        push 01202h
    loc_10051c2c:
        push 04000h
    loc_10051c31:
        call edi
    loc_10051c33:
        mov eax, dword ptr [esi + 04h]
    loc_10051c36:
        mov edx, dword ptr [esi]
    loc_10051c38:
        mov ecx, dword ptr [esi + 08h]
    loc_10051c3b:
        mov dword ptr [ogl_scene_light_state_1017a8c8 + 36], eax
    loc_10051c40:
        mov eax, dword ptr [esp + 02ch]
    loc_10051c44:
        mov dword ptr [ogl_scene_light_state_1017a8c8 + 32], edx
    loc_10051c4a:
        mov edx, dword ptr [esi + 0ch]
    loc_10051c4d:
        mov dword ptr [ogl_scene_light_state_1017a8c8], eax
    loc_10051c52:
        mov eax, dword ptr [esp + 038h]
    loc_10051c56:
        mov dword ptr [ogl_scene_light_state_1017a8c8 + 40], ecx
    loc_10051c5c:
        mov ecx, dword ptr [esp + 030h]
    loc_10051c60:
        mov dword ptr [ogl_scene_light_state_1017a8c8 + 12], eax
    loc_10051c65:
        mov eax, dword ptr [esp + 044h]
    loc_10051c69:
        mov dword ptr [ogl_scene_light_state_1017a8c8 + 44], edx
    loc_10051c6f:
        mov edx, dword ptr [esp + 034h]
    loc_10051c73:
        mov dword ptr [ogl_scene_light_state_1017a8c8 + 4], ecx
    loc_10051c79:
        mov ecx, dword ptr [esp + 03ch]
    loc_10051c7d:
        mov dword ptr [ogl_scene_light_state_1017a8c8 + 24], eax
    loc_10051c82:
        mov eax, dword ptr [esp + 058h]
    loc_10051c86:
        mov dword ptr [ogl_scene_light_state_1017a8c8 + 8], edx
    loc_10051c8c:
        mov edx, dword ptr [esp + 040h]
    loc_10051c90:
        mov dword ptr [ogl_scene_light_state_1017a8c8 + 16], ecx
    loc_10051c96:
        mov ecx, dword ptr [esp + 048h]
    loc_10051c9a:
        pop edi
    loc_10051c9b:
        test eax, eax
    loc_10051c9d:
        mov dword ptr [ogl_scene_light_state_1017a8c8 + 20], edx
    loc_10051ca3:
        mov dword ptr [ogl_scene_light_state_1017a8c8 + 28], ecx
    loc_10051ca9:
        pop esi
    loc_10051caa:
        je loc_10051cc7
    loc_10051cac:
        fld dword ptr [esp + 034h]
    loc_10051cb0:
        fstp dword ptr [eax]
    loc_10051cb2:
        fld dword ptr [esp + 038h]
    loc_10051cb6:
        fstp dword ptr [eax + 04h]
    loc_10051cb9:
        fld dword ptr [esp + 03ch]
    loc_10051cbd:
        fstp dword ptr [eax + 08h]
    loc_10051cc0:
        fld dword ptr [esp + 040h]
    loc_10051cc4:
        fstp dword ptr [eax + 0ch]
    loc_10051cc7:
        mov eax, dword ptr [esp + 04ch]
    loc_10051ccb:
        test eax, eax
    loc_10051ccd:
        je loc_10051cea
    loc_10051ccf:
        fld dword ptr [esp + 024h]
    loc_10051cd3:
        fstp dword ptr [eax]
    loc_10051cd5:
        fld dword ptr [esp + 028h]
    loc_10051cd9:
        fstp dword ptr [eax + 04h]
    loc_10051cdc:
        fld dword ptr [esp + 02ch]
    loc_10051ce0:
        fstp dword ptr [eax + 08h]
    loc_10051ce3:
        fld dword ptr [esp + 030h]
    loc_10051ce7:
        fstp dword ptr [eax + 0ch]
    loc_10051cea:
        add esp, 044h
    loc_10051ced:
        _emit 0c2h
        _emit 0ch
        _emit 00h
    }
}
// rend_ogl.dll 10054D50, 226 bytes; published vectors and native x87 state.
__declspec(naked) void __fastcall update_ogl_attached_lights_10054d50(void*, void*) {
    __asm {
    loc_10054d50:
        sub esp, 04ch
    loc_10054d53:
        push ebp
    loc_10054d54:
        mov ebp, dword ptr [ecx + 02c04ah]
    loc_10054d5a:
        test ebp, ebp
    loc_10054d5c:
        je loc_10054e2d
    loc_10054d62:
        push ebx
    loc_10054d63:
        push esi
    loc_10054d64:
        push edi
    loc_10054d65:
        mov ecx, dword ptr [ebp]
    loc_10054d68:
        call read_ogl_resource_filter_1001e490
    loc_10054d6d:
        test eax, eax
    loc_10054d6f:
        je loc_10054e1f
    loc_10054d75:
        mov edx, dword ptr [eax]
    loc_10054d77:
        lea ecx, [esp + 038h]
    loc_10054d7b:
        push ecx
    loc_10054d7c:
        lea ecx, [esp + 020h]
    loc_10054d80:
        push ecx
    loc_10054d81:
        mov ecx, eax
    loc_10054d83:
        call dword ptr [edx + 014h]
    loc_10054d86:
        mov edx, dword ptr [ebp]
    loc_10054d89:
        mov ebx, dword ptr [edx + 030h]
    loc_10054d8c:
        test ebx, ebx
    loc_10054d8e:
        je loc_10054e1f
    loc_10054d94:
        mov edx, dword ptr [esp + 024h]
    loc_10054d98:
        mov eax, dword ptr [ebx + 02ch]
    loc_10054d9b:
        push edx
    loc_10054d9c:
        mov edx, dword ptr [esp + 024h]
    loc_10054da0:
        lea ecx, [ebx + 02ch]
    loc_10054da3:
        push edx
    loc_10054da4:
        mov edx, dword ptr [esp + 024h]
    loc_10054da8:
        push edx
    loc_10054da9:
        call dword ptr [eax]
    loc_10054dab:
        lea edi, [ebx + 060h]
    loc_10054dae:
        mov ecx, 09h
    loc_10054db3:
        lea esi, [esp + 038h]
    loc_10054db7:
        lea eax, [esp + 038h]
    loc_10054dbb:
        rep movsd
    loc_10054dbd:
        lea ecx, [esp + 010h]
    loc_10054dc1:
        push eax
    loc_10054dc2:
        lea edx, [esp + 018h]
    loc_10054dc6:
        push ecx
    loc_10054dc7:
        lea eax, [esp + 020h]
    loc_10054dcb:
        push edx
    loc_10054dcc:
        push eax
    loc_10054dcd:
        call extract_ogl_light_angles_100588a0
    loc_10054dd2:
        mov ecx, dword ptr [esp + 020h]
    loc_10054dd6:
        mov edx, dword ptr [esp + 024h]
    loc_10054dda:
        mov eax, dword ptr [esp + 028h]
    loc_10054dde:
        push ecx
    loc_10054ddf:
        push edx
    loc_10054de0:
        lea ecx, [esp + 040h]
    loc_10054de4:
        push eax
    loc_10054de5:
        push ecx
    loc_10054de6:
        call make_ogl_light_quaternion_100585e0
    loc_10054deb:
        fld dword ptr [esp + 054h]
    loc_10054def:
        call acos_ogl_light_st0_10059860
    loc_10054df4:
        mov edx, dword ptr [esp + 048h]
    loc_10054df8:
        mov ecx, dword ptr [esp + 04ch]
    loc_10054dfc:
        fadd st(0), st(0)
    loc_10054dfe:
        lea eax, [ebx + 054h]
    loc_10054e01:
        mov dword ptr [ebx + 058h], ecx
    loc_10054e04:
        push eax
    loc_10054e05:
        fmul dword ptr [ogl_scene_light_view_10067144]
    loc_10054e0b:
        mov dword ptr [eax], edx
    loc_10054e0d:
        mov edx, dword ptr [esp + 054h]
    loc_10054e11:
        mov dword ptr [ebx + 05ch], edx
    loc_10054e14:
        fstp dword ptr [ebx + 050h]
    loc_10054e17:
        call normalize_ogl_light_direction_10057e50
    loc_10054e1c:
        add esp, 024h
    loc_10054e1f:
        mov ebp, dword ptr [ebp + 04h]
    loc_10054e22:
        test ebp, ebp
    loc_10054e24:
        jne loc_10054d65
    loc_10054e2a:
        pop edi
    loc_10054e2b:
        pop esi
    loc_10054e2c:
        pop ebx
    loc_10054e2d:
        pop ebp
    loc_10054e2e:
        add esp, 04ch
    loc_10054e31:
        _emit 0c3h
    }
}
// rend_ogl.dll 10054F40, 207 bytes; published vectors and native x87 state.
__declspec(naked) void __fastcall update_ogl_wind_lights_10054f40(void*, void*) {
    __asm {
    loc_10054f40:
        mov al, byte ptr [ecx + 02c07ah]
    loc_10054f46:
        sub esp, 08h
    loc_10054f49:
        test al, al
    loc_10054f4b:
        push esi
    loc_10054f4c:
        je loc_1005500a
    loc_10054f52:
        fld dword ptr [ecx + 02c06eh]
    loc_10054f58:
        fcomp dword ptr [ogl_image_zero_10065820]
    loc_10054f5e:
        mov byte ptr [ecx + 02c07ah], 00h
    loc_10054f65:
        mov dword ptr [esp + 04h], 00h
    loc_10054f6d:
        fnstsw ax
    loc_10054f6f:
        test ah, 044h
    loc_10054f72:
        jp loc_10054f87
    loc_10054f74:
        fld dword ptr [ecx + 02c072h]
    loc_10054f7a:
        fcomp dword ptr [ogl_image_zero_10065820]
    loc_10054f80:
        fnstsw ax
    loc_10054f82:
        test ah, 044h
    loc_10054f85:
        jnp loc_10054f99
    loc_10054f87:
        fld dword ptr [ecx + 02c072h]
    loc_10054f8d:
        fld dword ptr [ecx + 02c06eh]
    loc_10054f93:
        fpatan
    loc_10054f95:
        fstp dword ptr [esp + 04h]
    loc_10054f99:
        fld dword ptr [ecx + 02c076h]
    loc_10054f9f:
        fld dword ptr [ecx + 02c072h]
    loc_10054fa5:
        fld dword ptr [ecx + 02c06eh]
    loc_10054fab:
        fld st(0)
    loc_10054fad:
        fmul st(0), st(1)
    loc_10054faf:
        fld st(2)
    loc_10054fb1:
        fmul st(0), st(3)
    loc_10054fb3:
        mov esi, dword ptr [ecx + 02c06ah]
    loc_10054fb9:
        test esi, esi
    loc_10054fbb:
        faddp st(1), st(0)
    loc_10054fbd:
        fld st(3)
    loc_10054fbf:
        fmul st(0), st(4)
    loc_10054fc1:
        faddp st(1), st(0)
    loc_10054fc3:
        fsqrt
    loc_10054fc5:
        fstp dword ptr [esp + 08h]
    loc_10054fc9:
        fstp st(0)
    loc_10054fcb:
        fstp st(0)
    loc_10054fcd:
        fstp st(0)
    loc_10054fcf:
        je loc_1005500a
    loc_10054fd1:
        push ebx
    loc_10054fd2:
        mov ebx, dword ptr [esp + 0ch]
    loc_10054fd6:
        push edi
    loc_10054fd7:
        mov edi, dword ptr [esp + 0ch]
    loc_10054fdb:
        mov eax, dword ptr [esi]
    loc_10054fdd:
        test eax, eax
    loc_10054fdf:
        je loc_10055001
    loc_10054fe1:
        mov eax, dword ptr [eax + 030h]
    loc_10054fe4:
        test eax, eax
    loc_10054fe6:
        je loc_10054ff5
    loc_10054fe8:
        lea ecx, [eax + 02ch]
    loc_10054feb:
        push 00h
    loc_10054fed:
        push 00h
    loc_10054fef:
        push edi
    loc_10054ff0:
        mov eax, dword ptr [ecx]
    loc_10054ff2:
        call dword ptr [eax + 08h]
    loc_10054ff5:
        mov ecx, dword ptr [esi + 04h]
    loc_10054ff8:
        test ecx, ecx
    loc_10054ffa:
        je loc_10055001
    loc_10054ffc:
        mov edx, dword ptr [ecx]
    loc_10054ffe:
        push ebx
    loc_10054fff:
        call dword ptr [edx]
    loc_10055001:
        mov esi, dword ptr [esi + 08h]
    loc_10055004:
        test esi, esi
    loc_10055006:
        jne loc_10054fdb
    loc_10055008:
        pop edi
    loc_10055009:
        pop ebx
    loc_1005500a:
        pop esi
    loc_1005500b:
        add esp, 08h
    loc_1005500e:
        _emit 0c3h
    }
}
}
