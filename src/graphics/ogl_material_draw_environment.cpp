#include "ogl_material_draw.h"
#include <Windows.h>
#include <GL/gl.h>
#include <intrin.h>
namespace nr::graphics {
// 10045E40..10045FD5. Preserve native x87 and callback homes.
__declspec(naked) void __cdecl build_ogl_material_reflection_uv_10045e40(void*, void*, void*, std::uint32_t) {
    __asm {
        sub esp, 028h
        mov ecx, dword ptr [ogl_material_draw_view_1017a90c]
        push ebp
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 018h]
        mov ecx, dword ptr [eax]
        mov edx, dword ptr [eax + 04h]
        mov eax, dword ptr [eax + 08h]
        mov dword ptr [esp + 014h], ecx
        mov ecx, dword ptr [ogl_renderer_interface_10079e64]
        mov dword ptr [esp + 01ch], eax
        mov eax, dword ptr [esp + 03ch]
        mov dword ptr [esp + 018h], edx
        test eax, eax
        lea ebp, [ecx + 024h]
        je loc_10045fd0
        push ebx
        mov ebx, dword ptr [esp + 03ch]
        push esi
        mov esi, dword ptr [esp + 03ch]
        push edi
        mov edi, dword ptr [esp + 03ch]
        mov dword ptr [esp + 010h], eax
    loc_10045e8b:
        fld dword ptr [edi]
        fsub dword ptr [esp + 020h]
        fld dword ptr [edi + 04h]
        fsub dword ptr [esp + 024h]
        fld dword ptr [edi + 08h]
        fsub dword ptr [esp + 028h]
        mov edx, 0be7ffffdh
        fst dword ptr [esp + 01ch]
        fmul dword ptr [esp + 01ch]
        fld st(1)
        fmul st(0), st(2)
        faddp st(1), st(0)
        fld st(2)
        fmul st(0), st(3)
        faddp st(1), st(0)
        fadd dword ptr [ogl_material_draw_view_1006667c]
        fstp dword ptr [esp + 044h]
        mov ecx, dword ptr [esp + 044h]
        fld dword ptr [esp + 044h]
        fmul dword ptr [ogl_region_offset_scale_10065558]
        sub edx, ecx
        shr edx, 1
        mov dword ptr [esp + 048h], edx
        fld dword ptr [esp + 048h]
        fmul dword ptr [esp + 048h]
        fmul st(0), st(1)
        fsubr dword ptr [ogl_timing_low_scale_10065818]
        fmul dword ptr [esp + 048h]
        fld st(0)
        fmul st(0), st(1)
        fmul st(0), st(2)
        fsubr dword ptr [ogl_timing_low_scale_10065818]
        fmul st(0), st(1)
        fstp dword ptr [esp + 048h]
        fstp st(0)
        fstp st(0)
        fld dword ptr [esp + 048h]
        fmul st(0), st(2)
        fstp dword ptr [esp + 014h]
        fld dword ptr [esp + 048h]
        fmul st(0), st(1)
        fstp st(2)
        fstp st(0)
        fld dword ptr [esp + 048h]
        fmul dword ptr [esp + 01ch]
        fld dword ptr [esp + 014h]
        fmul dword ptr [esi]
        fld st(1)
        fmul dword ptr [esi + 08h]
        faddp st(1), st(0)
        fld st(2)
        fmul dword ptr [esi + 04h]
        faddp st(1), st(0)
        fmul dword ptr [ogl_material_draw_view_10066678]
        fld st(0)
        fmul dword ptr [esi]
        fadd dword ptr [esp + 014h]
        fstp dword ptr [esp + 014h]
        fld st(0)
        fmul dword ptr [esi + 04h]
        fadd st(0), st(3)
        fstp dword ptr [esp + 018h]
        fmul dword ptr [esi + 08h]
        fadd st(0), st(1)
        fstp dword ptr [esp + 01ch]
        fstp st(0)
        fstp st(0)
        lea eax, [esp + 014h]
        lea ecx, [esp + 02ch]
        push eax
        push ebp
        push ecx
        call transform_ogl_vector_10058100
        fld dword ptr [esp + 040h]
        fadd dword ptr [ogl_material_draw_view_100670fc]
        mov eax, dword ptr [esp + 01ch]
        add esp, 0ch
        add edi, 010h
        add esi, 0ch
        fdivr dword ptr [ogl_upload_one_100653d0]
        add ebx, 08h
        dec eax
        mov dword ptr [esp + 010h], eax
        fld dword ptr [esp + 034h]
        fadd dword ptr [ogl_upload_one_100653d0]
        fmul dword ptr [ogl_region_offset_scale_10065558]
        fld dword ptr [esp + 02ch]
        fmul dword ptr [ogl_noise_span_10065e38]
        fadd st(0), st(1)
        fmul st(0), st(2)
        fstp dword ptr [ebx - 08h]
        fld dword ptr [esp + 030h]
        fmul dword ptr [ogl_noise_span_10065e38]
        fadd st(0), st(1)
        fmul st(0), st(2)
        fstp dword ptr [ebx - 04h]
        fstp st(0)
        fstp st(0)
        jne loc_10045e8b
        pop edi
        pop esi
        pop ebx
    loc_10045fd0:
        pop ebp
        add esp, 028h
        ret
    }
}
// 10045FE0..1004617D. Preserve native x87 and callback homes.
__declspec(naked) void __cdecl build_ogl_material_indexed_reflection_uv_10045fe0(void*, void*, void*, std::uint32_t) {
    __asm {
        sub esp, 028h
        mov ecx, dword ptr [ogl_material_draw_view_1017a90c]
        push ebp
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 018h]
        mov ecx, dword ptr [eax]
        mov edx, dword ptr [eax + 04h]
        mov eax, dword ptr [eax + 08h]
        mov dword ptr [esp + 014h], ecx
        mov ecx, dword ptr [ogl_renderer_interface_10079e64]
        mov dword ptr [esp + 01ch], eax
        mov eax, dword ptr [esp + 03ch]
        mov dword ptr [esp + 018h], edx
        test eax, eax
        lea ebp, [ecx + 024h]
        je loc_10046178
        push ebx
        mov ebx, dword ptr [esp + 034h]
        push esi
        mov esi, dword ptr [esp + 03ch]
        push edi
        mov edi, dword ptr [esp + 044h]
        mov dword ptr [esp + 010h], eax
    loc_1004602b:
        mov eax, dword ptr [ebx]
        mov edx, 0be7ffffdh
        fld dword ptr [eax]
        fsub dword ptr [esp + 020h]
        fstp dword ptr [esp + 014h]
        fld dword ptr [eax + 04h]
        fsub dword ptr [esp + 024h]
        fstp dword ptr [esp + 018h]
        fld dword ptr [eax + 08h]
        fsub dword ptr [esp + 028h]
        fld st(0)
        fmul st(0), st(1)
        fld dword ptr [esp + 018h]
        fmul dword ptr [esp + 018h]
        faddp st(1), st(0)
        fld dword ptr [esp + 014h]
        fmul dword ptr [esp + 014h]
        faddp st(1), st(0)
        fadd dword ptr [ogl_material_draw_view_1006667c]
        fstp dword ptr [esp + 044h]
        mov ecx, dword ptr [esp + 044h]
        fld dword ptr [esp + 044h]
        fmul dword ptr [ogl_region_offset_scale_10065558]
        sub edx, ecx
        shr edx, 1
        mov dword ptr [esp + 048h], edx
        fld dword ptr [esp + 048h]
        fmul dword ptr [esp + 048h]
        fmul st(0), st(1)
        fsubr dword ptr [ogl_timing_low_scale_10065818]
        fmul dword ptr [esp + 048h]
        fld st(0)
        fmul st(0), st(1)
        fmulp st(2), st(0)
        fxch st(1)
        fsubr dword ptr [ogl_timing_low_scale_10065818]
        fmul st(0), st(1)
        fxch st(1)
        fstp st(0)
        fld dword ptr [esp + 014h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 014h]
        fld dword ptr [esp + 018h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 018h]
        fmulp st(1), st(0)
        fld dword ptr [esp + 018h]
        fmul dword ptr [esi + 04h]
        fld dword ptr [esp + 014h]
        fmul dword ptr [esi]
        faddp st(1), st(0)
        fld st(1)
        fmul dword ptr [esi + 08h]
        faddp st(1), st(0)
        fmul dword ptr [ogl_material_draw_view_10066678]
        fld st(0)
        fmul dword ptr [esi]
        fadd dword ptr [esp + 014h]
        fstp dword ptr [esp + 014h]
        fld st(0)
        fmul dword ptr [esi + 04h]
        fadd dword ptr [esp + 018h]
        fstp dword ptr [esp + 018h]
        fmul dword ptr [esi + 08h]
        fadd st(0), st(1)
        fstp dword ptr [esp + 01ch]
        fstp st(0)
        lea eax, [esp + 014h]
        lea ecx, [esp + 02ch]
        push eax
        push ebp
        push ecx
        call transform_ogl_vector_10058100
        fld dword ptr [esp + 040h]
        fadd dword ptr [ogl_material_draw_view_100670fc]
        mov eax, dword ptr [esp + 01ch]
        add esp, 0ch
        add ebx, 04h
        add esi, 0ch
        fdivr dword ptr [ogl_upload_one_100653d0]
        add edi, 08h
        dec eax
        mov dword ptr [esp + 010h], eax
        fld dword ptr [esp + 034h]
        fadd dword ptr [ogl_upload_one_100653d0]
        fmul dword ptr [ogl_region_offset_scale_10065558]
        fld dword ptr [esp + 02ch]
        fmul dword ptr [ogl_noise_span_10065e38]
        fadd st(0), st(1)
        fmul st(0), st(2)
        fstp dword ptr [edi - 08h]
        fld dword ptr [esp + 030h]
        fmul dword ptr [ogl_noise_span_10065e38]
        fadd st(0), st(1)
        fmul st(0), st(2)
        fstp dword ptr [edi - 04h]
        fstp st(0)
        fstp st(0)
        jne loc_1004602b
        pop edi
        pop esi
        pop ebx
    loc_10046178:
        pop ebp
        add esp, 028h
        ret
    }
}
// rend_ogl.dll 1004A470..1004A79D. Keep cached APIs and late pointer homes.
__declspec(noinline) void __cdecl begin_ogl_material_multitexture_1004a470(void*, void*, void*, void*) {
    using Word = std::uint32_t;
    const auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) <= 1) return;
    auto volatile enable = glEnable;
    enable(0x8037);
    const float units = ogl_frame_field<float>(ogl_material_draw_view_1007241c, 0);
    const float factor = ogl_frame_field<float>(ogl_material_draw_view_10072418, 0);
    glPolygonOffset(factor, units);
    const Word mode = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x7f);
    if (mode != 4 && mode != 5 && mode != 6) return;
    disable_ogl_lighting_1004c7d0();
    if (mode == 6) {
        const auto count = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
        Word last = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x3f);
        if (count > 1) {
            const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
            if (select) {
                const Word first = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27);
                ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x0c) = last;
                select(first + last);
                last = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x3f);
            }
            if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
                const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2f);
                if (select) select(last + ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27));
            }
        }
        enable(0x0de1);
    } else {
        if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
            const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
            if (select) {
                const Word first = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27);
                ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x0c) = 0;
                select(first);
            }
            if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
                const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2f);
                if (select) select(ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27));
            }
        }
    }
    auto volatile enable_client = glEnableClientState;
    if (mode == 6) enable_client(0x8074);
    enable_client(0x8076);
    auto volatile disable_client = glDisableClientState;
    disable_client(0x8075);
    const Word vertices = homes[0];
    auto volatile vertex = glVertexPointer;
    vertex(4, GL_FLOAT, 16, reinterpret_cast<void*>(vertices));
    enable_client(0x8078);
    const Word first_coordinates = homes[1];
    glTexCoordPointer(2, GL_FLOAT, 8, reinterpret_cast<void*>(first_coordinates));
    const Word first_colors = homes[3];
    glColorPointer(4, GL_FLOAT, 16, reinterpret_cast<void*>(first_colors));
    if (mode == 6) {
        const auto count = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
        Word last = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x43);
        if (count > 1) {
            const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
            if (select) {
                const Word first = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27);
                ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x0c) = last;
                select(first + last);
                last = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x43);
            }
            if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
                const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2f);
                if (select) select(last + ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27));
            }
        }
    } else {
        if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
            const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
            if (select) {
                ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x0c) = 1;
                const Word first = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27);
                select(first + 1u);
            }
            if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
                const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2f);
                if (select) select(ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27) + 1u);
            }
        }
    }
    glEnable(0x0de1);
    enable_client(0x8074);
    enable_client(0x8076);
    disable_client(0x8075);
    vertex(4, GL_FLOAT, 16, reinterpret_cast<void*>(vertices));
    enable_client(0x8078);
    const Word second_coordinates = homes[2];
    glTexCoordPointer(2, GL_FLOAT, 8, reinterpret_cast<void*>(second_coordinates));
    const Word second_colors = homes[3];
    glColorPointer(4, GL_FLOAT, 16, reinterpret_cast<void*>(second_colors));
    if (mode != 6 && ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
        const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
        if (select) {
            const Word first = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27);
            ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x0c) = 0;
            select(first);
        }
    }
}
// rend_ogl.dll 1004A7A0..1004A98C. Keep cached APIs and the late original home.
__declspec(noinline) void __cdecl end_ogl_material_multitexture_1004a7a0(std::uint32_t) {
    using Word = std::uint32_t;
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
    if (units <= 1) return;
    const Word mode = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x7f);
    auto volatile disable = glDisable;
    if (mode == 6) {
        Word last = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x3f);
        if (units > 1) {
            const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
            if (select) {
                const Word first = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27);
                ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x0c) = last;
                select(first + last);
                units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
                last = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x3f);
            }
        }
        if (units > 1) {
            const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2f);
            if (select) select(last + ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27));
        }
        auto volatile environment = glTexEnvf;
        environment(0x2300, 0x2200, 8448.0f);
        environment(0x2300, 0x8571, 8448.0f);
        auto volatile disable_client = glDisableClientState;
        disable_client(0x8074);
        disable_client(0x8078);
        disable_client(0x8076);
        disable(0x0de1);
        glBindTexture(0x0de1, 0);
        units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
    } else if (mode == 4 || mode == 5) {
        if (units > 1) {
            const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
            if (select) {
                const Word first = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27);
                ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x0c) = 0;
                select(first);
                units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
            }
        }
        if (units > 1) {
            const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2f);
            if (select) select(ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27));
        }
        disable(0x86de);
        if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
            const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
            if (select) {
                const Word first = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27);
                ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x0c) = 1;
                select(first + 1u);
            }
            if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
                const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2f);
                if (select) select(ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27) + 1u);
            }
        }
        auto volatile disable_client = glDisableClientState;
        disable_client(0x8078);
        disable_client(0x8076);
        disable(0x0de1);
        glBindTexture(0x0de1, 0);
        units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
    }
    if (units > 1) {
        const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
        if (select) {
            const Word first = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27);
            ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x0c) = 0;
            select(first);
            units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
        }
    }
    if (units > 1) {
        const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2f);
        if (select) select(ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27));
    }
    disable(0x8037);
    glPolygonOffset(0.0f, 0.0f);
    reset_ogl_material_arrays_1004a3f0();
    const Word pass = *home;
    ogl_frame_field<Word>(ogl_material_draw_view_10071aa0, 0) = pass;
    ogl_frame_field<Word>(ogl_configuration_masks_1016d960, 8) = 0;
    glColor3f(1.0f, 1.0f, 1.0f);
}
}
