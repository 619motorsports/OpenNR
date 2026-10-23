#include "ogl_material_draw.h"
#include <Windows.h>
#include <GL/gl.h>
namespace nr::graphics {
// 10046180..10046388. Preserve native x87 and callback homes.
__declspec(naked) void __cdecl flush_ogl_material_queue_10046180(std::uint32_t) {
    __asm {
        mov al, byte ptr [ogl_material_draw_view_10072400]
        sub esp, 08h
        push edi
        xor edi, edi
        test al, al
        mov dword ptr [ogl_material_draw_view_1017a748], edi
        je loc_100461b6
        mov eax, dword ptr [ogl_renderer_interface_10079e64]
        mov cl, byte ptr [eax + 049h]
        test cl, cl
        je loc_100461b6
        mov cl, byte ptr [eax + 048h]
        test cl, cl
        je loc_100461b6
        mov eax, dword ptr [ogl_capabilities_10075d60 + 07fh]
        mov byte ptr [esp + 07h], 01h
        cmp eax, edi
        jne loc_100461bb
    loc_100461b6:
        mov byte ptr [esp + 07h], 00h
    loc_100461bb:
        mov eax, dword ptr [ogl_capabilities_10075d60 + 019h]
        push ebp
        mov ebp, dword ptr [ogl_capabilities_10075d60 + 02bh]
        cmp eax, 01h
        push esi
        jle loc_100461e5
        cmp ebp, edi
        je loc_100461e5
        mov eax, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], edi
        push eax
        call ebp
        mov ebp, dword ptr [ogl_capabilities_10075d60 + 02bh]
    loc_100461e5:
        mov esi, dword ptr [ogl_material_draw_view_1017a754]
        mov byte ptr [esp + 0eh], 00h
        cmp esi, edi
        je loc_10046358
        mov edi, dword ptr [esp + 018h]
        push ebx
        lea ecx, [8*edi]
        sub ecx, edi
        shl ecx, 02h
        mov dword ptr [esp + 014h], ecx
        jmp loc_10046217
    loc_1004620f:
        mov ecx, dword ptr [esp + 014h]
        mov edi, dword ptr [esp + 01ch]
    loc_10046217:
        mov edx, dword ptr [esi + 038h]
        mov eax, dword ptr [edx]
        mov edx, dword ptr [eax + 05ch]
        mov ebx, dword ptr [edx + ecx + 028h]
        lea ecx, [edx + ecx + 024h]
        mov dl, byte ptr [esp + 013h]
        cmp ebx, 02h
        sete bl
        test dl, dl
        je loc_100462e1
        test bl, bl
        je loc_100462cb
        mov ecx, dword ptr [ecx + 010h]
        xor edi, edi
        cmp dword ptr [eax + 4*ecx + 038h], edi
        je loc_1004632f
        mov al, byte ptr [esp + 012h]
        test al, al
        jne loc_1004627f
        push offset ogl_material_draw_view_10172cd0
        push offset ogl_material_draw_view_101726d0
        push offset ogl_material_draw_view_10179e48
        push offset ogl_material_draw_view_1016fac0
        call begin_ogl_material_multitexture_1004a470
        mov ebp, dword ptr [ogl_capabilities_10075d60 + 02bh]
        add esp, 010h
        mov byte ptr [esp + 012h], 01h
    loc_1004627f:
        cmp dword ptr [ogl_capabilities_10075d60 + 07fh], 06h
        jne loc_100462ae
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 019h]
        mov eax, dword ptr [ogl_capabilities_10075d60 + 03fh]
        cmp ecx, 01h
        jle loc_100462e3
        cmp ebp, edi
        je loc_100462e3
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], eax
        add edx, eax
        push edx
        call ebp
        jmp loc_100462e3
    loc_100462ae:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], 01h
        jle loc_100462e3
        cmp ebp, edi
        je loc_100462e3
        mov eax, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], edi
        push eax
        call ebp
        jmp loc_100462e3
    loc_100462cb:
        mov al, byte ptr [esp + 012h]
        test al, al
        je loc_100462e1
        push edi
        mov byte ptr [esp + 016h], 00h
        call end_ogl_material_multitexture_1004a7a0
        add esp, 04h
    loc_100462e1:
        xor edi, edi
    loc_100462e3:
        mov ecx, dword ptr [esi + 08ch]
        mov edx, dword ptr [4*ecx + ogl_material_draw_view_1016d9d0]
        push edx
        push 0de1h
        call glBindTexture
        test bl, bl
        je loc_10046318
        mov al, byte ptr [esp + 013h]
        test al, al
        je loc_10046329
        mov eax, dword ptr [esp + 01ch]
        mov ecx, dword ptr [esi + 038h]
        push eax
        push ecx
        call submit_ogl_effect_material_chain_10048a00
        jmp loc_10046326
    loc_10046318:
        mov edx, dword ptr [esp + 01ch]
        mov eax, dword ptr [esi + 038h]
        push edx
        push eax
        call submit_ogl_material_chain_10046390
    loc_10046326:
        add esp, 08h
    loc_10046329:
        mov ebp, dword ptr [ogl_capabilities_10075d60 + 02bh]
    loc_1004632f:
        mov dword ptr [esi + 03ch], edi
        mov dword ptr [esi + 038h], edi
        mov esi, dword ptr [esi + 040h]
        cmp esi, edi
        jne loc_1004620f
        mov al, byte ptr [esp + 012h]
        pop ebx
        test al, al
        je loc_10046356
        mov ecx, dword ptr [esp + 018h]
        push ecx
        call end_ogl_material_multitexture_1004a7a0
        add esp, 04h
    loc_10046356:
        xor edi, edi
    loc_10046358:
        mov eax, dword ptr [ogl_material_draw_view_1017a74c]
        pop esi
        cmp eax, edi
        mov dword ptr [ogl_material_draw_view_1017a754], edi
        pop ebp
        je loc_10046383
        mov edx, dword ptr [esp + 010h]
        push edx
        push eax
        call submit_ogl_material_chain_10046390
        add esp, 08h
        mov dword ptr [ogl_material_draw_view_1017a74c], edi
        mov dword ptr [ogl_material_draw_view_1017a750], edi
    loc_10046383:
        pop edi
        add esp, 08h
        ret
    }
}
// 1004A3F0..1004A46F. No public local homes escape this setup entry.
void __cdecl reset_ogl_material_arrays_1004a3f0() {
    glDisableClientState(0x8076);
    auto volatile enable_client = glEnableClientState;
    enable_client(0x8074);
    enable_client(0x8075);
    glVertexPointer(4, GL_FLOAT, 16, ogl_material_draw_view_1016fac0);
    glNormalPointer(GL_FLOAT, 12, ogl_material_draw_view_101738e0);
    if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
        auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2f);
        if (select) select(ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27));
    }
    enable_client(0x8078);
    glTexCoordPointer(2, GL_FLOAT, 8, ogl_material_draw_view_10179e48);
}
}
