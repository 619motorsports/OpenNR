#include "ogl_depth_atlas.h"

namespace nr::graphics {
// BEGIN SELECTED NATIVE FRAMES
// rend_ogl.dll 10014D2E, 365 bytes. Native projector workgroup addresses cross the capture callbacks.
__declspec(naked) bool __fastcall project_ogl_depth_record_10014d2e(void*, void*, void*, void*, void*) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 060h
        push ebx
        mov dword ptr [ebp - 048h], ecx
        mov eax, dword ptr [ebp + 0ch]
        add eax, 01ch
        mov ecx, dword ptr [eax]
        mov dword ptr [ebp - 038h], ecx
        mov edx, dword ptr [eax + 04h]
        mov dword ptr [ebp - 034h], edx
        mov eax, dword ptr [eax + 08h]
        mov dword ptr [ebp - 030h], eax
        cmp dword ptr [ebp + 010h], 01h
        jne atlas_loc_10014d5e
        mov dword ptr [ebp - 038h], 0bf800000h
        jmp atlas_loc_10014d65
    atlas_loc_10014d5e:
        mov dword ptr [ebp - 038h], 0c1a00000h
    atlas_loc_10014d65:
        mov ecx, dword ptr [ebp - 048h]
        mov edx, dword ptr [ecx + 06e2h]
        mov dword ptr [ebp - 050h], edx
        mov dword ptr [ebp - 04ch], 00h
        fild qword ptr [ebp - 050h]
        mov eax, dword ptr [ebp + 0ch]
        fdivr dword ptr [eax + 014h]
        fstp dword ptr [ebp - 01ch]
        mov ecx, dword ptr [ebp - 048h]
        mov edx, dword ptr [ecx + 06e2h]
        mov dword ptr [ebp - 058h], edx
        mov dword ptr [ebp - 054h], 00h
        fild qword ptr [ebp - 058h]
        mov eax, dword ptr [ebp + 0ch]
        fdivr dword ptr [eax + 018h]
        fstp dword ptr [ebp - 024h]
        mov ecx, dword ptr [ebp + 08h]
        call read_ogl_instance_bounds_10015be0
        mov dword ptr [ebp - 08h], eax
        mov ecx, dword ptr [ebp - 08h]
        push ecx
        mov edx, dword ptr [ebp + 0ch]
        add edx, 034h
        push edx
        lea eax, [ebp - 014h]
        push eax
        call transform_ogl_transposed_vector_100581a0
        add esp, 0ch
        fld dword ptr [ebp - 010h]
        fadd dword ptr [ebp - 034h]
        mov ecx, dword ptr [ebp + 0ch]
        fld dword ptr [ecx + 014h]
        fdiv dword ptr [ogl_region_extent_pad_10065f48]
        faddp st(1), st(0)
        fstp dword ptr [ebp - 03ch]
        fld dword ptr [ebp - 0ch]
        fadd dword ptr [ebp - 030h]
        mov edx, dword ptr [ebp + 0ch]
        fld dword ptr [edx + 018h]
        fdiv dword ptr [ogl_region_extent_pad_10065f48]
        faddp st(1), st(0)
        fstp dword ptr [ebp - 02ch]
        fld dword ptr [ebp - 03ch]
        fdiv dword ptr [ebp - 01ch]
        fst dword ptr [ebp - 020h]
        sub esp, 08h
        fstp qword ptr [esp]
        call floor_ogl_atlas_value_1005a15a
        add esp, 08h
        fst dword ptr [ebp - 05ch]
        fsubr dword ptr [ebp - 020h]
        fstp dword ptr [ebp - 028h]
        fld dword ptr [ebp - 02ch]
        fdiv dword ptr [ebp - 024h]
        fst dword ptr [ebp - 018h]
        sub esp, 08h
        fstp qword ptr [esp]
        call floor_ogl_atlas_value_1005a15a
        add esp, 08h
        fst dword ptr [ebp - 060h]
        fsubr dword ptr [ebp - 018h]
        fstp dword ptr [ebp - 04h]
        fld dword ptr [ebp - 028h]
        fmul dword ptr [ebp - 01ch]
        fsubr dword ptr [ebp - 034h]
        fstp dword ptr [ebp - 034h]
        fld dword ptr [ebp - 04h]
        fmul dword ptr [ebp - 024h]
        fsubr dword ptr [ebp - 030h]
        fstp dword ptr [ebp - 030h]
        lea eax, [ebp - 038h]
        push eax
        mov ecx, dword ptr [ebp + 0ch]
        add ecx, 034h
        push ecx
        lea edx, [ebp - 014h]
        push edx
        call transform_ogl_vector_10058100
        add esp, 0ch
        lea eax, [ebp - 014h]
        mov dword ptr [ebp - 044h], eax
        mov ecx, dword ptr [ebp + 0ch]
        add ecx, 028h
        mov dword ptr [ebp - 040h], ecx
        mov eax, dword ptr [ebp - 040h]
        mov ebx, dword ptr [ebp - 08h]
        mov ecx, dword ptr [ebp - 044h]
        fld dword ptr [ebx]
        fadd dword ptr [ecx]
        fld dword ptr [ebx + 04h]
        fadd dword ptr [ecx + 04h]
        fld dword ptr [ebx + 08h]
        fadd dword ptr [ecx + 08h]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 04h]
        fstp dword ptr [eax + 08h]
        pop ebx
        mov esp, ebp
        pop ebp
        ret 0ch
    }
}
// rend_ogl.dll 10014E9B, 1089 bytes. Native capture workgroups and their aliases are published to the capture operation.
__declspec(naked) bool __fastcall capture_ogl_depth_record_10014e9b(void*, void*, void*, void*, void*) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 013ch
        push esi
        push edi
        mov dword ptr [ebp - 012ch], ecx
        cmp dword ptr [ebp + 010h], 00h
        je atlas_loc_100152d2
        cmp dword ptr [ebp + 08h], 00h
        je atlas_loc_100152d2
        cmp dword ptr [ebp + 0ch], 00h
        je atlas_loc_100152d2
        mov ecx, dword ptr [ebp + 08h]
        call read_ogl_instance_geometry_bounds_10015c40
        mov ecx, 07h
        mov esi, eax
        lea edi, [ebp - 020h]
        rep movsd
        lea ecx, [ebp - 020h]
        call read_ogl_instance_x_10015bf0
        fstp dword ptr [ebp - 0128h]
        lea ecx, [ebp - 020h]
        call read_ogl_instance_y_10015c00
        fstp dword ptr [ebp - 0124h]
        lea ecx, [ebp - 020h]
        call read_ogl_instance_z_10015c10
        fstp dword ptr [ebp - 0120h]
        lea ecx, [ebp - 020h]
        call read_ogl_instance_x_10015bf0
        fstp dword ptr [ebp - 011ch]
        lea ecx, [ebp - 020h]
        call read_ogl_instance_y_10015c00
        fstp dword ptr [ebp - 0118h]
        lea ecx, [ebp - 020h]
        call read_ogl_instance_height_10015c20
        fstp dword ptr [ebp - 0114h]
        lea ecx, [ebp - 020h]
        call read_ogl_instance_x_10015bf0
        fstp dword ptr [ebp - 0110h]
        lea ecx, [ebp - 020h]
        call read_ogl_bound_y_10005b40
        fstp dword ptr [ebp - 010ch]
        lea ecx, [ebp - 020h]
        call read_ogl_instance_height_10015c20
        fstp dword ptr [ebp - 0108h]
        lea ecx, [ebp - 020h]
        call read_ogl_instance_x_10015bf0
        fstp dword ptr [ebp - 0104h]
        lea ecx, [ebp - 020h]
        call read_ogl_bound_y_10005b40
        fstp dword ptr [ebp - 0100h]
        lea ecx, [ebp - 020h]
        call read_ogl_instance_z_10015c10
        fstp dword ptr [ebp - 0fch]
        lea ecx, [ebp - 020h]
        call read_ogl_bound_x_10005b30
        fstp dword ptr [ebp - 0f8h]
        lea ecx, [ebp - 020h]
        call read_ogl_instance_y_10015c00
        fstp dword ptr [ebp - 0f4h]
        lea ecx, [ebp - 020h]
        call read_ogl_instance_z_10015c10
        fstp dword ptr [ebp - 0f0h]
        lea ecx, [ebp - 020h]
        call read_ogl_bound_x_10005b30
        fstp dword ptr [ebp - 0ech]
        lea ecx, [ebp - 020h]
        call read_ogl_instance_y_10015c00
        fstp dword ptr [ebp - 0e8h]
        lea ecx, [ebp - 020h]
        call read_ogl_instance_height_10015c20
        fstp dword ptr [ebp - 0e4h]
        lea ecx, [ebp - 020h]
        call read_ogl_bound_x_10005b30
        fstp dword ptr [ebp - 0e0h]
        lea ecx, [ebp - 020h]
        call read_ogl_bound_y_10005b40
        fstp dword ptr [ebp - 0dch]
        lea ecx, [ebp - 020h]
        call read_ogl_instance_height_10015c20
        fstp dword ptr [ebp - 0d8h]
        lea ecx, [ebp - 020h]
        call read_ogl_bound_x_10005b30
        fstp dword ptr [ebp - 0d4h]
        lea ecx, [ebp - 020h]
        call read_ogl_bound_y_10005b40
        fstp dword ptr [ebp - 0d0h]
        lea ecx, [ebp - 020h]
        call read_ogl_instance_z_10015c10
        fstp dword ptr [ebp - 0cch]
        mov dword ptr [ebp - 08ch], 0497423f0h
        mov dword ptr [ebp - 09ch], 0c97423f0h
        mov dword ptr [ebp - 094h], 0497423f0h
        mov dword ptr [ebp - 0c4h], 0c7c34f80h
        mov ecx, dword ptr [ebp + 08h]
        call read_ogl_instance_state_10015c50
        mov dword ptr [ebp - 04h], eax
        cmp dword ptr [ebp - 04h], 00h
        je atlas_loc_10015088
        mov eax, dword ptr [ebp + 010h]
        add eax, 034h
        push eax
        mov ecx, dword ptr [ebp - 04h]
        call read_ogl_instance_matrix_10015c30
        push eax
        lea ecx, [ebp - 0c0h]
        push ecx
        call multiply_ogl_atlas_matrix_10058070
        add esp, 0ch
        jmp atlas_loc_1001509b
    atlas_loc_10015088:
        mov esi, dword ptr [ebp + 010h]
        add esi, 034h
        mov ecx, 09h
        lea edi, [ebp - 0c0h]
        rep movsd
    atlas_loc_1001509b:
        mov dword ptr [ebp - 090h], 00h
        jmp atlas_loc_100150b6
    atlas_loc_100150a7:
        mov edx, dword ptr [ebp - 090h]
        add edx, 01h
        mov dword ptr [ebp - 090h], edx
    atlas_loc_100150b6:
        cmp dword ptr [ebp - 090h], 08h
        jge atlas_loc_100151bd
        mov eax, dword ptr [ebp - 090h]
        imul eax, eax, 0ch
        lea ecx, [ebp + eax - 0128h]
        push ecx
        lea edx, [ebp - 0c0h]
        push edx
        mov eax, dword ptr [ebp - 090h]
        imul eax, eax, 0ch
        lea ecx, [ebp + eax - 088h]
        push ecx
        call transform_ogl_transposed_vector_100581a0
        add esp, 0ch
        mov edx, dword ptr [ebp - 090h]
        imul edx, edx, 0ch
        fld dword ptr [ebp + edx - 084h]
        fcomp dword ptr [ebp - 09ch]
        fnstsw ax
        and eax, 04100h
        jne atlas_loc_10015129
        mov eax, dword ptr [ebp - 090h]
        imul eax, eax, 0ch
        mov ecx, dword ptr [ebp + eax - 084h]
        mov dword ptr [ebp - 09ch], ecx
    atlas_loc_10015129:
        mov edx, dword ptr [ebp - 090h]
        imul edx, edx, 0ch
        fld dword ptr [ebp + edx - 084h]
        fcomp dword ptr [ebp - 08ch]
        fnstsw ax
        test ah, 05h
        jp atlas_loc_1001515c
        mov eax, dword ptr [ebp - 090h]
        imul eax, eax, 0ch
        mov ecx, dword ptr [ebp + eax - 084h]
        mov dword ptr [ebp - 08ch], ecx
    atlas_loc_1001515c:
        mov edx, dword ptr [ebp - 090h]
        imul edx, edx, 0ch
        fld dword ptr [ebp + edx - 080h]
        fcomp dword ptr [ebp - 0c4h]
        fnstsw ax
        and eax, 04100h
        jne atlas_loc_1001518b
        mov eax, dword ptr [ebp - 090h]
        imul eax, eax, 0ch
        mov ecx, dword ptr [ebp + eax - 080h]
        mov dword ptr [ebp - 0c4h], ecx
    atlas_loc_1001518b:
        mov edx, dword ptr [ebp - 090h]
        imul edx, edx, 0ch
        fld dword ptr [ebp + edx - 080h]
        fcomp dword ptr [ebp - 094h]
        fnstsw ax
        test ah, 05h
        jp atlas_loc_100151b8
        mov eax, dword ptr [ebp - 090h]
        imul eax, eax, 0ch
        mov ecx, dword ptr [ebp + eax - 080h]
        mov dword ptr [ebp - 094h], ecx
    atlas_loc_100151b8:
        jmp atlas_loc_100150a7
    atlas_loc_100151bd:
        fld dword ptr [ebp - 09ch]
        fsub dword ptr [ebp - 08ch]
        mov edx, dword ptr [ebp + 010h]
        fstp dword ptr [edx + 014h]
        fld dword ptr [ebp - 0c4h]
        fsub dword ptr [ebp - 094h]
        mov eax, dword ptr [ebp + 010h]
        fstp dword ptr [eax + 018h]
        mov ecx, dword ptr [ebp + 010h]
        mov edx, dword ptr [ecx + 0ch]
        sub edx, 01h
        mov dword ptr [ebp - 0134h], edx
        mov dword ptr [ebp - 0130h], 00h
        fild qword ptr [ebp - 0134h]
        mov eax, dword ptr [ebp + 010h]
        fdivr dword ptr [eax + 014h]
        fstp dword ptr [ebp - 098h]
        mov ecx, dword ptr [ebp + 010h]
        mov edx, dword ptr [ecx + 010h]
        sub edx, 01h
        mov dword ptr [ebp - 013ch], edx
        mov dword ptr [ebp - 0138h], 00h
        fild qword ptr [ebp - 013ch]
        mov eax, dword ptr [ebp + 010h]
        fdivr dword ptr [eax + 018h]
        fstp dword ptr [ebp - 028h]
        fld dword ptr [ebp - 098h]
        fadd st(0), st(0)
        mov ecx, dword ptr [ebp + 010h]
        fadd dword ptr [ecx + 014h]
        mov edx, dword ptr [ebp + 010h]
        fstp dword ptr [edx + 014h]
        fld dword ptr [ebp - 028h]
        fadd st(0), st(0)
        mov eax, dword ptr [ebp + 010h]
        fadd dword ptr [eax + 018h]
        mov ecx, dword ptr [ebp + 010h]
        fstp dword ptr [ecx + 018h]
        fld dword ptr [ebp - 09ch]
        fadd dword ptr [ebp - 08ch]
        fdiv dword ptr [ogl_region_extent_pad_10065f48]
        mov edx, dword ptr [ebp + 010h]
        fstp dword ptr [edx + 020h]
        fld dword ptr [ebp - 0c4h]
        fadd dword ptr [ebp - 094h]
        fdiv dword ptr [ogl_region_extent_pad_10065f48]
        mov eax, dword ptr [ebp + 010h]
        fstp dword ptr [eax + 024h]
        mov ecx, dword ptr [ebp - 012ch]
        mov edx, dword ptr [ecx + 06c9h]
        push edx
        mov eax, dword ptr [ebp + 010h]
        push eax
        mov ecx, dword ptr [ebp + 08h]
        push ecx
        mov ecx, dword ptr [ebp - 012ch]
        call project_ogl_depth_record_10014d2e
        mov edx, dword ptr [ebp + 010h]
        mov eax, dword ptr [ebp - 012ch]
        mov ecx, dword ptr [eax + 06c1h]
        mov dword ptr [edx], ecx
        mov edx, dword ptr [ebp + 08h]
        push edx
        mov eax, dword ptr [ebp + 010h]
        push eax
        mov ecx, dword ptr [ebp + 0ch]
        call execute_ogl_atlas_capture_1004fcb0
        mov byte ptr [ebp - 021h], al
        mov al, byte ptr [ebp - 021h]
        jmp atlas_loc_100152d4
    atlas_loc_100152d2:
        xor al, al
    atlas_loc_100152d4:
        pop edi
        pop esi
        mov esp, ebp
        pop ebp
        ret 0ch
    }
}
// rend_ogl.dll 1004FBE0, 195 bytes. The getter observes a pending16-byte packet later extended to a24-byte setter packet.
__declspec(naked) void __fastcall prepare_ogl_atlas_capture_1004fbe0(void*, void*, void*) {
    __asm {
        push ebx
        push esi
        mov esi, dword ptr [esp + 0ch]
        push edi
        mov edi, ecx
        mov edx, dword ptr [esi + 030h]
        mov ecx, dword ptr [edi + 0ch]
        push edx
        mov edx, dword ptr [esi + 02ch]
        mov eax, dword ptr [ecx]
        push edx
        mov edx, dword ptr [esi + 028h]
        push edx
        call dword ptr [eax + 08h]
        mov ecx, dword ptr [edi + 0ch]
        lea edx, [esi + 034h]
        push edx
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 014h]
        fld dword ptr [esi + 018h]
        fmul dword ptr [ogl_depth_atlas_view_10066e6c]
        sub esp, 010h
        mov ecx, dword ptr [ogl_renderer_interface_10079e64]
        mov eax, dword ptr [edi + 0ch]
        fstp dword ptr [esp + 0ch]
        fld dword ptr [esi + 018h]
        fmul dword ptr [ogl_region_offset_scale_10065558]
        mov edx, dword ptr [ecx]
        mov ebx, dword ptr [eax]
        fstp dword ptr [esp + 08h]
        fld dword ptr [esi + 014h]
        fmul dword ptr [ogl_region_offset_scale_10065558]
        fstp dword ptr [esp + 04h]
        fld dword ptr [esi + 014h]
        fmul dword ptr [ogl_depth_atlas_view_10066e6c]
        fstp dword ptr [esp]
        call dword ptr [edx + 020ch]
        push ecx
        mov ecx, dword ptr [edi + 0ch]
        fstp dword ptr [esp]
        push 03a83126fh
        call dword ptr [ebx + 020h]
        mov edx, dword ptr [esi + 010h]
        mov ecx, dword ptr [edi + 0ch]
        push edx
        mov edx, dword ptr [esi + 0ch]
        mov eax, dword ptr [ecx]
        push edx
        mov edx, dword ptr [esi + 08h]
        push edx
        mov edx, dword ptr [esi + 04h]
        push edx
        call dword ptr [eax + 01ch]
        mov edi, dword ptr [edi + 0ch]
        test edi, edi
        je atlas_loc_1004fc85
        lea ecx, [edi + 04h]
        jmp atlas_loc_1004fc87
    atlas_loc_1004fc85:
        xor ecx, ecx
    atlas_loc_1004fc87:
        mov eax, dword ptr [ecx]
        mov dword ptr [ogl_material_draw_view_1017a90c], ecx
        call dword ptr [eax + 0ch]
        mov ecx, dword ptr [ogl_material_draw_view_1017a90c]
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 038h]
        pop edi
        pop esi
        pop ebx
        ret 04h
    }
}
// END SELECTED NATIVE FRAMES
namespace {
template<class Method> Method capture_method(void* object, std::size_t slot) {
    auto* table = ogl_frame_field<const std::uint8_t*>(object, 0);
    return *reinterpret_cast<Method const volatile*>(table + slot);
}
inline void capture_unit(std::uint32_t index) {
    if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
        const auto active = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2B);
        if (active) {
            const auto first = ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27);
            ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0xC) = index;
            active(first + index);
        }
        if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
            const auto client = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2F);
            if (client) client(ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27) + index);
        }
    }
}
inline void capture_environment(std::uint32_t value) {
    using Environment = void (__stdcall*)(std::uint32_t, std::uint32_t, std::uint32_t);
    reinterpret_cast<Environment>(&glTexEnvf)(0x2300, 0x2200, value);
}
struct CaptureColors { std::uint32_t first, second, third; };
inline CaptureColors read_capture_colors() {
    const auto first = ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_10072434, 0);
    const auto second = ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_10072438, 0);
    const auto third = ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_1007243c, 0);
    return {first, second, third};
}
inline void clear_capture_colors() {
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_10072434, 0) = 0;
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_10072438, 0) = 0;
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_1007243c, 0) = 0;
}
inline void restore_capture_colors(const CaptureColors& saved) {
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_10072434, 0) = saved.first;
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_10072438, 0) = saved.second;
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_1007243c, 0) = saved.third;
}
inline std::uint8_t enter_capture(void* resource, void* record) {
    if (ogl_frame_field<std::uint8_t>(resource, 0x2C07F)) return 1;
    auto* pbuffer = ogl_frame_field<void*>(record, 0);
    const auto result = capture_method<std::uint8_t (__thiscall*)(void*)>(pbuffer, 4)(pbuffer);
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    return result;
}
inline void* save_capture_view(void* resource) {
    if (!ogl_frame_field<std::uint8_t>(resource, 0x2C07F))
        return ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0);
    return nullptr;
}
inline void finish_capture_view(void* resource, void* saved, void* record) {
    if (ogl_frame_field<std::uint8_t>(resource, 0x2C07F)) return;
    ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0) = saved;
    capture_method<void (__thiscall*)(void*)>(saved, 0xC)(saved);
    auto* view = ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0);
    capture_method<void (__thiscall*)(void*)>(view, 0x38)(view);
    auto* pbuffer = ogl_frame_field<void*>(record, 0);
    capture_method<void (__thiscall*)(void*)>(pbuffer, 8)(pbuffer);
}
inline bool capture_fog_test() {
    std::uint32_t status;
    __asm {
        fld dword ptr ogl_depth_atlas_view_1017a918
        fcomp dword ptr ogl_image_zero_10065820
        fnstsw ax
        and eax, 4100h
        mov status, eax
    }
    return status == 0;
}
}
// rend_ogl.dll 1004FCB0, 1457 bytes. The two modes reuse different public homes.
__declspec(noinline) std::uint8_t __fastcall execute_ogl_atlas_capture_1004fcb0(
    void* resource, void*, void* volatile record_word, void* volatile excluded_word) {
    if (!ogl_frame_field<void*>(resource, 0xC)) return 0;
    auto* record = record_word;
    if (!record || !ogl_frame_field<void*>(record, 0)) return 0;
    auto* renderer = ogl_renderer_interface_10079e64;
    const auto mode = ogl_frame_field<std::uint32_t>(renderer, 0x6C9);
    std::uint8_t result = 0;
    if (mode == 1) {
        const auto fog = capture_method<std::uint8_t (__thiscall*)(void*)>(renderer, 0x218)(renderer);
        if (fog) {
            std::uint32_t status;
            __asm {
                fld dword ptr ogl_depth_atlas_view_1017a918
                fcomp dword ptr ogl_image_zero_10065820
                mov byte ptr record_word, 1
                fnstsw ax
                and eax, 4100h
                mov status, eax
            }
            if (status) *reinterpret_cast<volatile std::uint8_t*>(&record_word) = 0;
        } else *reinterpret_cast<volatile std::uint8_t*>(&record_word) = 0;
        capture_unit(1);
        auto volatile disable = &glDisable;
        disable(GL_TEXTURE_2D);
        capture_unit(0);
        auto volatile enable = &glEnable;
        enable(GL_TEXTURE_2D);
        disable(GL_FOG);
        disable(GL_ALPHA_TEST);
        disable(GL_DEPTH_TEST);
        capture_environment(0x46040000);
        enable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glFrontFace(GL_CCW);
        if (enter_capture(resource, record)) {
            auto* saved_view = save_capture_view(resource);
            prepare_ogl_atlas_capture_1004fbe0(resource, nullptr, record);
            const auto colors = read_capture_colors();
            clear_capture_colors();
            apply_ogl_ambient_lighting_1004c810();
            if (ogl_frame_field<std::uint8_t>(ogl_renderer_interface_10079e64, 0x6CD) & 1)
                result = draw_ogl_atlas_list_1004f890(resource);
            if (ogl_frame_field<std::uint8_t>(ogl_renderer_interface_10079e64, 0x6CD) & 4)
                result |= draw_ogl_atlas_pass1_1004fa20();
            if (ogl_frame_field<std::uint8_t>(ogl_renderer_interface_10079e64, 0x6CD) & 2)
                result |= draw_ogl_atlas_tree_1004f8f0(resource, nullptr, excluded_word);
            if (result) fill_ogl_atlas_capture_1004fb20();
            restore_capture_colors(colors);
            apply_ogl_ambient_lighting_1004c810();
            finish_capture_view(resource, saved_view, record);
        }
        if (*reinterpret_cast<volatile std::uint8_t*>(&record_word)) glEnable(GL_FOG);
        glEnable(GL_DEPTH_TEST);
        disable(GL_BLEND);
        glFrontFace(GL_CW);
        return result;
    }
    if (mode != 2) return 0;
    const auto fog = capture_method<std::uint8_t (__thiscall*)(void*)>(renderer, 0x218)(renderer);
    const auto restore_fog = fog && capture_fog_test();
    auto volatile disable = &glDisable;
    disable(GL_FOG);
    disable(GL_ALPHA_TEST);
    disable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    auto volatile blend = &glBlendFunc;
    blend(GL_DST_COLOR, 0);
    glFrontFace(GL_CW);
    if (enter_capture(resource, record)) {
        auto* saved_view = save_capture_view(resource);
        const auto flags = ogl_frame_field<std::uint8_t>(ogl_renderer_interface_10079e64, 0x6CD);
        if ((flags & 2) && ogl_frame_field<std::uint8_t>(ogl_depth_atlas_view_10079ef0, 0)) {
            auto* excluded = excluded_word;
            project_ogl_depth_record_10014d2e(ogl_renderer_interface_10079e64, nullptr, excluded, record, reinterpret_cast<void*>(1));
            prepare_ogl_atlas_capture_1004fbe0(resource, nullptr, record);
            blend(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glFrontFace(GL_CCW);
            capture_environment(0x46040000);
            auto colors = read_capture_colors();
            excluded_word = reinterpret_cast<void*>(static_cast<std::uintptr_t>(colors.first));
            clear_capture_colors();
            apply_ogl_ambient_lighting_1004c810();
            result = draw_ogl_atlas_tree_1004f8f0(resource, nullptr, excluded);
            if (result) fill_ogl_atlas_capture_1004fb20();
            record = record_word;
            project_ogl_depth_record_10014d2e(ogl_renderer_interface_10079e64, nullptr, excluded, record, reinterpret_cast<void*>(2));
            prepare_ogl_atlas_capture_1004fbe0(resource, nullptr, record);
            capture_environment(0x45F00800);
            blend(GL_DST_COLOR, 0);
            glFrontFace(GL_CW);
            colors.first = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(excluded_word));
            restore_capture_colors(colors);
        } else {
            capture_environment(0x45F00800);
            blend(GL_DST_COLOR, 0);
            glFrontFace(GL_CW);
            prepare_ogl_atlas_capture_1004fbe0(resource, nullptr, record);
        }
        disable_ogl_lighting_1004c7d0();
        result |= draw_ogl_atlas_pass2_1004faa0();
        blend(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        result |= draw_ogl_atlas_strip_list_100510f0(resource);
        finish_capture_view(resource, saved_view, record);
    }
    if (restore_fog) glEnable(GL_FOG);
    glEnable(GL_DEPTH_TEST);
    glFrontFace(GL_CCW);
    return result;
}
}
