#include "ogl_material_draw.h"
#include <Windows.h>
#include <GL/gl.h>
#include <intrin.h>
#include <cstring>
namespace nr::graphics {
// 10046390..10046971. Preserve native x87 and callback homes.
__declspec(naked) void __cdecl submit_ogl_material_chain_10046390(void*, std::uint32_t) {
    __asm {
        sub esp, 024h
        push ebx
        mov ebx, dword ptr [esp + 02ch]
        test ebx, ebx
        je loc_1004696c
        mov eax, dword ptr [esp + 030h]
        push ebp
        push esi
        push edi
        lea esi, [8*eax]
        sub esi, eax
        shl esi, 02h
        mov dword ptr [esp + 030h], esi
    loc_100463b7:
        mov eax, dword ptr [ebx + 04h]
        mov ecx, dword ptr [ebx + 010h]
        mov dword ptr [esp + 018h], eax
        xor eax, eax
        mov ax, word ptr [ebx + 0dh]
        inc ecx
        imul eax, ecx
        mov edx, dword ptr [ebx + 014h]
        mov ebp, dword ptr [ebx + 08h]
        mov dword ptr [esp + 014h], ecx
        lea ecx, [eax + 2*eax]
        mov al, byte ptr [ebx + 0ch]
        test al, al
        lea edi, [edx + 8*ecx]
        jne loc_100463f0
        mov al, byte ptr [ogl_material_draw_view_10072414]
        mov byte ptr [esp + 013h], 00h
        test al, al
        jne loc_100463f5
    loc_100463f0:
        mov byte ptr [esp + 013h], 01h
    loc_100463f5:
        mov ecx, dword ptr [ebx]
        mov dword ptr [esp + 028h], ecx
        mov edx, dword ptr [ecx + 05ch]
        cmp dword ptr [edx + esi + 024h], 02h
        lea eax, [edx + esi + 024h]
        mov dword ptr [esp + 020h], eax
        jne loc_1004641a
        mov al, byte ptr [ogl_configuration_10079ed0 + 029h]
        test al, al
        je loc_1004695a
    loc_1004641a:
        mov eax, dword ptr [ogl_material_draw_view_10071aa0]
        mov esi, dword ptr [ogl_configuration_masks_1016d960 + 08h]
        cmp esi, dword ptr [edx + 4*eax + 08h]
        je loc_10046474
        xor esi, esi
        test eax, eax
        jl loc_10046467
        mov dword ptr [esp + 01ch], 08h
    loc_10046439:
        mov ecx, dword ptr [ecx + 05ch]
        mov edx, dword ptr [esp + 01ch]
        cmp esi, eax
        mov ecx, dword ptr [edx + ecx]
        setne al
        mov edx, dword ptr [ecx]
        push eax
        call dword ptr [edx + 0ch]
        mov edx, dword ptr [esp + 01ch]
        mov eax, dword ptr [ogl_material_draw_view_10071aa0]
        mov ecx, dword ptr [esp + 028h]
        inc esi
        add edx, 04h
        cmp esi, eax
        mov dword ptr [esp + 01ch], edx
        jle loc_10046439
    loc_10046467:
        mov ecx, dword ptr [ecx + 05ch]
        mov edx, dword ptr [ecx + 4*eax + 08h]
        mov dword ptr [ogl_configuration_masks_1016d960 + 08h], edx
    loc_10046474:
        mov eax, dword ptr [esp + 014h]
        cmp eax, 02h
        mov eax, dword ptr [ogl_material_draw_view_1017a748]
        jne loc_1004668e
        cmp ebp, eax
        je loc_100464a6
        mov eax, dword ptr [ebp]
        push offset ogl_material_draw_view_10179e48 + 680h
        push offset ogl_material_draw_view_1016fac0 + 200h
        mov ecx, ebp
        mov dword ptr [ogl_material_draw_view_10072408], 020h
        call dword ptr [eax + 08h]
    loc_100464a6:
        mov al, byte ptr [esp + 013h]
        test al, al
        je loc_100464b9
        mov ecx, dword ptr [ogl_material_draw_view_10072408]
        lea esi, [ecx - 01h]
        jmp loc_100464c2
    loc_100464b9:
        mov edx, dword ptr [ogl_material_draw_view_10072408]
        lea esi, [edx + 01h]
    loc_100464c2:
        mov ecx, dword ptr [esp + 018h]
        lea eax, [4*esi + ogl_material_draw_view_10179e48 + 600h]
        push eax
        mov eax, esi
        mov edx, dword ptr [ecx]
        shl eax, 04h
        add eax, offset ogl_material_draw_view_1016fac0
        push eax
        call dword ptr [edx + 08h]
        mov eax, dword ptr [esp + 03ch]
        test eax, eax
        jne loc_10046507
        mov al, byte ptr [ebx + 0fh]
        test al, al
        je loc_10046507
        mov edx, dword ptr [ebp]
        push 01h
        push edi
        mov ecx, ebp
        call dword ptr [edx + 01ch]
        mov ecx, dword ptr [esp + 018h]
        lea edx, [edi + 018h]
        push 01h
        push edx
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 020h]
    loc_10046507:
        mov ecx, dword ptr [ogl_material_draw_view_10072408]
        mov edx, dword ptr [edi]
        lea eax, [ecx + 2*ecx]
        shl eax, 02h
        mov dword ptr [eax + ogl_material_draw_view_101738e0], edx
        mov edx, dword ptr [edi + 04h]
        mov dword ptr [eax + ogl_material_draw_view_101738e0 + 4], edx
        mov edx, dword ptr [edi + 08h]
        mov dword ptr [eax + ogl_material_draw_view_101738e0 + 8], edx
        mov edx, dword ptr [edi + 0ch]
        mov dword ptr [eax + ogl_material_draw_view_101738e0 + 18h], edx
        mov edx, dword ptr [edi + 010h]
        mov dword ptr [eax + ogl_material_draw_view_101738e0 + 1Ch], edx
        mov edx, dword ptr [edi + 014h]
        mov dword ptr [eax + ogl_material_draw_view_101738e0 + 20h], edx
        mov edx, dword ptr [edi + 018h]
        lea eax, [esi + 2*esi]
        shl eax, 02h
        mov dword ptr [eax + ogl_material_draw_view_101738e0], edx
        mov edx, dword ptr [edi + 01ch]
        mov dword ptr [eax + ogl_material_draw_view_101738e0 + 4], edx
        mov edx, dword ptr [edi + 020h]
        mov dword ptr [eax + ogl_material_draw_view_101738e0 + 8], edx
        mov edx, dword ptr [edi + 024h]
        mov dword ptr [eax + ogl_material_draw_view_101738e0 + 18h], edx
        mov edx, dword ptr [edi + 028h]
        mov dword ptr [eax + ogl_material_draw_view_101738e0 + 1Ch], edx
        mov edx, dword ptr [edi + 02ch]
        mov dword ptr [eax + ogl_material_draw_view_101738e0 + 20h], edx
        mov eax, dword ptr [esp + 020h]
        mov edx, dword ptr [eax + 04h]
        test edx, edx
        jle loc_100468cb
        mov edx, dword ptr [eax + 0ch]
        mov edi, dword ptr [esp + 018h]
        mov eax, edx
        add edx, 07h
        shl eax, 05h
        shl edx, 05h
        fld dword ptr [eax + ebp + 0c4h]
        fld dword ptr [eax + ebp + 0c8h]
        fld dword ptr [eax + ebp + 0cch]
        fstp dword ptr [esp + 01ch]
        fld dword ptr [eax + ebp + 0d0h]
        fstp dword ptr [esp + 038h]
        fld st(0)
        fmul dword ptr [4*ecx + ogl_material_draw_view_10179e48 + 600h]
        fadd st(0), st(2)
        fstp dword ptr [8*ecx + ogl_material_draw_view_10179e48]
        fld dword ptr [esp + 038h]
        fmul dword ptr [4*ecx + ogl_material_draw_view_10179e48 + 600h]
        fadd dword ptr [esp + 01ch]
        fstp dword ptr [8*ecx + ogl_material_draw_view_10179e48 + 4h]
        fmul dword ptr [4*ecx + ogl_material_draw_view_10179e48 + 608h]
        fadd st(0), st(1)
        fstp dword ptr [8*ecx + ogl_material_draw_view_10179e48 + 10h]
        fstp st(0)
        fld dword ptr [esp + 038h]
        fmul dword ptr [4*ecx + ogl_material_draw_view_10179e48 + 608h]
        fadd dword ptr [esp + 01ch]
        fstp dword ptr [8*ecx + ogl_material_draw_view_10179e48 + 14h]
        fld dword ptr [eax + edi + 0d4h]
        fld dword ptr [eax + edi + 0d8h]
        fld dword ptr [eax + edi + 0dch]
        fstp dword ptr [esp + 01ch]
        fld dword ptr [edx + edi]
        fstp dword ptr [esp + 038h]
        fld st(0)
        fmul dword ptr [4*esi + ogl_material_draw_view_10179e48 + 600h]
        fadd st(0), st(2)
        fstp dword ptr [8*esi + ogl_material_draw_view_10179e48]
        fld dword ptr [esp + 038h]
        fmul dword ptr [4*esi + ogl_material_draw_view_10179e48 + 600h]
        fadd dword ptr [esp + 01ch]
        fstp dword ptr [8*esi + ogl_material_draw_view_10179e48 + 4h]
        fmul dword ptr [4*esi + ogl_material_draw_view_10179e48 + 608h]
        fadd st(0), st(1)
        fstp dword ptr [8*esi + ogl_material_draw_view_10179e48 + 10h]
        fstp st(0)
        fld dword ptr [esp + 038h]
        fmul dword ptr [4*esi + ogl_material_draw_view_10179e48 + 608h]
        fadd dword ptr [esp + 01ch]
        fstp dword ptr [8*esi + ogl_material_draw_view_10179e48 + 14h]
        jmp loc_100468cb
    loc_1004668e:
        cmp ebp, eax
        je loc_100466b5
        mov ecx, dword ptr [ebx + 018h]
        mov edx, dword ptr [ebx + 010h]
        mov eax, dword ptr [ebp]
        push offset ogl_material_draw_view_10179e48 + 680h
        push offset ogl_material_draw_view_1016fac0 + 200h
        push ecx
        push edx
        mov ecx, ebp
        mov dword ptr [ogl_material_draw_view_10072408], 020h
        call dword ptr [eax]
    loc_100466b5:
        mov al, byte ptr [esp + 013h]
        test al, al
        je loc_100466c7
        mov eax, dword ptr [ogl_material_draw_view_10072408]
        lea esi, [eax - 01h]
        jmp loc_100466d0
    loc_100466c7:
        mov ecx, dword ptr [ogl_material_draw_view_10072408]
        lea esi, [ecx + 01h]
    loc_100466d0:
        mov eax, dword ptr [esp + 03ch]
        test eax, eax
        jne loc_10046733
        mov al, byte ptr [ebx + 0fh]
        test al, al
        je loc_10046733
        mov eax, dword ptr [ebx + 010h]
        mov edx, dword ptr [ebp]
        push eax
        push edi
        mov ecx, ebp
        call dword ptr [edx + 01ch]
        mov eax, dword ptr [esp + 014h]
        mov edx, dword ptr [esp + 018h]
        mov edx, dword ptr [edx]
        lea ecx, [eax + 2*eax]
        lea eax, [edi + 4*ecx]
        mov ecx, dword ptr [ebx + 010h]
        push ecx
        mov ecx, dword ptr [esp + 01ch]
        push eax
        mov dword ptr [esp + 030h], eax
        call dword ptr [edx + 020h]
        mov eax, dword ptr [ebx + 018h]
        mov ecx, dword ptr [ebx + 010h]
        mov edx, dword ptr [ebp]
        push edi
        push eax
        push ecx
        mov ecx, ebp
        call dword ptr [edx + 0ch]
        mov eax, dword ptr [esp + 028h]
        mov ecx, dword ptr [esp + 018h]
        push eax
        mov eax, dword ptr [ebx + 018h]
        mov edx, dword ptr [ecx]
        push eax
        mov eax, dword ptr [ebx + 010h]
        push eax
        call dword ptr [edx + 010h]
    loc_10046733:
        mov ecx, dword ptr [esp + 014h]
        test ecx, ecx
        jle loc_100467a3
        lea ecx, [ecx + 2*ecx]
        lea edx, [esi + 2*esi]
        mov ebx, dword ptr [esp + 014h]
        lea eax, [edi + 08h]
        lea ecx, [edi + 4*ecx + 08h]
        lea edi, [4*edx + ogl_material_draw_view_101738e0 + 8]
        mov edx, dword ptr [ogl_material_draw_view_10072408]
        mov dword ptr [esp + 028h], ebx
        lea edx, [edx + 2*edx]
        lea edx, [4*edx + ogl_material_draw_view_101738e0 + 8]
    loc_10046767:
        mov ebx, dword ptr [eax - 08h]
        add eax, 0ch
        mov dword ptr [edx - 08h], ebx
        mov ebx, dword ptr [eax - 010h]
        mov dword ptr [edx - 04h], ebx
        mov ebx, dword ptr [eax - 0ch]
        mov dword ptr [edx], ebx
        mov ebx, dword ptr [ecx - 08h]
        mov dword ptr [edi - 08h], ebx
        mov ebx, dword ptr [ecx - 04h]
        mov dword ptr [edi - 04h], ebx
        mov ebx, dword ptr [ecx]
        mov dword ptr [edi], ebx
        mov ebx, dword ptr [esp + 028h]
        add ecx, 0ch
        add edx, 018h
        add edi, 018h
        dec ebx
        mov dword ptr [esp + 028h], ebx
        jne loc_10046767
        mov ebx, dword ptr [esp + 038h]
    loc_100467a3:
        lea eax, [4*esi + ogl_material_draw_view_10179e48 + 600h]
        mov edi, dword ptr [esp + 018h]
        mov ecx, dword ptr [ebx + 018h]
        push eax
        mov edx, dword ptr [edi]
        mov eax, esi
        shl eax, 04h
        add eax, offset ogl_material_draw_view_1016fac0
        push eax
        mov eax, dword ptr [ebx + 010h]
        push ecx
        push eax
        mov ecx, edi
        call dword ptr [edx]
        mov dword ptr [esp + 014h], eax
        mov eax, dword ptr [esp + 020h]
        mov ecx, dword ptr [eax + 04h]
        test ecx, ecx
        mov ecx, dword ptr [ogl_material_draw_view_10072408]
        jle loc_100468cb
        mov edx, dword ptr [eax + 0ch]
        mov eax, edx
        mov dword ptr [esp + 02ch], edx
        shl eax, 05h
        fld dword ptr [eax + ebp + 0c4h]
        fstp dword ptr [esp + 01ch]
        fld dword ptr [eax + ebp + 0c8h]
        fstp dword ptr [esp + 038h]
        fld dword ptr [eax + ebp + 0cch]
        fstp dword ptr [esp + 028h]
        fld dword ptr [eax + ebp + 0d0h]
        mov ebp, dword ptr [esp + 014h]
        fstp dword ptr [esp + 024h]
        test ebp, ebp
        jle loc_1004685f
        mov edi, dword ptr [esp + 014h]
        lea ebp, [8*ecx + ogl_material_draw_view_10179e48 + 4h]
        lea edx, [4*ecx + ogl_material_draw_view_10179e48 + 600h]
    loc_10046833:
        fld dword ptr [esp + 038h]
        fmul dword ptr [edx]
        add edx, 08h
        add ebp, 010h
        dec edi
        fadd dword ptr [esp + 01ch]
        fstp dword ptr [ebp - 014h]
        fld dword ptr [esp + 024h]
        fmul dword ptr [edx - 08h]
        fadd dword ptr [esp + 028h]
        fstp dword ptr [ebp - 010h]
        jne loc_10046833
        mov edx, dword ptr [esp + 02ch]
        mov edi, dword ptr [esp + 018h]
    loc_1004685f:
        fld dword ptr [eax + edi + 0d4h]
        add edx, 07h
        fstp dword ptr [esp + 01ch]
        fld dword ptr [eax + edi + 0d8h]
        shl edx, 05h
        fstp dword ptr [esp + 038h]
        fld dword ptr [eax + edi + 0dch]
        mov eax, dword ptr [esp + 014h]
        fstp dword ptr [esp + 028h]
        fld dword ptr [edx + edi]
        test eax, eax
        fstp dword ptr [esp + 024h]
        jle loc_100468cb
        mov edi, dword ptr [esp + 014h]
        lea edx, [8*esi + ogl_material_draw_view_10179e48 + 4h]
        lea eax, [4*esi + ogl_material_draw_view_10179e48 + 600h]
    loc_100468a7:
        fld dword ptr [esp + 038h]
        fmul dword ptr [eax]
        add eax, 08h
        add edx, 010h
        dec edi
        fadd dword ptr [esp + 01ch]
        fstp dword ptr [edx - 014h]
        fld dword ptr [esp + 024h]
        fmul dword ptr [eax - 08h]
        fadd dword ptr [esp + 028h]
        fstp dword ptr [edx - 010h]
        jne loc_100468a7
    loc_100468cb:
        mov edx, dword ptr [esp + 014h]
        mov al, byte ptr [esp + 013h]
        test al, al
        lea ebp, [edx + edx]
        mov edi, esi
        jne loc_100468de
        mov edi, ecx
    loc_100468de:
        mov eax, dword ptr [ebx + 030h]
        test eax, eax
        je loc_100468fd
        mov edx, dword ptr [esp + 020h]
        push 01h
        push edx
        push ecx
        push esi
        push eax
        call draw_ogl_material_polygon_100492c0
        mov ecx, dword ptr [ogl_material_draw_view_10072408]
        add esp, 014h
    loc_100468fd:
        mov eax, dword ptr [ebx + 034h]
        test eax, eax
        je loc_10046922
        mov edx, dword ptr [esp + 020h]
        push 00h
        push edx
        mov edx, dword ptr [esp + 01ch]
        lea ecx, [ecx + 2*edx - 02h]
        lea edx, [esi + 2*edx - 02h]
        push ecx
        push edx
        push eax
        call draw_ogl_material_polygon_100492c0
        add esp, 014h
    loc_10046922:
        cmp ebp, 02h
        jle loc_10046947
        push 05h
        call glBegin
        add ebp, edi
        cmp edi, ebp
        jge loc_10046941
    loc_10046935:
        push edi
        call glArrayElement
        inc edi
        cmp edi, ebp
        jl loc_10046935
    loc_10046941:
        call glEnd
    loc_10046947:
        mov eax, dword ptr [esp + 018h]
        mov dword ptr [ogl_material_draw_view_10072408], esi
        mov esi, dword ptr [esp + 030h]
        mov dword ptr [ogl_material_draw_view_1017a748], eax
    loc_1004695a:
        mov ebx, dword ptr [ebx + 01ch]
        test ebx, ebx
        mov dword ptr [esp + 038h], ebx
        jne loc_100463b7
        pop edi
        pop esi
        pop ebp
    loc_1004696c:
        pop ebx
        add esp, 024h
        ret
    }
}
// rend_ogl.dll 100492C0..10049424. Keep the original stamp and reverse-flag homes.
__declspec(noinline) void __cdecl draw_ogl_material_polygon_100492c0(void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    using Byte = std::uint8_t;
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word polygon = homes[0];
    const Word material = *reinterpret_cast<const volatile Word*>(polygon + 0x14u);
    const Word owner = *reinterpret_cast<const volatile Word*>(polygon + 0x10u);
    Word stamp = *reinterpret_cast<const volatile Word*>(owner + 0x84u);
    const Word previous = *reinterpret_cast<const volatile Word*>(material + 0x84u);
    homes[0] = stamp;
    if (stamp != previous) {
        Word count = *reinterpret_cast<const volatile Word*>(material + 0x14u);
        if (static_cast<std::int32_t>(count) > 0) {
            Word list = *reinterpret_cast<const volatile Word*>(material + 0x18u);
            do {
                const Word coefficients = *reinterpret_cast<const volatile Word*>(list);
                prepare_ogl_material_coefficients_10043200(reinterpret_cast<void*>(coefficients), nullptr,
                    reinterpret_cast<Word>(ogl_material_draw_view_1016fa80), 1);
                list += 4u;
            } while (--count != 0);
            stamp = homes[0];
        }
        *reinterpret_cast<volatile Word*>(material + 0x84u) = stamp;
    }
    const Word descriptor = homes[3];
    const Word textures = *reinterpret_cast<const volatile Word*>(descriptor + 4u);
    if (static_cast<std::int32_t>(textures) > 0) {
        const Word selector = *reinterpret_cast<const volatile Word*>(descriptor + 0xcu);
        Word coordinates = *reinterpret_cast<const volatile Word*>(polygon + 0x18u + 4u * selector);
        glBegin(6);
        const Byte reverse = *reinterpret_cast<const volatile Byte*>(homes + 4);
        if (reverse) {
            Word index = *reinterpret_cast<const volatile Word*>(polygon) - 1u;
            if (static_cast<std::int32_t>(index) >= 0) {
                Word normal_offset = index * 12u;
                coordinates += index * 8u;
                do {
                    glTexCoord2fv(reinterpret_cast<const GLfloat*>(coordinates));
                    const Word vertices = *reinterpret_cast<const volatile Word*>(polygon + 4u);
                    const Word vertex = *reinterpret_cast<const volatile Word*>(vertices + 4u * index);
                    glVertex4fv(reinterpret_cast<const GLfloat*>(vertex));
                    const Word normals = *reinterpret_cast<const volatile Word*>(polygon + 8u);
                    glNormal3fv(reinterpret_cast<const GLfloat*>(normals + normal_offset));
                    --index;
                    coordinates -= 8u;
                    normal_offset -= 12u;
                } while (static_cast<std::int32_t>(index) >= 0);
            }
        } else {
            Word count = *reinterpret_cast<const volatile Word*>(polygon);
            if (static_cast<std::int32_t>(count) > 0) {
                Word index = 0;
                Word normal_offset = 0;
                do {
                    glTexCoord2fv(reinterpret_cast<const GLfloat*>(coordinates));
                    const Word vertices = *reinterpret_cast<const volatile Word*>(polygon + 4u);
                    const Word vertex = *reinterpret_cast<const volatile Word*>(vertices + 4u * index);
                    glVertex4fv(reinterpret_cast<const GLfloat*>(vertex));
                    const Word normals = *reinterpret_cast<const volatile Word*>(polygon + 8u);
                    glNormal3fv(reinterpret_cast<const GLfloat*>(normals + normal_offset));
                    count = *reinterpret_cast<const volatile Word*>(polygon);
                    ++index;
                    normal_offset += 12u;
                    coordinates += 8u;
                } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
            }
        }
    } else {
        glBegin(6);
        const Byte reverse = *reinterpret_cast<const volatile Byte*>(homes + 4);
        if (reverse) {
            Word index = *reinterpret_cast<const volatile Word*>(polygon) - 1u;
            if (static_cast<std::int32_t>(index) >= 0) {
                auto volatile vertex_call = glVertex4fv;
                Word normal_offset = index * 12u;
                do {
                    const Word vertices = *reinterpret_cast<const volatile Word*>(polygon + 4u);
                    const Word vertex = *reinterpret_cast<const volatile Word*>(vertices + 4u * index);
                    vertex_call(reinterpret_cast<const GLfloat*>(vertex));
                    const Word normals = *reinterpret_cast<const volatile Word*>(polygon + 8u);
                    glNormal3fv(reinterpret_cast<const GLfloat*>(normals + normal_offset));
                    --index;
                    normal_offset -= 12u;
                } while (static_cast<std::int32_t>(index) >= 0);
            }
        } else {
            Word count = *reinterpret_cast<const volatile Word*>(polygon);
            if (static_cast<std::int32_t>(count) > 0) {
                auto volatile vertex_call = glVertex4fv;
                Word index = 0;
                Word normal_offset = 0;
                do {
                    const Word vertices = *reinterpret_cast<const volatile Word*>(polygon + 4u);
                    const Word vertex = *reinterpret_cast<const volatile Word*>(vertices + 4u * index);
                    vertex_call(reinterpret_cast<const GLfloat*>(vertex));
                    const Word normals = *reinterpret_cast<const volatile Word*>(polygon + 8u);
                    glNormal3fv(reinterpret_cast<const GLfloat*>(normals + normal_offset));
                    count = *reinterpret_cast<const volatile Word*>(polygon);
                    ++index;
                    normal_offset += 12u;
                } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
            }
        }
    }
    glEnd();
}
// rend_ogl.dll 10049430..10049819. Keep live homes and the two texture-unit epochs.
__declspec(noinline) void __cdecl draw_ogl_effect_material_polygon_10049430(void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    using Byte = std::uint8_t;
    using Unit = void (APIENTRY*)(Word);
    using Coordinate = void (APIENTRY*)(Word, const GLfloat*);
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word capabilities = reinterpret_cast<Word>(ogl_capabilities_10075d60);
    const Word initial_mode = *reinterpret_cast<const volatile Word*>(capabilities + 0x7fu);
    Word first_unit = 0;
    Word second_unit = 1;
    if (initial_mode == 6) {
        first_unit = *reinterpret_cast<const volatile Word*>(capabilities + 0x3fu);
        second_unit = *reinterpret_cast<const volatile Word*>(capabilities + 0x43u);
    }
    const Word polygon = homes[0];
    const Word material = *reinterpret_cast<const volatile Word*>(polygon + 0x14u);
    const Word owner = *reinterpret_cast<const volatile Word*>(polygon + 0x10u);
    Word stamp = *reinterpret_cast<const volatile Word*>(owner + 0x84u);
    const Word previous = *reinterpret_cast<const volatile Word*>(material + 0x84u);
    homes[0] = stamp;
    if (stamp != previous) {
        Word count = *reinterpret_cast<const volatile Word*>(material + 0x14u);
        if (static_cast<std::int32_t>(count) > 0) {
            Word list = *reinterpret_cast<const volatile Word*>(material + 0x18u);
            do {
                const Word coefficients = *reinterpret_cast<const volatile Word*>(list);
                prepare_ogl_material_coefficients_10043200(reinterpret_cast<void*>(coefficients), nullptr,
                    reinterpret_cast<Word>(ogl_material_draw_view_1016fa80), 1);
                list += 4u;
            } while (--count != 0);
            stamp = homes[0];
        }
        *reinterpret_cast<volatile Word*>(material + 0x84u) = stamp;
    }
    const Word descriptor = homes[3];
    const Word textures = *reinterpret_cast<const volatile Word*>(descriptor + 4u);
    if (static_cast<std::int32_t>(textures) > 0) {
        const Word first_selector = *reinterpret_cast<const volatile Word*>(descriptor + 0xcu);
        const Word second_selector = *reinterpret_cast<const volatile Word*>(descriptor + 0x10u);
        const Word mode = *reinterpret_cast<const volatile Word*>(capabilities + 0x7fu);
        const Word first = *reinterpret_cast<const volatile Word*>(polygon + 0x18u + first_selector * 4u);
        const Word second = *reinterpret_cast<const volatile Word*>(polygon + 0x18u + second_selector * 4u);
        homes[0] = first;
        if (mode == 6) {
            const Word units = *reinterpret_cast<const volatile Word*>(capabilities + 0x19u);
            const Word colors = *reinterpret_cast<const volatile Word*>(polygon + 0xcu);
            if (static_cast<std::int32_t>(units) > 1) {
                const Word client = *reinterpret_cast<const volatile Word*>(capabilities + 0x2fu);
                if (client) {
                    const Word base = *reinterpret_cast<const volatile Word*>(capabilities + 0x27u);
                    reinterpret_cast<Unit>(client)(base + first_unit);
                }
                if (static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(capabilities + 0x19u)) > 1) {
                    const Word select = *reinterpret_cast<const volatile Word*>(capabilities + 0x2bu);
                    if (select) {
                        const Word base = *reinterpret_cast<const volatile Word*>(capabilities + 0x27u);
                        *reinterpret_cast<volatile Word*>(capabilities + 0xcu) = first_unit;
                        reinterpret_cast<Unit>(select)(base + first_unit);
                    }
                }
            }
            if (colors) {
                Word count = *reinterpret_cast<const volatile Word*>(polygon);
                if (static_cast<std::int32_t>(count) > 0) {
                    Word output = colors + 0xcu;
                    do {
                        const Word alpha = homes[4];
                        *reinterpret_cast<volatile Word*>(output) = alpha;
                        output += 16u;
                    } while (--count != 0);
                }
                glColorPointer(4, GL_FLOAT, 16, reinterpret_cast<const void*>(colors));
            } else glDisableClientState(0x8076);
            glTexCoordPointer(2, GL_FLOAT, 8, reinterpret_cast<const void*>(first));
            if (static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(capabilities + 0x19u)) > 1) {
                const Word client = *reinterpret_cast<const volatile Word*>(capabilities + 0x2fu);
                if (client) {
                    const Word base = *reinterpret_cast<const volatile Word*>(capabilities + 0x27u);
                    reinterpret_cast<Unit>(client)(base + second_unit);
                }
                if (static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(capabilities + 0x19u)) > 1) {
                    const Word select = *reinterpret_cast<const volatile Word*>(capabilities + 0x2bu);
                    if (select) {
                        const Word base = *reinterpret_cast<const volatile Word*>(capabilities + 0x27u);
                        *reinterpret_cast<volatile Word*>(capabilities + 0xcu) = second_unit;
                        reinterpret_cast<Unit>(select)(base + second_unit);
                    }
                }
            }
            if (colors) glColorPointer(4, GL_FLOAT, 16, reinterpret_cast<const void*>(colors));
            else glDisableClientState(0x8076);
            glTexCoordPointer(2, GL_FLOAT, 8, reinterpret_cast<const void*>(second));
            const Word count = *reinterpret_cast<const volatile Word*>(polygon);
            const Word normals = *reinterpret_cast<const volatile Word*>(polygon + 8u);
            const Word vertices = *reinterpret_cast<const volatile Word*>(polygon + 4u);
            build_ogl_material_indexed_reflection_uv_10045fe0(reinterpret_cast<void*>(vertices),
                reinterpret_cast<void*>(normals), reinterpret_cast<void*>(second), count);
            glBegin(6);
            const Byte reverse = *reinterpret_cast<const volatile Byte*>(homes + 5);
            if (reverse) {
                Word index = *reinterpret_cast<const volatile Word*>(polygon) - 1u;
                if (static_cast<std::int32_t>(index) >= 0) {
                    auto volatile element = glArrayElement;
                    do { element(static_cast<GLint>(index)); } while (static_cast<std::int32_t>(--index) >= 0);
                }
            } else {
                Word last = *reinterpret_cast<const volatile Word*>(polygon);
                if (static_cast<std::int32_t>(last) > 0) {
                    auto volatile element = glArrayElement;
                    Word index = 0;
                    do {
                        element(static_cast<GLint>(index));
                        last = *reinterpret_cast<const volatile Word*>(polygon);
                    } while (static_cast<std::int32_t>(++index) < static_cast<std::int32_t>(last));
                }
            }
            glEnd();
            const Word fourth = homes[9];
            const Word third = homes[8];
            const Word next_second = homes[7];
            const Word next_first = homes[6];
            begin_ogl_material_multitexture_1004a470(reinterpret_cast<void*>(next_first),
                reinterpret_cast<void*>(next_second), reinterpret_cast<void*>(third), reinterpret_cast<void*>(fourth));
            return;
        }
        const Word alpha = homes[4];
        float color[4] = {1.0f, 1.0f, 1.0f};
        std::memcpy(color + 3, &alpha, sizeof(alpha));
        glBegin(6);
        const Byte reverse = *reinterpret_cast<const volatile Byte*>(homes + 5);
        const Word count = *reinterpret_cast<const volatile Word*>(polygon);
        const Word vertices = *reinterpret_cast<const volatile Word*>(polygon + 4u);
        const Word normals = *reinterpret_cast<const volatile Word*>(polygon + 8u);
        build_ogl_material_indexed_reflection_uv_10045fe0(reinterpret_cast<void*>(vertices),
            reinterpret_cast<void*>(normals), reinterpret_cast<void*>(second), count);
        if (reverse) {
            Word index = *reinterpret_cast<const volatile Word*>(polygon) - 1u;
            if (static_cast<std::int32_t>(index) >= 0) {
                Word difference = homes[0] - second;
                Word coordinates = second + index * 8u;
                auto volatile color_call = glColor4fv;
                homes[5] = difference;
                for (;;) {
                    if (static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(capabilities + 0x19u)) > 1) {
                        Word entry = *reinterpret_cast<const volatile Word*>(capabilities + 0x33u);
                        if (entry) {
                            reinterpret_cast<Coordinate>(entry)(first_unit, reinterpret_cast<const GLfloat*>(coordinates + difference));
                            entry = *reinterpret_cast<const volatile Word*>(capabilities + 0x33u);
                        }
                        if (static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(capabilities + 0x19u)) > 1 && entry)
                            reinterpret_cast<Coordinate>(entry)(second_unit, reinterpret_cast<const GLfloat*>(coordinates));
                    }
                    color_call(color);
                    const Word pointers = *reinterpret_cast<const volatile Word*>(polygon + 4u);
                    const Word vertex = *reinterpret_cast<const volatile Word*>(pointers + index * 4u);
                    glVertex4fv(reinterpret_cast<const GLfloat*>(vertex));
                    --index;
                    coordinates -= 8u;
                    if (static_cast<std::int32_t>(index) < 0) break;
                    difference = homes[5];
                }
            }
        } else {
            Word last = *reinterpret_cast<const volatile Word*>(polygon);
            if (static_cast<std::int32_t>(last) > 0) {
                Word difference = homes[0] - second;
                Word coordinates = second;
                auto volatile color_call = glColor4fv;
                homes[5] = difference;
                Word index = 0;
                for (;;) {
                    if (static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(capabilities + 0x19u)) > 1) {
                        Word entry = *reinterpret_cast<const volatile Word*>(capabilities + 0x33u);
                        if (entry) {
                            reinterpret_cast<Coordinate>(entry)(first_unit, reinterpret_cast<const GLfloat*>(coordinates + difference));
                            entry = *reinterpret_cast<const volatile Word*>(capabilities + 0x33u);
                        }
                        if (static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(capabilities + 0x19u)) > 1 && entry)
                            reinterpret_cast<Coordinate>(entry)(second_unit, reinterpret_cast<const GLfloat*>(coordinates));
                    }
                    color_call(color);
                    const Word pointers = *reinterpret_cast<const volatile Word*>(polygon + 4u);
                    const Word vertex = *reinterpret_cast<const volatile Word*>(pointers + index * 4u);
                    glVertex4fv(reinterpret_cast<const GLfloat*>(vertex));
                    last = *reinterpret_cast<const volatile Word*>(polygon);
                    ++index;
                    coordinates += 8u;
                    if (static_cast<std::int32_t>(index) >= static_cast<std::int32_t>(last)) break;
                    difference = homes[5];
                }
            }
        }
    } else {
        glBegin(6);
        const Byte reverse = *reinterpret_cast<const volatile Byte*>(homes + 5);
        if (reverse) {
            Word index = *reinterpret_cast<const volatile Word*>(polygon) - 1u;
            if (static_cast<std::int32_t>(index) >= 0) {
                auto volatile vertex_call = glVertex4fv;
                Word normal_offset = index * 12u;
                do {
                    const Word pointers = *reinterpret_cast<const volatile Word*>(polygon + 4u);
                    const Word vertex = *reinterpret_cast<const volatile Word*>(pointers + index * 4u);
                    vertex_call(reinterpret_cast<const GLfloat*>(vertex));
                    const Word normals = *reinterpret_cast<const volatile Word*>(polygon + 8u);
                    glNormal3fv(reinterpret_cast<const GLfloat*>(normals + normal_offset));
                    --index;
                    normal_offset -= 12u;
                } while (static_cast<std::int32_t>(index) >= 0);
            }
        } else {
            Word last = *reinterpret_cast<const volatile Word*>(polygon);
            if (static_cast<std::int32_t>(last) > 0) {
                auto volatile vertex_call = glVertex4fv;
                Word index = 0;
                Word normal_offset = 0;
                do {
                    const Word pointers = *reinterpret_cast<const volatile Word*>(polygon + 4u);
                    const Word vertex = *reinterpret_cast<const volatile Word*>(pointers + index * 4u);
                    vertex_call(reinterpret_cast<const GLfloat*>(vertex));
                    const Word normals = *reinterpret_cast<const volatile Word*>(polygon + 8u);
                    glNormal3fv(reinterpret_cast<const GLfloat*>(normals + normal_offset));
                    last = *reinterpret_cast<const volatile Word*>(polygon);
                    ++index;
                    normal_offset += 12u;
                } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(last));
            }
        }
    }
    glEnd();
}
// 10058A20..10058A6F. Keep the five-register x87 normalization kernel.
void* __fastcall normalize_ogl_material_vector_10058a20(void* receiver, void*) {
    __asm {
        mov ecx, receiver
        fld dword ptr [ecx + 08h]
        fld dword ptr [ecx + 04h]
        fld dword ptr [ecx]
        fld st(0)
        fmul st(0), st(1)
        fld st(2)
        fmul st(0), st(3)
        faddp st(1), st(0)
        fld st(3)
        fmul st(0), st(4)
        faddp st(1), st(0)
        fsqrt
        fstp st(3)
        fstp st(0)
        fstp st(0)
        fcom qword ptr [ogl_material_draw_view_100673d0]
        fnstsw ax
        and eax, 04100h
        mov eax, ecx
        jne loc_10058a6c
        fdivr dword ptr [ogl_upload_one_100653d0]
        fld st(0)
        fmul dword ptr [ecx]
        fstp dword ptr [ecx]
        fld st(0)
        fmul dword ptr [ecx + 04h]
        fstp dword ptr [ecx + 04h]
        fmul dword ptr [ecx + 08h]
        fstp dword ptr [ecx + 08h]
        jmp normalize_done
    loc_10058a6c:
        fstp st(0)
        jmp normalize_done
    normalize_done:
    }
    return receiver;
}
}
