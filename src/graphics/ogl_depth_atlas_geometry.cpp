#include "ogl_depth_atlas.h"

namespace nr::graphics {
// rend_ogl.dll 10005B30, 4 bytes.
float __fastcall read_ogl_bound_x_10005b30(void* object) {
    return ogl_frame_field<float>(object, 0xC);
}
// rend_ogl.dll 10005B40, 4 bytes.
float __fastcall read_ogl_bound_y_10005b40(void* object) {
    return ogl_frame_field<float>(object, 0x10);
}
// rend_ogl.dll 10005C30, 4 bytes. The secondary receiver is already adjusted.
void* __fastcall read_ogl_view_matrix_10005c30(void* object) {
    return static_cast<std::uint8_t*>(object) + 0x38;
}
// rend_ogl.dll 10005C60, 4 bytes.
void* __fastcall read_ogl_view_direction_10005c60(void* object) {
    return static_cast<std::uint8_t*>(object) + 0x5C;
}
// rend_ogl.dll 10005C40, 7 bytes.
float __fastcall read_ogl_view_near_10005c40(void*) {
    return *reinterpret_cast<const volatile float*>(ogl_depth_atlas_view_100656bc);
}
// rend_ogl.dll 10005C70, 7 bytes.
float __fastcall read_ogl_view_far_10005c70(void*) {
    return *reinterpret_cast<const volatile float*>(ogl_depth_atlas_view_10065624);
}
// rend_ogl.dll 10005BB0, 24 bytes. Read the third public word after the first store.
__declspec(noinline) std::uint32_t __fastcall set_ogl_view_position_10005bb0(
    void* object, void*, volatile std::uint32_t first,
    volatile std::uint32_t second, volatile std::uint32_t third) {
    const auto a = first;
    const auto b = second;
    ogl_frame_field<std::uint32_t>(object, 0x30) = a;
    const auto c = third;
    ogl_frame_field<std::uint32_t>(object, 0x34) = b;
    ogl_frame_field<std::uint32_t>(object, 0x38) = c;
    return c;
}
// rend_ogl.dll 10005930, 25 bytes. Copy forward, including overlapping input.
__declspec(noinline) void __fastcall copy_ogl_view_matrix_10005930(void* object, void*, const void* source) {
    if (!source) return;
    auto* input = static_cast<const volatile std::uint32_t*>(source);
    for (std::size_t i = 0; i != 9; ++i)
        ogl_frame_field<std::uint32_t>(object, 0x3C + 4 * i) = input[i];
}
// rend_ogl.dll 10005980, 43 bytes. The fourth public word can alias the receiver.
__declspec(noinline) std::uint32_t __fastcall set_ogl_view_rectangle_10005980(
    void* object, void*, volatile std::uint32_t first, volatile std::uint32_t second,
    volatile std::uint32_t third, volatile std::uint32_t fourth) {
    const auto a = first;
    const auto b = second;
    const auto c = third;
    ogl_frame_field<std::uint32_t>(object, 0x78) = a;
    ogl_frame_field<std::uint32_t>(object, 0x80) = a + c;
    const auto d = fourth;
    ogl_frame_field<std::uint32_t>(object, 0x7C) = b;
    ogl_frame_field<std::uint32_t>(object, 0x84) = b + d;
    return d;
}
// rend_ogl.dll 10005910, 26 bytes.
std::uint32_t __fastcall publish_ogl_view_frustum_10005910(void* object) {
    auto* bytes = static_cast<std::uint8_t*>(object);
    return initialize_ogl_frustum_planes_1004bd80(ogl_frustum_plane_manager_1017a914, nullptr, bytes + 0x2C, bytes + 0x38, bytes + 0x5C, 0);
}
// rend_ogl.dll 10005D10, 8 bytes. A true adjustment tail preserves the six public homes.
__declspec(naked) std::uint32_t __fastcall set_ogl_secondary_view_parameters_10005d10(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        sub ecx, 4
        jmp set_ogl_resource_view_parameters_10005950
    }
}
// BEGIN SELECTED NATIVE FRAMES
// rend_ogl.dll 10005760, 420 bytes. Aligned native viewport/projection scratch is published across actual callbacks.
__declspec(naked) void __fastcall configure_ogl_atlas_view_10005760(void*, void*) {
    __asm {
        push ebp
        mov ebp, esp
        and esp, -08h
        sub esp, 080h
        push ebx
        mov ebx, ecx
        push ebp
        push esi
        mov eax, dword ptr [ebx + 080h]
        mov ebp, dword ptr [ebx + 078h]
        mov ecx, dword ptr [ebx + 07ch]
        mov edx, dword ptr [ebx + 074h]
        sub eax, ebp
        sub ecx, edx
        inc eax
        push edi
        inc ecx
        push eax
        mov eax, dword ptr [ebx + 074h]
        mov edx, ebp
        push ecx
        push edx
        push eax
        call glViewport
        mov esi, glMatrixMode
        push 01701h
        call esi
        mov edi, glLoadIdentity
        call edi
        fld dword ptr [ebx + 060h]
        sub esp, 030h
        fstp qword ptr [esp + 028h]
        fld dword ptr [ebx + 05ch]
        fstp qword ptr [esp + 020h]
        fld dword ptr [ebx + 06ch]
        fchs
        fstp qword ptr [esp + 018h]
        fld dword ptr [ebx + 070h]
        fchs
        fstp qword ptr [esp + 010h]
        fld dword ptr [ebx + 068h]
        fstp qword ptr [esp + 08h]
        fld dword ptr [ebx + 064h]
        fstp qword ptr [esp]
        call glOrtho
        push 01700h
        call esi
        call edi
        mov ecx, 010h
        xor eax, eax
        lea edi, [esp + 010h]
        mov ebp, glMultMatrixf
        rep stosd
        mov ecx, 010h
        lea esi, [esp + 010h]
        lea edi, [esp + 050h]
        mov dword ptr [esp + 020h], 0bf800000h
        mov dword ptr [esp + 034h], 03f800000h
        mov dword ptr [esp + 018h], 0bf800000h
        mov dword ptr [esp + 04ch], 03f800000h
        rep movsd
        lea ecx, [esp + 050h]
        push ecx
        call ebp
        mov edx, dword ptr [ebx + 038h]
        mov eax, dword ptr [ebx + 044h]
        mov ecx, dword ptr [ebx + 050h]
        mov dword ptr [esp + 010h], edx
        mov edx, dword ptr [ebx + 03ch]
        mov dword ptr [esp + 020h], eax
        mov eax, dword ptr [ebx + 048h]
        mov dword ptr [esp + 030h], ecx
        mov ecx, dword ptr [ebx + 054h]
        mov dword ptr [esp + 014h], edx
        mov edx, dword ptr [ebx + 040h]
        mov dword ptr [esp + 024h], eax
        mov eax, dword ptr [ebx + 04ch]
        mov dword ptr [esp + 034h], ecx
        mov ecx, dword ptr [ebx + 058h]
        mov dword ptr [esp + 040h], 00h
        mov dword ptr [esp + 044h], 00h
        mov dword ptr [esp + 018h], edx
        mov dword ptr [esp + 028h], eax
        mov dword ptr [esp + 038h], ecx
        mov dword ptr [esp + 048h], 00h
        mov ecx, 010h
        lea esi, [esp + 010h]
        lea edi, [esp + 050h]
        lea edx, [esp + 050h]
        mov dword ptr [esp + 01ch], 00h
        mov dword ptr [esp + 02ch], 00h
        mov dword ptr [esp + 03ch], 00h
        mov dword ptr [esp + 04ch], 03f800000h
        rep movsd
        push edx
        call ebp
        fld dword ptr [ebx + 034h]
        sub esp, 0ch
        fchs
        fstp dword ptr [esp + 08h]
        fld dword ptr [ebx + 030h]
        fchs
        fstp dword ptr [esp + 04h]
        fld dword ptr [ebx + 02ch]
        fchs
        fstp dword ptr [esp]
        call glTranslatef
        push 01h
        push 05d4h
        push offset ogl_depth_atlas_view_1006a3f0
        call consume_ogl_error_100143b3
        add esp, 0ch
        neg al
        sbb eax, eax
        pop edi
        inc eax
        pop esi
        pop ebp
        pop ebx
        mov esp, ebp
        pop ebp
        ret
    }
}
// rend_ogl.dll 1004B670, 290 bytes. Eight genuine DATA targets share packed x87 status branches and return paths.
__declspec(naked) bool __fastcall test_ogl_atlas_bounds_1004b670(void*, void*, const void*) {
    __asm {
        mov edx, dword ptr [esp + 04h]
        push esi
        push edi
        mov al, byte ptr [edx + 018h]
        test al, al
        je atlas_loc_1004b784
        mov al, byte ptr [ecx + 0186ah]
        test al, al
        jne atlas_loc_1004b784
        mov ecx, dword ptr [ecx + 01804h]
        add ecx, 060h
        xor esi, esi
    atlas_loc_1004b69a:
        mov eax, dword ptr [ecx + 04h]
        mov edi, dword ptr [ecx + 08h]
        and eax, 0bfffffffh
        shr edi, 1
        or eax, edi
        mov edi, dword ptr [ecx]
        shr eax, 1
        and edi, 09fffffffh
        or eax, edi
        shr eax, 01dh
        cmp eax, 07h
        ja atlas_loc_1004b777
        jmp dword ptr [4*eax + ogl_depth_atlas_switch_1004b794]
        fld dword ptr [edx + 08h]
        fmul dword ptr [ecx + 08h]
        fld dword ptr [edx + 04h]
        fmul dword ptr [ecx + 04h]
        faddp st(1), st(0)
        fld dword ptr [edx]
        fmul dword ptr [ecx]
        jmp atlas_loc_1004b767
        fld dword ptr [edx + 014h]
        fmul dword ptr [ecx + 08h]
        fld dword ptr [edx + 04h]
        fmul dword ptr [ecx + 04h]
        faddp st(1), st(0)
        fld dword ptr [edx]
        fmul dword ptr [ecx]
        jmp atlas_loc_1004b767
        fld dword ptr [edx + 010h]
        fmul dword ptr [ecx + 04h]
        fld dword ptr [edx + 08h]
        fmul dword ptr [ecx + 08h]
        faddp st(1), st(0)
        fld dword ptr [edx]
        fmul dword ptr [ecx]
        jmp atlas_loc_1004b767
        fld dword ptr [edx + 014h]
        fmul dword ptr [ecx + 08h]
        fld dword ptr [edx + 010h]
        fmul dword ptr [ecx + 04h]
        faddp st(1), st(0)
        fld dword ptr [edx]
        fmul dword ptr [ecx]
        jmp atlas_loc_1004b767
        fld dword ptr [edx + 0ch]
        fmul dword ptr [ecx]
        fld dword ptr [edx + 08h]
        fmul dword ptr [ecx + 08h]
        faddp st(1), st(0)
        fld dword ptr [edx + 04h]
        jmp atlas_loc_1004b764
        fld dword ptr [edx + 0ch]
        fmul dword ptr [ecx]
        fld dword ptr [edx + 014h]
        fmul dword ptr [ecx + 08h]
        faddp st(1), st(0)
        fld dword ptr [edx + 04h]
        jmp atlas_loc_1004b764
        fld dword ptr [edx + 0ch]
        fmul dword ptr [ecx]
        fld dword ptr [edx + 010h]
        fmul dword ptr [ecx + 04h]
        faddp st(1), st(0)
        fld dword ptr [edx + 08h]
        fmul dword ptr [ecx + 08h]
        jmp atlas_loc_1004b767
        fld dword ptr [edx + 0ch]
        fmul dword ptr [ecx]
        fld dword ptr [edx + 014h]
        fmul dword ptr [ecx + 08h]
        faddp st(1), st(0)
        fld dword ptr [edx + 010h]
    atlas_loc_1004b764:
        fmul dword ptr [ecx + 04h]
    atlas_loc_1004b767:
        faddp st(1), st(0)
        fld dword ptr [ecx + 0ch]
        fchs
        fcompp
        fnstsw ax
        test ah, 05h
        jnp atlas_loc_1004b78b
    atlas_loc_1004b777:
        inc esi
        add ecx, 010h
        cmp esi, 06h
        jl atlas_loc_1004b69a
    atlas_loc_1004b784:
        pop edi
        mov al, 01h
        pop esi
        ret 04h
    atlas_loc_1004b78b:
        pop edi
        xor al, al
        pop esi
        ret 04h
    }
}
// END SELECTED NATIVE FRAMES
}
