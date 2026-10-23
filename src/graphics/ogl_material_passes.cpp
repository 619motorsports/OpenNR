#include "ogl_material_passes.h"
#include <Windows.h>
#include <GL/gl.h>
namespace nr::graphics {
// rend_ogl.dll 10029E30, 1018 bytes; native public and callback packets.
__declspec(naked) std::uint32_t __fastcall build_ogl_primary_pass_10029e30(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
    loc_10029e30:
        push ecx
    loc_10029e31:
        push ebx
    loc_10029e32:
        push esi
    loc_10029e33:
        mov esi, ecx
    loc_10029e35:
        mov byte ptr [esp + 08h], 00h
    loc_10029e3a:
        call begin_ogl_material_list_100296e0
    loc_10029e3f:
        mov ebx, 01h
    loc_10029e44:
        cmp eax, ebx
    loc_10029e46:
        jne loc_1002a222
    loc_10029e4c:
        mov eax, dword ptr [ogl_material_state_100dc330 + 16]
    loc_10029e51:
        test eax, eax
    loc_10029e53:
        je loc_10029e84
    loc_10029e55:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 25]
    loc_10029e5a:
        cmp eax, ebx
    loc_10029e5c:
        jle loc_10029e7a
    loc_10029e5e:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 43]
    loc_10029e63:
        test eax, eax
    loc_10029e65:
        je loc_10029e7a
    loc_10029e67:
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 39]
    loc_10029e6d:
        mov dword ptr [ogl_capabilities_10075d60 + 12], 00h
    loc_10029e77:
        push ecx
    loc_10029e78:
        call eax
    loc_10029e7a:
        mov dword ptr [ogl_material_state_100dc330 + 16], 00h
    loc_10029e84:
        mov edx, dword ptr [esi + 05ch]
    loc_10029e87:
        push ebp
    loc_10029e88:
        mov ebp, 02h
    loc_10029e8d:
        xor eax, eax
    loc_10029e8f:
        mov ecx, dword ptr [edx + 0ech]
    loc_10029e95:
        push edi
    loc_10029e96:
        cmp ecx, ebp
    loc_10029e98:
        setne al
    loc_10029e9b:
        mov edi, eax
    loc_10029e9d:
        mov eax, dword ptr [ogl_material_state_100dc330 + 12]
    loc_10029ea2:
        cmp eax, edi
    loc_10029ea4:
        je loc_10029ebb
    loc_10029ea6:
        test edi, edi
    loc_10029ea8:
        je loc_10029ead
    loc_10029eaa:
        push ebx
    loc_10029eab:
        jmp loc_10029eaf
    loc_10029ead:
        push 00h
    loc_10029eaf:
        call dword ptr [glDepthMask]
    loc_10029eb5:
        mov dword ptr [ogl_material_state_100dc330 + 12], edi
    loc_10029ebb:
        mov eax, dword ptr [esi + 0ch]
    loc_10029ebe:
        test al, 04h
    loc_10029ec0:
        je loc_10029ee2
    loc_10029ec2:
        mov eax, dword ptr [esi + 05ch]
    loc_10029ec5:
        mov ecx, dword ptr [eax + 01ch]
    loc_10029ec8:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_10029ecc:
        mov dword ptr [edx + 08h], 00h
    loc_10029ed3:
        mov eax, dword ptr [esi + 05ch]
    loc_10029ed6:
        mov ecx, dword ptr [eax + 01ch]
    loc_10029ed9:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_10029edd:
        mov dword ptr [edx + 0ch], ebx
    loc_10029ee0:
        jmp loc_10029f2e
    loc_10029ee2:
        push 03f800000h
    loc_10029ee7:
        push 03f800000h
    loc_10029eec:
        test al, 02h
    loc_10029eee:
        push 03f800000h
    loc_10029ef3:
        je loc_10029f0a
    loc_10029ef5:
        call dword ptr [glColor3f]
    loc_10029efb:
        mov eax, dword ptr [esi + 05ch]
    loc_10029efe:
        mov ecx, dword ptr [eax + 01ch]
    loc_10029f01:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_10029f05:
        mov dword ptr [edx + 08h], ebx
    loc_10029f08:
        jmp loc_10029f21
    loc_10029f0a:
        call dword ptr [glColor3f]
    loc_10029f10:
        mov eax, dword ptr [esi + 05ch]
    loc_10029f13:
        mov byte ptr [esp + 010h], bl
    loc_10029f17:
        mov ecx, dword ptr [eax + 01ch]
    loc_10029f1a:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_10029f1e:
        mov dword ptr [edx + 08h], ebp
    loc_10029f21:
        mov eax, dword ptr [esi + 05ch]
    loc_10029f24:
        mov ecx, dword ptr [eax + 01ch]
    loc_10029f27:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_10029f2b:
        mov dword ptr [edx + 010h], ebx
    loc_10029f2e:
        mov al, byte ptr [esp + 018h]
    loc_10029f32:
        mov ebp, dword ptr [glEnable]
    loc_10029f38:
        test al, al
    loc_10029f3a:
        je loc_10029fdb
    loc_10029f40:
        mov eax, dword ptr [ogl_material_state_100dc330 + 20]
    loc_10029f45:
        mov edi, 0203h
    loc_10029f4a:
        cmp eax, edi
    loc_10029f4c:
        je loc_10029f5b
    loc_10029f4e:
        push edi
    loc_10029f4f:
        call dword ptr [glDepthFunc]
    loc_10029f55:
        mov dword ptr [ogl_material_state_100dc330 + 20], edi
    loc_10029f5b:
        mov eax, dword ptr [esi + 05ch]
    loc_10029f5e:
        xor edi, edi
    loc_10029f60:
        mov ecx, dword ptr [eax + 0ech]
    loc_10029f66:
        mov eax, dword ptr [ogl_material_state_100dc330 + 4]
    loc_10029f6b:
        cmp ecx, edi
    loc_10029f6d:
        je loc_1002a158
    loc_10029f73:
        cmp eax, ebx
    loc_10029f75:
        je loc_10029f84
    loc_10029f77:
        push 0be2h
    loc_10029f7c:
        call ebp
    loc_10029f7e:
        mov dword ptr [ogl_material_state_100dc330 + 4], ebx
    loc_10029f84:
        cmp dword ptr [ogl_material_state_100dc330 + 8], ebx
    loc_10029f8a:
        je loc_10029f99
    loc_10029f8c:
        push 0bc0h
    loc_10029f91:
        call ebp
    loc_10029f93:
        mov dword ptr [ogl_material_state_100dc330 + 8], ebx
    loc_10029f99:
        fld dword ptr [ogl_material_state_100dc330 + 24]
    loc_10029f9f:
        fcomp dword ptr [ogl_material_alpha_threshold_100667fc]
    loc_10029fa5:
        fnstsw ax
    loc_10029fa7:
        test ah, 044h
    loc_10029faa:
        jnp loc_10029fc6
    loc_10029fac:
        push 03f53a74fh
    loc_10029fb1:
        push 0206h
    loc_10029fb6:
        call dword ptr [glAlphaFunc]
    loc_10029fbc:
        mov dword ptr [ogl_material_state_100dc330 + 24], 03f53a74fh
    loc_10029fc6:
        push 0303h
    loc_10029fcb:
        push 0302h
    loc_10029fd0:
        call dword ptr [glBlendFunc]
    loc_10029fd6:
        jmp loc_1002a1b3
    loc_10029fdb:
        mov edi, dword ptr [glMaterialfv]
    loc_10029fe1:
        push offset ogl_material_black_color_10066664
    loc_10029fe6:
        push 01202h
    loc_10029feb:
        push 0404h
    loc_10029ff0:
        call edi
    loc_10029ff2:
        push 00h
    loc_10029ff4:
        push 01601h
    loc_10029ff9:
        push 0404h
    loc_10029ffe:
        call dword ptr [glMaterialf]
    loc_1002a004:
        mov eax, dword ptr [esi + 040h]
    loc_1002a007:
        test eax, eax
    loc_1002a009:
        je loc_1002a032
    loc_1002a00b:
        mov ecx, dword ptr [esi + 05ch]
    loc_1002a00e:
        push offset ogl_material_blend_color_10071a70
    loc_1002a013:
        push 01200h
    loc_1002a018:
        push 0404h
    loc_1002a01d:
        mov edx, dword ptr [ecx + 0e0h]
    loc_1002a023:
        mov dword ptr [ogl_material_blend_color_10071a70 + 12], edx
    loc_1002a029:
        call edi
    loc_1002a02b:
        push offset ogl_material_blend_color_10071a70
    loc_1002a030:
        jmp loc_1002a051
    loc_1002a032:
        mov eax, dword ptr [esi + 05ch]
    loc_1002a035:
        add eax, 0b0h
    loc_1002a03a:
        push eax
    loc_1002a03b:
        push 01200h
    loc_1002a040:
        push 0404h
    loc_1002a045:
        call edi
    loc_1002a047:
        mov ecx, dword ptr [esi + 05ch]
    loc_1002a04a:
        add ecx, 0c0h
    loc_1002a050:
        push ecx
    loc_1002a051:
        push 01201h
    loc_1002a056:
        push 0404h
    loc_1002a05b:
        call edi
    loc_1002a05d:
        test byte ptr [esi + 0ch], 02h
    loc_1002a061:
        mov eax, dword ptr [ogl_material_state_100dc330 + 20]
    loc_1002a066:
        je loc_1002a0af
    loc_1002a068:
        mov edi, 0203h
    loc_1002a06d:
        cmp eax, edi
    loc_1002a06f:
        je loc_1002a07e
    loc_1002a071:
        push edi
    loc_1002a072:
        call dword ptr [glDepthFunc]
    loc_1002a078:
        mov dword ptr [ogl_material_state_100dc330 + 20], edi
    loc_1002a07e:
        mov edx, dword ptr [esi + 05ch]
    loc_1002a081:
        add edx, 0c0h
    loc_1002a087:
        push edx
    loc_1002a088:
        call dword ptr [glColor4fv]
    loc_1002a08e:
        mov eax, dword ptr [esi + 05ch]
    loc_1002a091:
        mov ecx, dword ptr [eax + 01ch]
    loc_1002a094:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_1002a098:
        mov ecx, 02h
    loc_1002a09d:
        mov dword ptr [edx + 0ch], ecx
    loc_1002a0a0:
        mov eax, dword ptr [esi + 05ch]
    loc_1002a0a3:
        mov edx, dword ptr [eax + 01ch]
    loc_1002a0a6:
        mov eax, dword ptr [eax + 4*edx + 08h]
    loc_1002a0aa:
        mov dword ptr [eax + 010h], ecx
    loc_1002a0ad:
        jmp loc_1002a0c5
    loc_1002a0af:
        mov edi, 0201h
    loc_1002a0b4:
        cmp eax, edi
    loc_1002a0b6:
        je loc_1002a0c5
    loc_1002a0b8:
        push edi
    loc_1002a0b9:
        call dword ptr [glDepthFunc]
    loc_1002a0bf:
        mov dword ptr [ogl_material_state_100dc330 + 20], edi
    loc_1002a0c5:
        mov ecx, dword ptr [esi + 05ch]
    loc_1002a0c8:
        xor edi, edi
    loc_1002a0ca:
        mov eax, dword ptr [ecx + 0ech]
    loc_1002a0d0:
        cmp eax, edi
    loc_1002a0d2:
        mov eax, dword ptr [ogl_material_state_100dc330 + 4]
    loc_1002a0d7:
        je loc_1002a158
    loc_1002a0d9:
        cmp eax, ebx
    loc_1002a0db:
        je loc_1002a0ea
    loc_1002a0dd:
        push 0be2h
    loc_1002a0e2:
        call ebp
    loc_1002a0e4:
        mov dword ptr [ogl_material_state_100dc330 + 4], ebx
    loc_1002a0ea:
        cmp dword ptr [ogl_material_state_100dc330 + 8], ebx
    loc_1002a0f0:
        je loc_1002a0ff
    loc_1002a0f2:
        push 0bc0h
    loc_1002a0f7:
        call ebp
    loc_1002a0f9:
        mov dword ptr [ogl_material_state_100dc330 + 8], ebx
    loc_1002a0ff:
        push 0303h
    loc_1002a104:
        push 0302h
    loc_1002a109:
        call dword ptr [glBlendFunc]
    loc_1002a10f:
        mov edx, dword ptr [esi + 05ch]
    loc_1002a112:
        mov dword ptr [esp + 018h], 03b810204h
    loc_1002a11a:
        cmp dword ptr [edx + 0ech], 02h
    loc_1002a121:
        je loc_1002a12b
    loc_1002a123:
        mov dword ptr [esp + 018h], 03f53a74fh
    loc_1002a12b:
        fld dword ptr [ogl_material_state_100dc330 + 24]
    loc_1002a131:
        fcomp dword ptr [esp + 018h]
    loc_1002a135:
        fnstsw ax
    loc_1002a137:
        test ah, 044h
    loc_1002a13a:
        jnp loc_1002a1b3
    loc_1002a13c:
        mov eax, dword ptr [esp + 018h]
    loc_1002a140:
        push eax
    loc_1002a141:
        push 0206h
    loc_1002a146:
        call dword ptr [glAlphaFunc]
    loc_1002a14c:
        mov ecx, dword ptr [esp + 018h]
    loc_1002a150:
        mov dword ptr [ogl_material_state_100dc330 + 24], ecx
    loc_1002a156:
        jmp loc_1002a1b3
    loc_1002a158:
        cmp eax, edi
    loc_1002a15a:
        je loc_1002a16d
    loc_1002a15c:
        push 0be2h
    loc_1002a161:
        call dword ptr [glDisable]
    loc_1002a167:
        mov dword ptr [ogl_material_state_100dc330 + 4], edi
    loc_1002a16d:
        cmp dword ptr [ogl_material_state_100dc330 + 8], edi
    loc_1002a173:
        je loc_1002a186
    loc_1002a175:
        push 0bc0h
    loc_1002a17a:
        call dword ptr [glDisable]
    loc_1002a180:
        mov dword ptr [ogl_material_state_100dc330 + 8], edi
    loc_1002a186:
        fld dword ptr [ogl_material_state_100dc330 + 24]
    loc_1002a18c:
        fcomp dword ptr [ogl_material_alpha_100667bc]
    loc_1002a192:
        fnstsw ax
    loc_1002a194:
        test ah, 044h
    loc_1002a197:
        jnp loc_1002a1b3
    loc_1002a199:
        push 03b810204h
    loc_1002a19e:
        push 0206h
    loc_1002a1a3:
        call dword ptr [glAlphaFunc]
    loc_1002a1a9:
        mov dword ptr [ogl_material_state_100dc330 + 24], 03b810204h
    loc_1002a1b3:
        mov eax, dword ptr [esi + 040h]
    loc_1002a1b6:
        test eax, eax
    loc_1002a1b8:
        je loc_1002a1de
    loc_1002a1ba:
        mov edx, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002a1c0:
        cmp dword ptr [4*edx + ogl_material_state_100dc330 + 28], ebx
    loc_1002a1c7:
        je loc_1002a20b
    loc_1002a1c9:
        push 0de1h
    loc_1002a1ce:
        call ebp
    loc_1002a1d0:
        mov eax, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002a1d5:
        mov dword ptr [4*eax + ogl_material_state_100dc330 + 28], ebx
    loc_1002a1dc:
        jmp loc_1002a20b
    loc_1002a1de:
        mov ecx, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002a1e4:
        mov eax, dword ptr [4*ecx + ogl_material_state_100dc330 + 28]
    loc_1002a1eb:
        test eax, eax
    loc_1002a1ed:
        je loc_1002a20b
    loc_1002a1ef:
        push 0de1h
    loc_1002a1f4:
        call dword ptr [glDisable]
    loc_1002a1fa:
        mov edx, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002a200:
        mov dword ptr [4*edx + ogl_material_state_100dc330 + 28], 00h
    loc_1002a20b:
        mov eax, dword ptr [esp + 010h]
    loc_1002a20f:
        mov ecx, esi
    loc_1002a211:
        push eax
    loc_1002a212:
        push ebx
    loc_1002a213:
        push 02h
    loc_1002a215:
        call finish_ogl_material_10029840
    loc_1002a21a:
        pop edi
    loc_1002a21b:
        pop ebp
    loc_1002a21c:
        pop esi
    loc_1002a21d:
        pop ebx
    loc_1002a21e:
        pop ecx
    loc_1002a21f:
        ret 08h
    loc_1002a222:
        pop esi
    loc_1002a223:
        xor eax, eax
    loc_1002a225:
        pop ebx
    loc_1002a226:
        pop ecx
    loc_1002a227:
        ret 08h
    }
}
// rend_ogl.dll 1002A240, 412 bytes; native public and callback packets.
__declspec(naked) std::uint32_t __fastcall build_ogl_untextured_pass_1002a240(void*, void*) {
    __asm {
    loc_1002a240:
        push ebx
    loc_1002a241:
        push esi
    loc_1002a242:
        mov esi, ecx
    loc_1002a244:
        call begin_ogl_material_list_100296e0
    loc_1002a249:
        mov ebx, 01h
    loc_1002a24e:
        cmp eax, ebx
    loc_1002a250:
        jne loc_1002a3d7
    loc_1002a256:
        mov eax, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002a25b:
        push ebp
    loc_1002a25c:
        xor ebp, ebp
    loc_1002a25e:
        push edi
    loc_1002a25f:
        cmp eax, ebp
    loc_1002a261:
        je loc_1002a28b
    loc_1002a263:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 25]
    loc_1002a268:
        cmp eax, ebx
    loc_1002a26a:
        jle loc_1002a284
    loc_1002a26c:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 43]
    loc_1002a271:
        cmp eax, ebp
    loc_1002a273:
        je loc_1002a284
    loc_1002a275:
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 39]
    loc_1002a27b:
        mov dword ptr [ogl_capabilities_10075d60 + 12], ebp
    loc_1002a281:
        push ecx
    loc_1002a282:
        call eax
    loc_1002a284:
        xor eax, eax
    loc_1002a286:
        mov dword ptr [ogl_material_state_100dc330 + 16], eax
    loc_1002a28b:
        mov ecx, dword ptr [4*eax + ogl_material_state_100dc330 + 28]
    loc_1002a292:
        mov edi, dword ptr [glDisable]
    loc_1002a298:
        cmp ecx, ebp
    loc_1002a29a:
        je loc_1002a2b0
    loc_1002a29c:
        push 0de1h
    loc_1002a2a1:
        call edi
    loc_1002a2a3:
        mov edx, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002a2a9:
        mov dword ptr [4*edx + ogl_material_state_100dc330 + 28], ebp
    loc_1002a2b0:
        cmp dword ptr [ogl_material_state_100dc330 + 12], ebx
    loc_1002a2b6:
        je loc_1002a2c5
    loc_1002a2b8:
        push ebx
    loc_1002a2b9:
        call dword ptr [glDepthMask]
    loc_1002a2bf:
        mov dword ptr [ogl_material_state_100dc330 + 12], ebx
    loc_1002a2c5:
        mov eax, dword ptr [ogl_material_state_100dc330 + 20]
    loc_1002a2ca:
        mov ebx, 0201h
    loc_1002a2cf:
        cmp eax, ebx
    loc_1002a2d1:
        je loc_1002a2e0
    loc_1002a2d3:
        push ebx
    loc_1002a2d4:
        call dword ptr [glDepthFunc]
    loc_1002a2da:
        mov dword ptr [ogl_material_state_100dc330 + 20], ebx
    loc_1002a2e0:
        cmp dword ptr [ogl_material_state_100dc330 + 4], ebp
    loc_1002a2e6:
        je loc_1002a2f5
    loc_1002a2e8:
        push 0be2h
    loc_1002a2ed:
        call edi
    loc_1002a2ef:
        mov dword ptr [ogl_material_state_100dc330 + 4], ebp
    loc_1002a2f5:
        cmp dword ptr [ogl_material_state_100dc330 + 8], ebp
    loc_1002a2fb:
        je loc_1002a30a
    loc_1002a2fd:
        push 0bc0h
    loc_1002a302:
        call edi
    loc_1002a304:
        mov dword ptr [ogl_material_state_100dc330 + 8], ebp
    loc_1002a30a:
        fld dword ptr [ogl_material_state_100dc330 + 24]
    loc_1002a310:
        fcomp dword ptr [ogl_material_alpha_100667bc]
    loc_1002a316:
        fnstsw ax
    loc_1002a318:
        test ah, 044h
    loc_1002a31b:
        jnp loc_1002a337
    loc_1002a31d:
        push 03b810204h
    loc_1002a322:
        push 0206h
    loc_1002a327:
        call dword ptr [glAlphaFunc]
    loc_1002a32d:
        mov dword ptr [ogl_material_state_100dc330 + 24], 03b810204h
    loc_1002a337:
        mov eax, dword ptr [esi + 05ch]
    loc_1002a33a:
        mov ebx, 02h
    loc_1002a33f:
        mov edi, dword ptr [glMaterialfv]
    loc_1002a345:
        mov ecx, dword ptr [eax + 01ch]
    loc_1002a348:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_1002a34c:
        mov dword ptr [edx + 08h], ebx
    loc_1002a34f:
        mov eax, dword ptr [esi + 05ch]
    loc_1002a352:
        mov ecx, dword ptr [eax + 01ch]
    loc_1002a355:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_1002a359:
        mov dword ptr [edx + 010h], ebx
    loc_1002a35c:
        mov eax, dword ptr [esi + 05ch]
    loc_1002a35f:
        add eax, 0d0h
    loc_1002a364:
        push eax
    loc_1002a365:
        push 01202h
    loc_1002a36a:
        push 0404h
    loc_1002a36f:
        call edi
    loc_1002a371:
        mov ecx, dword ptr [esi + 05ch]
    loc_1002a374:
        mov edx, dword ptr [ecx + 0e4h]
    loc_1002a37a:
        push edx
    loc_1002a37b:
        push 01601h
    loc_1002a380:
        push 0404h
    loc_1002a385:
        call dword ptr [glMaterialf]
    loc_1002a38b:
        mov eax, dword ptr [esi + 05ch]
    loc_1002a38e:
        add eax, 0b0h
    loc_1002a393:
        push eax
    loc_1002a394:
        push 01200h
    loc_1002a399:
        push 0404h
    loc_1002a39e:
        call edi
    loc_1002a3a0:
        mov ecx, dword ptr [esi + 05ch]
    loc_1002a3a3:
        add ecx, 0c0h
    loc_1002a3a9:
        push ecx
    loc_1002a3aa:
        push 01201h
    loc_1002a3af:
        push 0404h
    loc_1002a3b4:
        call edi
    loc_1002a3b6:
        mov edx, dword ptr [esi + 05ch]
    loc_1002a3b9:
        add edx, 0c0h
    loc_1002a3bf:
        push edx
    loc_1002a3c0:
        call dword ptr [glColor4fv]
    loc_1002a3c6:
        push 01h
    loc_1002a3c8:
        push 020h
    loc_1002a3ca:
        push ebx
    loc_1002a3cb:
        mov ecx, esi
    loc_1002a3cd:
        call finish_ogl_material_10029840
    loc_1002a3d2:
        pop edi
    loc_1002a3d3:
        pop ebp
    loc_1002a3d4:
        pop esi
    loc_1002a3d5:
        pop ebx
    loc_1002a3d6:
        _emit 0c3h
    loc_1002a3d7:
        pop esi
    loc_1002a3d8:
        xor eax, eax
    loc_1002a3da:
        pop ebx
    loc_1002a3db:
        _emit 0c3h
    }
}
// rend_ogl.dll 1002A3E0, 387 bytes; native public and callback packets.
__declspec(naked) std::uint32_t __fastcall build_ogl_modulated_pass_1002a3e0(void*, void*) {
    __asm {
    loc_1002a3e0:
        push ecx
    loc_1002a3e1:
        push ebx
    loc_1002a3e2:
        push esi
    loc_1002a3e3:
        mov esi, ecx
    loc_1002a3e5:
        call begin_ogl_material_list_100296e0
    loc_1002a3ea:
        mov ebx, 01h
    loc_1002a3ef:
        cmp eax, ebx
    loc_1002a3f1:
        jne loc_1002a55d
    loc_1002a3f7:
        mov eax, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002a3fc:
        push ebp
    loc_1002a3fd:
        xor ebp, ebp
    loc_1002a3ff:
        push edi
    loc_1002a400:
        cmp eax, ebp
    loc_1002a402:
        je loc_1002a42b
    loc_1002a404:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 25]
    loc_1002a409:
        cmp eax, ebx
    loc_1002a40b:
        jle loc_1002a425
    loc_1002a40d:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 43]
    loc_1002a412:
        cmp eax, ebp
    loc_1002a414:
        je loc_1002a425
    loc_1002a416:
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 39]
    loc_1002a41c:
        mov dword ptr [ogl_capabilities_10075d60 + 12], ebp
    loc_1002a422:
        push ecx
    loc_1002a423:
        call eax
    loc_1002a425:
        mov dword ptr [ogl_material_state_100dc330 + 16], ebp
    loc_1002a42b:
        mov eax, dword ptr [esi + 0ch]
    loc_1002a42e:
        mov byte ptr [esp + 010h], 00h
    loc_1002a433:
        test al, 04h
    loc_1002a435:
        je loc_1002a457
    loc_1002a437:
        mov eax, dword ptr [esi + 05ch]
    loc_1002a43a:
        mov edx, dword ptr [eax + 01ch]
    loc_1002a43d:
        mov eax, dword ptr [eax + 4*edx + 08h]
    loc_1002a441:
        mov dword ptr [eax + 08h], ebp
    loc_1002a444:
        mov eax, dword ptr [esi + 05ch]
    loc_1002a447:
        mov ecx, dword ptr [eax + 01ch]
    loc_1002a44a:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_1002a44e:
        mov dword ptr [edx + 0ch], 02h
    loc_1002a455:
        jmp loc_1002a483
    loc_1002a457:
        mov ecx, 02h
    loc_1002a45c:
        _emit 084h
        _emit 0c1h
    loc_1002a45e:
        mov eax, dword ptr [esi + 05ch]
    loc_1002a461:
        mov edx, dword ptr [eax + 01ch]
    loc_1002a464:
        mov eax, dword ptr [eax + 4*edx + 08h]
    loc_1002a468:
        je loc_1002a46f
    loc_1002a46a:
        mov dword ptr [eax + 08h], ebx
    loc_1002a46d:
        jmp loc_1002a476
    loc_1002a46f:
        mov dword ptr [eax + 08h], ecx
    loc_1002a472:
        mov byte ptr [esp + 010h], bl
    loc_1002a476:
        mov eax, dword ptr [esi + 05ch]
    loc_1002a479:
        mov edx, dword ptr [eax + 01ch]
    loc_1002a47c:
        mov eax, dword ptr [eax + 4*edx + 08h]
    loc_1002a480:
        mov dword ptr [eax + 010h], ecx
    loc_1002a483:
        cmp dword ptr [ogl_material_state_100dc330 + 12], ebx
    loc_1002a489:
        je loc_1002a498
    loc_1002a48b:
        push ebx
    loc_1002a48c:
        call dword ptr [glDepthMask]
    loc_1002a492:
        mov dword ptr [ogl_material_state_100dc330 + 12], ebx
    loc_1002a498:
        mov eax, dword ptr [ogl_material_state_100dc330 + 20]
    loc_1002a49d:
        mov edi, 0203h
    loc_1002a4a2:
        cmp eax, edi
    loc_1002a4a4:
        je loc_1002a4b3
    loc_1002a4a6:
        push edi
    loc_1002a4a7:
        call dword ptr [glDepthFunc]
    loc_1002a4ad:
        mov dword ptr [ogl_material_state_100dc330 + 20], edi
    loc_1002a4b3:
        mov ecx, dword ptr [esi + 05ch]
    loc_1002a4b6:
        add ecx, 0c0h
    loc_1002a4bc:
        push ecx
    loc_1002a4bd:
        call dword ptr [glColor3fv]
    loc_1002a4c3:
        mov edx, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002a4c9:
        cmp dword ptr [4*edx + ogl_material_state_100dc330 + 28], ebx
    loc_1002a4d0:
        je loc_1002a4e9
    loc_1002a4d2:
        push 0de1h
    loc_1002a4d7:
        call dword ptr [glEnable]
    loc_1002a4dd:
        mov eax, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002a4e2:
        mov dword ptr [4*eax + ogl_material_state_100dc330 + 28], ebx
    loc_1002a4e9:
        mov eax, dword ptr [ogl_material_state_100dc330 + 8]
    loc_1002a4ee:
        mov edi, dword ptr [glDisable]
    loc_1002a4f4:
        cmp eax, ebp
    loc_1002a4f6:
        je loc_1002a505
    loc_1002a4f8:
        push 0bc0h
    loc_1002a4fd:
        call edi
    loc_1002a4ff:
        mov dword ptr [ogl_material_state_100dc330 + 8], ebp
    loc_1002a505:
        fld dword ptr [ogl_material_state_100dc330 + 24]
    loc_1002a50b:
        fcomp dword ptr [ogl_material_alpha_100667bc]
    loc_1002a511:
        fnstsw ax
    loc_1002a513:
        test ah, 044h
    loc_1002a516:
        jnp loc_1002a532
    loc_1002a518:
        push 03b810204h
    loc_1002a51d:
        push 0206h
    loc_1002a522:
        call dword ptr [glAlphaFunc]
    loc_1002a528:
        mov dword ptr [ogl_material_state_100dc330 + 24], 03b810204h
    loc_1002a532:
        cmp dword ptr [ogl_material_state_100dc330 + 4], ebp
    loc_1002a538:
        je loc_1002a547
    loc_1002a53a:
        push 0be2h
    loc_1002a53f:
        call edi
    loc_1002a541:
        mov dword ptr [ogl_material_state_100dc330 + 4], ebp
    loc_1002a547:
        mov ecx, dword ptr [esp + 010h]
    loc_1002a54b:
        push ecx
    loc_1002a54c:
        push 010h
    loc_1002a54e:
        push 04h
    loc_1002a550:
        mov ecx, esi
    loc_1002a552:
        call finish_ogl_material_10029840
    loc_1002a557:
        pop edi
    loc_1002a558:
        pop ebp
    loc_1002a559:
        pop esi
    loc_1002a55a:
        pop ebx
    loc_1002a55b:
        pop ecx
    loc_1002a55c:
        _emit 0c3h
    loc_1002a55d:
        pop esi
    loc_1002a55e:
        xor eax, eax
    loc_1002a560:
        pop ebx
    loc_1002a561:
        pop ecx
    loc_1002a562:
        _emit 0c3h
    }
}
// rend_ogl.dll 1002A570, 372 bytes; native public and callback packets.
__declspec(naked) std::uint32_t __fastcall build_ogl_alpha_pass_1002a570(void*, void*) {
    __asm {
    loc_1002a570:
        sub esp, 010h
    loc_1002a573:
        push ebx
    loc_1002a574:
        push esi
    loc_1002a575:
        mov esi, ecx
    loc_1002a577:
        call begin_ogl_material_list_100296e0
    loc_1002a57c:
        mov ebx, 01h
    loc_1002a581:
        cmp eax, ebx
    loc_1002a583:
        jne loc_1002a6dc
    loc_1002a589:
        mov eax, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002a58e:
        push ebp
    loc_1002a58f:
        xor ebp, ebp
    loc_1002a591:
        push edi
    loc_1002a592:
        cmp eax, ebp
    loc_1002a594:
        je loc_1002a5bd
    loc_1002a596:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 25]
    loc_1002a59b:
        cmp eax, ebx
    loc_1002a59d:
        jle loc_1002a5b7
    loc_1002a59f:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 43]
    loc_1002a5a4:
        cmp eax, ebp
    loc_1002a5a6:
        je loc_1002a5b7
    loc_1002a5a8:
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 39]
    loc_1002a5ae:
        mov dword ptr [ogl_capabilities_10075d60 + 12], ebp
    loc_1002a5b4:
        push ecx
    loc_1002a5b5:
        call eax
    loc_1002a5b7:
        mov dword ptr [ogl_material_state_100dc330 + 16], ebp
    loc_1002a5bd:
        mov eax, dword ptr [esi + 05ch]
    loc_1002a5c0:
        mov edx, dword ptr [eax + 01ch]
    loc_1002a5c3:
        mov eax, dword ptr [eax + 4*edx + 08h]
    loc_1002a5c7:
        mov dword ptr [eax + 08h], ebp
    loc_1002a5ca:
        mov eax, dword ptr [esi + 05ch]
    loc_1002a5cd:
        mov ecx, dword ptr [eax + 01ch]
    loc_1002a5d0:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_1002a5d4:
        mov eax, dword ptr [ogl_material_state_100dc330 + 12]
    loc_1002a5d9:
        cmp eax, ebp
    loc_1002a5db:
        mov dword ptr [edx + 0ch], ebx
    loc_1002a5de:
        je loc_1002a5ed
    loc_1002a5e0:
        push ebp
    loc_1002a5e1:
        call dword ptr [glDepthMask]
    loc_1002a5e7:
        mov dword ptr [ogl_material_state_100dc330 + 12], ebp
    loc_1002a5ed:
        mov eax, dword ptr [ogl_material_state_100dc330 + 20]
    loc_1002a5f2:
        mov edi, 0202h
    loc_1002a5f7:
        cmp eax, edi
    loc_1002a5f9:
        je loc_1002a608
    loc_1002a5fb:
        push edi
    loc_1002a5fc:
        call dword ptr [glDepthFunc]
    loc_1002a602:
        mov dword ptr [ogl_material_state_100dc330 + 20], edi
    loc_1002a608:
        lea eax, [esp + 010h]
    loc_1002a60c:
        mov dword ptr [esp + 010h], 03f800000h
    loc_1002a614:
        push eax
    loc_1002a615:
        push 0b66h
    loc_1002a61a:
        mov dword ptr [esp + 01ch], 03f800000h
    loc_1002a622:
        mov dword ptr [esp + 020h], 03f800000h
    loc_1002a62a:
        mov dword ptr [esp + 024h], 03f800000h
    loc_1002a632:
        call dword ptr [glFogfv]
    loc_1002a638:
        mov ecx, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002a63e:
        mov edi, dword ptr [glEnable]
    loc_1002a644:
        cmp dword ptr [4*ecx + ogl_material_state_100dc330 + 28], ebx
    loc_1002a64b:
        je loc_1002a661
    loc_1002a64d:
        push 0de1h
    loc_1002a652:
        call edi
    loc_1002a654:
        mov edx, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002a65a:
        mov dword ptr [4*edx + ogl_material_state_100dc330 + 28], ebx
    loc_1002a661:
        cmp dword ptr [ogl_material_state_100dc330 + 8], ebp
    loc_1002a667:
        je loc_1002a67a
    loc_1002a669:
        push 0bc0h
    loc_1002a66e:
        call dword ptr [glDisable]
    loc_1002a674:
        mov dword ptr [ogl_material_state_100dc330 + 8], ebp
    loc_1002a67a:
        fld dword ptr [ogl_material_state_100dc330 + 24]
    loc_1002a680:
        fcomp dword ptr [ogl_material_alpha_100667bc]
    loc_1002a686:
        fnstsw ax
    loc_1002a688:
        test ah, 044h
    loc_1002a68b:
        jnp loc_1002a6a7
    loc_1002a68d:
        push 03b810204h
    loc_1002a692:
        push 0206h
    loc_1002a697:
        call dword ptr [glAlphaFunc]
    loc_1002a69d:
        mov dword ptr [ogl_material_state_100dc330 + 24], 03b810204h
    loc_1002a6a7:
        cmp dword ptr [ogl_material_state_100dc330 + 4], ebx
    loc_1002a6ad:
        je loc_1002a6bc
    loc_1002a6af:
        push 0be2h
    loc_1002a6b4:
        call edi
    loc_1002a6b6:
        mov dword ptr [ogl_material_state_100dc330 + 4], ebx
    loc_1002a6bc:
        push ebp
    loc_1002a6bd:
        push 0306h
    loc_1002a6c2:
        call dword ptr [glBlendFunc]
    loc_1002a6c8:
        push ebp
    loc_1002a6c9:
        push 02h
    loc_1002a6cb:
        push 04h
    loc_1002a6cd:
        mov ecx, esi
    loc_1002a6cf:
        call finish_ogl_material_10029840
    loc_1002a6d4:
        pop edi
    loc_1002a6d5:
        pop ebp
    loc_1002a6d6:
        pop esi
    loc_1002a6d7:
        pop ebx
    loc_1002a6d8:
        add esp, 010h
    loc_1002a6db:
        _emit 0c3h
    loc_1002a6dc:
        pop esi
    loc_1002a6dd:
        xor eax, eax
    loc_1002a6df:
        pop ebx
    loc_1002a6e0:
        add esp, 010h
    loc_1002a6e3:
        _emit 0c3h
    }
}
// rend_ogl.dll 1002A6F0, 494 bytes; native public and callback packets.
__declspec(naked) std::uint32_t __fastcall build_ogl_detail_pass_1002a6f0(void*, void*) {
    __asm {
    loc_1002a6f0:
        push edi
    loc_1002a6f1:
        mov edi, ecx
    loc_1002a6f3:
        call begin_ogl_material_list_100296e0
    loc_1002a6f8:
        cmp eax, 01h
    loc_1002a6fb:
        jne loc_1002a8da
    loc_1002a701:
        mov eax, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002a706:
        push ebx
    loc_1002a707:
        push ebp
    loc_1002a708:
        xor ebp, ebp
    loc_1002a70a:
        cmp eax, ebp
    loc_1002a70c:
        push esi
    loc_1002a70d:
        je loc_1002a737
    loc_1002a70f:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 25]
    loc_1002a714:
        cmp eax, 01h
    loc_1002a717:
        jle loc_1002a731
    loc_1002a719:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 43]
    loc_1002a71e:
        cmp eax, ebp
    loc_1002a720:
        je loc_1002a731
    loc_1002a722:
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 39]
    loc_1002a728:
        mov dword ptr [ogl_capabilities_10075d60 + 12], ebp
    loc_1002a72e:
        push ecx
    loc_1002a72f:
        call eax
    loc_1002a731:
        mov dword ptr [ogl_material_state_100dc330 + 16], ebp
    loc_1002a737:
        cmp dword ptr [ogl_material_state_100dc330 + 12], ebp
    loc_1002a73d:
        je loc_1002a74c
    loc_1002a73f:
        push ebp
    loc_1002a740:
        call dword ptr [glDepthMask]
    loc_1002a746:
        mov dword ptr [ogl_material_state_100dc330 + 12], ebp
    loc_1002a74c:
        mov edx, dword ptr [edi + 05ch]
    loc_1002a74f:
        xor eax, eax
    loc_1002a751:
        cmp dword ptr [edx + 0ech], ebp
    loc_1002a757:
        setne al
    loc_1002a75a:
        add eax, 0202h
    loc_1002a75f:
        mov esi, eax
    loc_1002a761:
        mov eax, dword ptr [ogl_material_state_100dc330 + 20]
    loc_1002a766:
        cmp esi, eax
    loc_1002a768:
        je loc_1002a777
    loc_1002a76a:
        push esi
    loc_1002a76b:
        call dword ptr [glDepthFunc]
    loc_1002a771:
        mov dword ptr [ogl_material_state_100dc330 + 20], esi
    loc_1002a777:
        mov eax, dword ptr [edi + 05ch]
    loc_1002a77a:
        push 03f800000h
    loc_1002a77f:
        push 03f800000h
    loc_1002a784:
        push 03f800000h
    loc_1002a789:
        mov ecx, dword ptr [eax + 01ch]
    loc_1002a78c:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_1002a790:
        mov dword ptr [edx + 08h], 02h
    loc_1002a797:
        call dword ptr [glColor3f]
    loc_1002a79d:
        push offset ogl_material_black_fog_10071a80
    loc_1002a7a2:
        push 0b66h
    loc_1002a7a7:
        call dword ptr [glFogfv]
    loc_1002a7ad:
        mov eax, dword ptr [edi + 05ch]
    loc_1002a7b0:
        mov esi, dword ptr [glMaterialfv]
    loc_1002a7b6:
        add eax, 0d0h
    loc_1002a7bb:
        push eax
    loc_1002a7bc:
        push 01202h
    loc_1002a7c1:
        push 0404h
    loc_1002a7c6:
        call esi
    loc_1002a7c8:
        mov ecx, dword ptr [edi + 05ch]
    loc_1002a7cb:
        mov edx, dword ptr [ecx + 0e4h]
    loc_1002a7d1:
        push edx
    loc_1002a7d2:
        push 01601h
    loc_1002a7d7:
        push 0404h
    loc_1002a7dc:
        call dword ptr [glMaterialf]
    loc_1002a7e2:
        push offset ogl_material_black_color_10066664
    loc_1002a7e7:
        push 01200h
    loc_1002a7ec:
        push 0404h
    loc_1002a7f1:
        call esi
    loc_1002a7f3:
        push offset ogl_material_black_color_10066664
    loc_1002a7f8:
        push 01201h
    loc_1002a7fd:
        push 0404h
    loc_1002a802:
        call esi
    loc_1002a804:
        mov eax, dword ptr [ogl_material_state_100dc330 + 8]
    loc_1002a809:
        mov ebx, dword ptr [glDisable]
    loc_1002a80f:
        cmp eax, ebp
    loc_1002a811:
        je loc_1002a820
    loc_1002a813:
        push 0bc0h
    loc_1002a818:
        call ebx
    loc_1002a81a:
        mov dword ptr [ogl_material_state_100dc330 + 8], ebp
    loc_1002a820:
        fld dword ptr [ogl_material_state_100dc330 + 24]
    loc_1002a826:
        fcomp dword ptr [ogl_material_alpha_100667bc]
    loc_1002a82c:
        fnstsw ax
    loc_1002a82e:
        test ah, 044h
    loc_1002a831:
        jnp loc_1002a84d
    loc_1002a833:
        push 03b810204h
    loc_1002a838:
        push 0206h
    loc_1002a83d:
        call dword ptr [glAlphaFunc]
    loc_1002a843:
        mov dword ptr [ogl_material_state_100dc330 + 24], 03b810204h
    loc_1002a84d:
        mov eax, dword ptr [ogl_material_state_100dc330 + 4]
    loc_1002a852:
        mov esi, dword ptr [glEnable]
    loc_1002a858:
        cmp eax, 01h
    loc_1002a85b:
        je loc_1002a86e
    loc_1002a85d:
        push 0be2h
    loc_1002a862:
        call esi
    loc_1002a864:
        mov dword ptr [ogl_material_state_100dc330 + 4], 01h
    loc_1002a86e:
        push 01h
    loc_1002a870:
        push 01h
    loc_1002a872:
        call dword ptr [glBlendFunc]
    loc_1002a878:
        cmp dword ptr [edi + 04ch], ebp
    loc_1002a87b:
        je loc_1002a8a6
    loc_1002a87d:
        mov eax, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002a882:
        mov ebx, 01h
    loc_1002a887:
        cmp dword ptr [4*eax + ogl_material_state_100dc330 + 28], ebx
    loc_1002a88e:
        je loc_1002a8c8
    loc_1002a890:
        push 0de1h
    loc_1002a895:
        call esi
    loc_1002a897:
        mov ecx, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002a89d:
        mov dword ptr [4*ecx + ogl_material_state_100dc330 + 28], ebx
    loc_1002a8a4:
        jmp loc_1002a8c8
    loc_1002a8a6:
        mov edx, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002a8ac:
        cmp dword ptr [4*edx + ogl_material_state_100dc330 + 28], ebp
    loc_1002a8b3:
        je loc_1002a8c8
    loc_1002a8b5:
        push 0de1h
    loc_1002a8ba:
        call ebx
    loc_1002a8bc:
        mov eax, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002a8c1:
        mov dword ptr [4*eax + ogl_material_state_100dc330 + 28], ebp
    loc_1002a8c8:
        push 01h
    loc_1002a8ca:
        push 08h
    loc_1002a8cc:
        push 05h
    loc_1002a8ce:
        mov ecx, edi
    loc_1002a8d0:
        call finish_ogl_material_10029840
    loc_1002a8d5:
        pop esi
    loc_1002a8d6:
        pop ebp
    loc_1002a8d7:
        pop ebx
    loc_1002a8d8:
        pop edi
    loc_1002a8d9:
        _emit 0c3h
    loc_1002a8da:
        xor eax, eax
    loc_1002a8dc:
        pop edi
    loc_1002a8dd:
        _emit 0c3h
    }
}
// rend_ogl.dll 1002AC50, 384 bytes; native public and callback packets.
__declspec(naked) std::uint32_t __fastcall build_ogl_masked_detail_pass_1002ac50(void*, void*) {
    __asm {
    loc_1002ac50:
        push ecx
    loc_1002ac51:
        push ebp
    loc_1002ac52:
        push esi
    loc_1002ac53:
        mov esi, ecx
    loc_1002ac55:
        call begin_ogl_material_list_100296e0
    loc_1002ac5a:
        mov ebp, 01h
    loc_1002ac5f:
        cmp eax, ebp
    loc_1002ac61:
        jne loc_1002adca
    loc_1002ac67:
        mov eax, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002ac6c:
        push ebx
    loc_1002ac6d:
        xor ebx, ebx
    loc_1002ac6f:
        push edi
    loc_1002ac70:
        cmp eax, ebx
    loc_1002ac72:
        je loc_1002ac9b
    loc_1002ac74:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 25]
    loc_1002ac79:
        cmp eax, ebp
    loc_1002ac7b:
        jle loc_1002ac95
    loc_1002ac7d:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 43]
    loc_1002ac82:
        cmp eax, ebx
    loc_1002ac84:
        je loc_1002ac95
    loc_1002ac86:
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 39]
    loc_1002ac8c:
        mov dword ptr [ogl_capabilities_10075d60 + 12], ebx
    loc_1002ac92:
        push ecx
    loc_1002ac93:
        call eax
    loc_1002ac95:
        mov dword ptr [ogl_material_state_100dc330 + 16], ebx
    loc_1002ac9b:
        push offset ogl_material_black_fog_10071a80
    loc_1002aca0:
        push 0b66h
    loc_1002aca5:
        call dword ptr [glFogfv]
    loc_1002acab:
        mov eax, dword ptr [esi + 05ch]
    loc_1002acae:
        mov edx, dword ptr [eax + 01ch]
    loc_1002acb1:
        mov eax, dword ptr [eax + 4*edx + 08h]
    loc_1002acb5:
        mov dword ptr [eax + 08h], ebx
    loc_1002acb8:
        mov eax, dword ptr [esi + 05ch]
    loc_1002acbb:
        mov ecx, dword ptr [eax + 01ch]
    loc_1002acbe:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_1002acc2:
        mov dword ptr [edx + 0ch], 02h
    loc_1002acc9:
        mov eax, dword ptr [ogl_material_state_100dc330 + 12]
    loc_1002acce:
        cmp eax, ebx
    loc_1002acd0:
        je loc_1002acdf
    loc_1002acd2:
        push ebx
    loc_1002acd3:
        call dword ptr [glDepthMask]
    loc_1002acd9:
        mov dword ptr [ogl_material_state_100dc330 + 12], ebx
    loc_1002acdf:
        mov eax, dword ptr [esi + 05ch]
    loc_1002ace2:
        xor ecx, ecx
    loc_1002ace4:
        mov edi, dword ptr [eax + 0ech]
    loc_1002acea:
        mov eax, dword ptr [ogl_material_state_100dc330 + 20]
    loc_1002acef:
        cmp edi, ebx
    loc_1002acf1:
        setne cl
    loc_1002acf4:
        add ecx, 0202h
    loc_1002acfa:
        mov edi, ecx
    loc_1002acfc:
        cmp edi, eax
    loc_1002acfe:
        je loc_1002ad0d
    loc_1002ad00:
        push edi
    loc_1002ad01:
        call dword ptr [glDepthFunc]
    loc_1002ad07:
        mov dword ptr [ogl_material_state_100dc330 + 20], edi
    loc_1002ad0d:
        cmp dword ptr [ogl_material_state_100dc330 + 8], ebx
    loc_1002ad13:
        je loc_1002ad26
    loc_1002ad15:
        push 0bc0h
    loc_1002ad1a:
        call dword ptr [glDisable]
    loc_1002ad20:
        mov dword ptr [ogl_material_state_100dc330 + 8], ebx
    loc_1002ad26:
        fld dword ptr [ogl_material_state_100dc330 + 24]
    loc_1002ad2c:
        fcomp dword ptr [ogl_material_alpha_100667bc]
    loc_1002ad32:
        fnstsw ax
    loc_1002ad34:
        test ah, 044h
    loc_1002ad37:
        jnp loc_1002ad53
    loc_1002ad39:
        push 03b810204h
    loc_1002ad3e:
        push 0206h
    loc_1002ad43:
        call dword ptr [glAlphaFunc]
    loc_1002ad49:
        mov dword ptr [ogl_material_state_100dc330 + 24], 03b810204h
    loc_1002ad53:
        mov edx, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002ad59:
        mov edi, dword ptr [glEnable]
    loc_1002ad5f:
        cmp dword ptr [4*edx + ogl_material_state_100dc330 + 28], ebp
    loc_1002ad66:
        je loc_1002ad7b
    loc_1002ad68:
        push 0de1h
    loc_1002ad6d:
        call edi
    loc_1002ad6f:
        mov eax, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002ad74:
        mov dword ptr [4*eax + ogl_material_state_100dc330 + 28], ebp
    loc_1002ad7b:
        cmp dword ptr [ogl_material_state_100dc330 + 4], ebp
    loc_1002ad81:
        je loc_1002ad90
    loc_1002ad83:
        push 0be2h
    loc_1002ad88:
        call edi
    loc_1002ad8a:
        mov dword ptr [ogl_material_state_100dc330 + 4], ebp
    loc_1002ad90:
        push ebp
    loc_1002ad91:
        push ebp
    loc_1002ad92:
        call dword ptr [glBlendFunc]
    loc_1002ad98:
        mov ecx, dword ptr [esi + 05ch]
    loc_1002ad9b:
        fld dword ptr [ecx + 0e4h]
    loc_1002ada1:
        fmul dword ptr [ogl_material_pass_scale_10066800]
    loc_1002ada7:
        fstp dword ptr [esp + 010h]
    loc_1002adab:
        mov eax, dword ptr [esp + 010h]
    loc_1002adaf:
        push eax
    loc_1002adb0:
        push eax
    loc_1002adb1:
        push eax
    loc_1002adb2:
        call dword ptr [glColor3f]
    loc_1002adb8:
        push ebp
    loc_1002adb9:
        push 04h
    loc_1002adbb:
        push 06h
    loc_1002adbd:
        mov ecx, esi
    loc_1002adbf:
        call finish_ogl_material_10029840
    loc_1002adc4:
        pop edi
    loc_1002adc5:
        pop ebx
    loc_1002adc6:
        pop esi
    loc_1002adc7:
        pop ebp
    loc_1002adc8:
        pop ecx
    loc_1002adc9:
        _emit 0c3h
    loc_1002adca:
        pop esi
    loc_1002adcb:
        xor eax, eax
    loc_1002adcd:
        pop ebp
    loc_1002adce:
        pop ecx
    loc_1002adcf:
        _emit 0c3h
    }
}
// rend_ogl.dll 1002ADD0, 647 bytes; native public and callback packets.
__declspec(naked) std::uint32_t __fastcall build_ogl_multi_texture_pass_1002add0(void*, void*) {
    __asm {
    loc_1002add0:
        push ecx
    loc_1002add1:
        push ebx
    loc_1002add2:
        push esi
    loc_1002add3:
        mov esi, ecx
    loc_1002add5:
        call begin_ogl_material_list_100296e0
    loc_1002adda:
        mov ebx, 01h
    loc_1002addf:
        cmp eax, ebx
    loc_1002ade1:
        jne loc_1002b051
    loc_1002ade7:
        mov eax, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002adec:
        push ebp
    loc_1002aded:
        xor ebp, ebp
    loc_1002adef:
        cmp eax, ebp
    loc_1002adf1:
        je loc_1002ae0c
    loc_1002adf3:
        cmp dword ptr [ogl_capabilities_10075d60 + 25], ebx
    loc_1002adf9:
        jle loc_1002ae06
    loc_1002adfb:
        push ebp
    loc_1002adfc:
        mov ecx, offset ogl_capabilities_10075d60
    loc_1002ae01:
        call select_ogl_material_unit_1002ddf0
    loc_1002ae06:
        mov dword ptr [ogl_material_state_100dc330 + 16], ebp
    loc_1002ae0c:
        mov eax, dword ptr [esi + 05ch]
    loc_1002ae0f:
        push edi
    loc_1002ae10:
        mov ecx, dword ptr [eax + 0ech]
    loc_1002ae16:
        mov eax, dword ptr [ogl_material_state_100dc330 + 4]
    loc_1002ae1b:
        cmp ecx, ebp
    loc_1002ae1d:
        jne loc_1002ae7e
    loc_1002ae1f:
        mov edi, dword ptr [glDisable]
    loc_1002ae25:
        cmp eax, ebp
    loc_1002ae27:
        je loc_1002ae36
    loc_1002ae29:
        push 0be2h
    loc_1002ae2e:
        call edi
    loc_1002ae30:
        mov dword ptr [ogl_material_state_100dc330 + 4], ebp
    loc_1002ae36:
        cmp dword ptr [ogl_material_state_100dc330 + 8], ebp
    loc_1002ae3c:
        je loc_1002ae4b
    loc_1002ae3e:
        push 0bc0h
    loc_1002ae43:
        call edi
    loc_1002ae45:
        mov dword ptr [ogl_material_state_100dc330 + 8], ebp
    loc_1002ae4b:
        fld dword ptr [ogl_material_state_100dc330 + 24]
    loc_1002ae51:
        fcomp dword ptr [ogl_material_alpha_100667bc]
    loc_1002ae57:
        fnstsw ax
    loc_1002ae59:
        test ah, 044h
    loc_1002ae5c:
        jnp loc_1002aee9
    loc_1002ae62:
        push 03b810204h
    loc_1002ae67:
        push 0206h
    loc_1002ae6c:
        call dword ptr [glAlphaFunc]
    loc_1002ae72:
        mov dword ptr [ogl_material_state_100dc330 + 24], 03b810204h
    loc_1002ae7c:
        jmp loc_1002aee9
    loc_1002ae7e:
        cmp eax, ebx
    loc_1002ae80:
        je loc_1002ae93
    loc_1002ae82:
        push 0be2h
    loc_1002ae87:
        call dword ptr [glEnable]
    loc_1002ae8d:
        mov dword ptr [ogl_material_state_100dc330 + 4], ebx
    loc_1002ae93:
        cmp dword ptr [ogl_material_state_100dc330 + 8], ebx
    loc_1002ae99:
        je loc_1002aeac
    loc_1002ae9b:
        push 0bc0h
    loc_1002aea0:
        call dword ptr [glEnable]
    loc_1002aea6:
        mov dword ptr [ogl_material_state_100dc330 + 8], ebx
    loc_1002aeac:
        fld dword ptr [ogl_material_state_100dc330 + 24]
    loc_1002aeb2:
        fcomp dword ptr [ogl_material_alpha_threshold_100667fc]
    loc_1002aeb8:
        fnstsw ax
    loc_1002aeba:
        test ah, 044h
    loc_1002aebd:
        jnp loc_1002aed9
    loc_1002aebf:
        push 03f53a74fh
    loc_1002aec4:
        push 0206h
    loc_1002aec9:
        call dword ptr [glAlphaFunc]
    loc_1002aecf:
        mov dword ptr [ogl_material_state_100dc330 + 24], 03f53a74fh
    loc_1002aed9:
        push 0303h
    loc_1002aede:
        push 0302h
    loc_1002aee3:
        call dword ptr [glBlendFunc]
    loc_1002aee9:
        mov eax, dword ptr [esi + 0ch]
    loc_1002aeec:
        mov byte ptr [esp + 010h], 00h
    loc_1002aef1:
        test al, 04h
    loc_1002aef3:
        je loc_1002af11
    loc_1002aef5:
        mov eax, dword ptr [esi + 05ch]
    loc_1002aef8:
        mov ecx, dword ptr [eax + 01ch]
    loc_1002aefb:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_1002aeff:
        mov dword ptr [edx + 08h], ebp
    loc_1002af02:
        mov eax, dword ptr [esi + 05ch]
    loc_1002af05:
        mov ecx, dword ptr [eax + 01ch]
    loc_1002af08:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_1002af0c:
        mov dword ptr [edx + 0ch], ebx
    loc_1002af0f:
        jmp loc_1002af61
    loc_1002af11:
        push 03f800000h
    loc_1002af16:
        push 03f800000h
    loc_1002af1b:
        test al, 02h
    loc_1002af1d:
        push 03f800000h
    loc_1002af22:
        je loc_1002af39
    loc_1002af24:
        call dword ptr [glColor3f]
    loc_1002af2a:
        mov eax, dword ptr [esi + 05ch]
    loc_1002af2d:
        mov ecx, dword ptr [eax + 01ch]
    loc_1002af30:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_1002af34:
        mov dword ptr [edx + 08h], ebx
    loc_1002af37:
        jmp loc_1002af54
    loc_1002af39:
        call dword ptr [glColor3f]
    loc_1002af3f:
        mov eax, dword ptr [esi + 05ch]
    loc_1002af42:
        mov byte ptr [esp + 010h], bl
    loc_1002af46:
        mov ecx, dword ptr [eax + 01ch]
    loc_1002af49:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_1002af4d:
        mov dword ptr [edx + 08h], 02h
    loc_1002af54:
        mov eax, dword ptr [esi + 05ch]
    loc_1002af57:
        mov ecx, dword ptr [eax + 01ch]
    loc_1002af5a:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_1002af5e:
        mov dword ptr [edx + 010h], ebx
    loc_1002af61:
        cmp dword ptr [ogl_material_state_100dc330 + 12], ebx
    loc_1002af67:
        je loc_1002af76
    loc_1002af69:
        push ebx
    loc_1002af6a:
        call dword ptr [glDepthMask]
    loc_1002af70:
        mov dword ptr [ogl_material_state_100dc330 + 12], ebx
    loc_1002af76:
        mov eax, dword ptr [ogl_material_state_100dc330 + 20]
    loc_1002af7b:
        mov edi, 0203h
    loc_1002af80:
        cmp eax, edi
    loc_1002af82:
        je loc_1002af91
    loc_1002af84:
        push edi
    loc_1002af85:
        call dword ptr [glDepthFunc]
    loc_1002af8b:
        mov dword ptr [ogl_material_state_100dc330 + 20], edi
    loc_1002af91:
        mov eax, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002af96:
        pop edi
    loc_1002af97:
        cmp eax, ebx
    loc_1002af99:
        je loc_1002afc3
    loc_1002af9b:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 25]
    loc_1002afa0:
        cmp eax, ebx
    loc_1002afa2:
        jle loc_1002afbd
    loc_1002afa4:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 43]
    loc_1002afa9:
        cmp eax, ebp
    loc_1002afab:
        je loc_1002afbd
    loc_1002afad:
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 39]
    loc_1002afb3:
        mov dword ptr [ogl_capabilities_10075d60 + 12], ebx
    loc_1002afb9:
        inc ecx
    loc_1002afba:
        push ecx
    loc_1002afbb:
        call eax
    loc_1002afbd:
        mov dword ptr [ogl_material_state_100dc330 + 16], ebx
    loc_1002afc3:
        push 02100h
    loc_1002afc8:
        push 02200h
    loc_1002afcd:
        push 02300h
    loc_1002afd2:
        call dword ptr [glTexEnvi]
    loc_1002afd8:
        mov edx, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002afde:
        cmp dword ptr [4*edx + ogl_material_state_100dc330 + 28], ebx
    loc_1002afe5:
        je loc_1002affe
    loc_1002afe7:
        push 0de1h
    loc_1002afec:
        call dword ptr [glEnable]
    loc_1002aff2:
        mov eax, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002aff7:
        mov dword ptr [4*eax + ogl_material_state_100dc330 + 28], ebx
    loc_1002affe:
        cmp dword ptr [ogl_material_state_100dc330 + 16], ebp
    loc_1002b004:
        je loc_1002b02d
    loc_1002b006:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 25]
    loc_1002b00b:
        cmp eax, ebx
    loc_1002b00d:
        jle loc_1002b027
    loc_1002b00f:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 43]
    loc_1002b014:
        cmp eax, ebp
    loc_1002b016:
        je loc_1002b027
    loc_1002b018:
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 39]
    loc_1002b01e:
        mov dword ptr [ogl_capabilities_10075d60 + 12], ebp
    loc_1002b024:
        push ecx
    loc_1002b025:
        call eax
    loc_1002b027:
        mov dword ptr [ogl_material_state_100dc330 + 16], ebp
    loc_1002b02d:
        push ebx
    loc_1002b02e:
        mov ecx, offset ogl_material_state_100dc330
    loc_1002b033:
        call set_ogl_material_texture_1002de20
    loc_1002b038:
        mov edx, dword ptr [esp + 0ch]
    loc_1002b03c:
        push ebx
    loc_1002b03d:
        push ebp
    loc_1002b03e:
        push edx
    loc_1002b03f:
        push 010h
    loc_1002b041:
        push 04h
    loc_1002b043:
        push 02h
    loc_1002b045:
        mov ecx, esi
    loc_1002b047:
        call finish_ogl_effect_material_10029980
    loc_1002b04c:
        pop ebp
    loc_1002b04d:
        pop esi
    loc_1002b04e:
        pop ebx
    loc_1002b04f:
        pop ecx
    loc_1002b050:
        _emit 0c3h
    loc_1002b051:
        pop esi
    loc_1002b052:
        xor eax, eax
    loc_1002b054:
        pop ebx
    loc_1002b055:
        pop ecx
    loc_1002b056:
        _emit 0c3h
    }
}
// rend_ogl.dll 1002B060, 494 bytes; native public and callback packets.
__declspec(naked) std::uint32_t __fastcall build_ogl_multi_detail_pass_1002b060(void*, void*) {
    __asm {
    loc_1002b060:
        push ebx
    loc_1002b061:
        push edi
    loc_1002b062:
        mov ebx, ecx
    loc_1002b064:
        call begin_ogl_material_list_100296e0
    loc_1002b069:
        mov edi, 01h
    loc_1002b06e:
        cmp eax, edi
    loc_1002b070:
        jne loc_1002b249
    loc_1002b076:
        mov eax, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002b07b:
        push ebp
    loc_1002b07c:
        xor ebp, ebp
    loc_1002b07e:
        push esi
    loc_1002b07f:
        cmp eax, ebp
    loc_1002b081:
        je loc_1002b0aa
    loc_1002b083:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 25]
    loc_1002b088:
        cmp eax, edi
    loc_1002b08a:
        jle loc_1002b0a4
    loc_1002b08c:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 43]
    loc_1002b091:
        cmp eax, ebp
    loc_1002b093:
        je loc_1002b0a4
    loc_1002b095:
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 39]
    loc_1002b09b:
        mov dword ptr [ogl_capabilities_10075d60 + 12], ebp
    loc_1002b0a1:
        push ecx
    loc_1002b0a2:
        call eax
    loc_1002b0a4:
        mov dword ptr [ogl_material_state_100dc330 + 16], ebp
    loc_1002b0aa:
        cmp dword ptr [ogl_material_state_100dc330 + 12], ebp
    loc_1002b0b0:
        je loc_1002b0bf
    loc_1002b0b2:
        push ebp
    loc_1002b0b3:
        call dword ptr [glDepthMask]
    loc_1002b0b9:
        mov dword ptr [ogl_material_state_100dc330 + 12], ebp
    loc_1002b0bf:
        mov edx, dword ptr [ebx + 05ch]
    loc_1002b0c2:
        xor eax, eax
    loc_1002b0c4:
        cmp dword ptr [edx + 0ech], ebp
    loc_1002b0ca:
        setne al
    loc_1002b0cd:
        add eax, 0202h
    loc_1002b0d2:
        mov esi, eax
    loc_1002b0d4:
        mov eax, dword ptr [ogl_material_state_100dc330 + 20]
    loc_1002b0d9:
        cmp esi, eax
    loc_1002b0db:
        je loc_1002b0ea
    loc_1002b0dd:
        push esi
    loc_1002b0de:
        call dword ptr [glDepthFunc]
    loc_1002b0e4:
        mov dword ptr [ogl_material_state_100dc330 + 20], esi
    loc_1002b0ea:
        push offset ogl_material_black_fog_10071a80
    loc_1002b0ef:
        push 0b66h
    loc_1002b0f4:
        call dword ptr [glFogfv]
    loc_1002b0fa:
        mov eax, dword ptr [ebx + 05ch]
    loc_1002b0fd:
        mov ecx, dword ptr [eax + 01ch]
    loc_1002b100:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_1002b104:
        mov dword ptr [edx + 08h], ebp
    loc_1002b107:
        mov eax, dword ptr [ebx + 05ch]
    loc_1002b10a:
        mov ecx, dword ptr [eax + 01ch]
    loc_1002b10d:
        mov edx, dword ptr [eax + 4*ecx + 08h]
    loc_1002b111:
        mov dword ptr [edx + 0ch], edi
    loc_1002b114:
        mov eax, dword ptr [ogl_material_state_100dc330 + 8]
    loc_1002b119:
        cmp eax, ebp
    loc_1002b11b:
        je loc_1002b12e
    loc_1002b11d:
        push 0bc0h
    loc_1002b122:
        call dword ptr [glDisable]
    loc_1002b128:
        mov dword ptr [ogl_material_state_100dc330 + 8], ebp
    loc_1002b12e:
        fld dword ptr [ogl_material_state_100dc330 + 24]
    loc_1002b134:
        fcomp dword ptr [ogl_material_alpha_100667bc]
    loc_1002b13a:
        fnstsw ax
    loc_1002b13c:
        test ah, 044h
    loc_1002b13f:
        jnp loc_1002b15b
    loc_1002b141:
        push 03b810204h
    loc_1002b146:
        push 0206h
    loc_1002b14b:
        call dword ptr [glAlphaFunc]
    loc_1002b151:
        mov dword ptr [ogl_material_state_100dc330 + 24], 03b810204h
    loc_1002b15b:
        mov eax, dword ptr [ogl_material_state_100dc330 + 4]
    loc_1002b160:
        mov esi, dword ptr [glEnable]
    loc_1002b166:
        cmp eax, edi
    loc_1002b168:
        je loc_1002b177
    loc_1002b16a:
        push 0be2h
    loc_1002b16f:
        call esi
    loc_1002b171:
        mov dword ptr [ogl_material_state_100dc330 + 4], edi
    loc_1002b177:
        push edi
    loc_1002b178:
        push edi
    loc_1002b179:
        call dword ptr [glBlendFunc]
    loc_1002b17f:
        cmp dword ptr [ogl_material_state_100dc330 + 16], edi
    loc_1002b185:
        je loc_1002b1af
    loc_1002b187:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 25]
    loc_1002b18c:
        cmp eax, edi
    loc_1002b18e:
        jle loc_1002b1a9
    loc_1002b190:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 43]
    loc_1002b195:
        cmp eax, ebp
    loc_1002b197:
        je loc_1002b1a9
    loc_1002b199:
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 39]
    loc_1002b19f:
        mov dword ptr [ogl_capabilities_10075d60 + 12], edi
    loc_1002b1a5:
        inc ecx
    loc_1002b1a6:
        push ecx
    loc_1002b1a7:
        call eax
    loc_1002b1a9:
        mov dword ptr [ogl_material_state_100dc330 + 16], edi
    loc_1002b1af:
        push 02100h
    loc_1002b1b4:
        push 02200h
    loc_1002b1b9:
        push 02300h
    loc_1002b1be:
        call dword ptr [glTexEnvi]
    loc_1002b1c4:
        mov eax, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002b1c9:
        cmp dword ptr [4*eax + ogl_material_state_100dc330 + 28], edi
    loc_1002b1d0:
        je loc_1002b1eb
    loc_1002b1d2:
        push 0de1h
    loc_1002b1d7:
        call esi
    loc_1002b1d9:
        mov edx, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002b1df:
        mov dword ptr [4*edx + ogl_material_state_100dc330 + 28], edi
    loc_1002b1e6:
        mov eax, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002b1eb:
        cmp eax, ebp
    loc_1002b1ed:
        je loc_1002b217
    loc_1002b1ef:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 25]
    loc_1002b1f4:
        cmp eax, edi
    loc_1002b1f6:
        jle loc_1002b210
    loc_1002b1f8:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 43]
    loc_1002b1fd:
        cmp eax, ebp
    loc_1002b1ff:
        je loc_1002b210
    loc_1002b201:
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 39]
    loc_1002b207:
        mov dword ptr [ogl_capabilities_10075d60 + 12], ebp
    loc_1002b20d:
        push ecx
    loc_1002b20e:
        call eax
    loc_1002b210:
        xor eax, eax
    loc_1002b212:
        mov dword ptr [ogl_material_state_100dc330 + 16], eax
    loc_1002b217:
        cmp dword ptr [4*eax + ogl_material_state_100dc330 + 28], edi
    loc_1002b21e:
        je loc_1002b234
    loc_1002b220:
        push 0de1h
    loc_1002b225:
        call esi
    loc_1002b227:
        mov edx, dword ptr [ogl_material_state_100dc330 + 16]
    loc_1002b22d:
        mov dword ptr [4*edx + ogl_material_state_100dc330 + 28], edi
    loc_1002b234:
        push edi
    loc_1002b235:
        push ebp
    loc_1002b236:
        push edi
    loc_1002b237:
        push 04h
    loc_1002b239:
        push 06h
    loc_1002b23b:
        push 05h
    loc_1002b23d:
        mov ecx, ebx
    loc_1002b23f:
        call finish_ogl_effect_material_10029980
    loc_1002b244:
        pop esi
    loc_1002b245:
        pop ebp
    loc_1002b246:
        pop edi
    loc_1002b247:
        pop ebx
    loc_1002b248:
        _emit 0c3h
    loc_1002b249:
        pop edi
    loc_1002b24a:
        xor eax, eax
    loc_1002b24c:
        pop ebx
    loc_1002b24d:
        _emit 0c3h
    }
}
}
