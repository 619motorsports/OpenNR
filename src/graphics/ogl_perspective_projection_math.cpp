#include "ogl_perspective_projection.h"
namespace nr::graphics {
const float ogl_projection_radians_100653f0 = 0x1.1df472p-6f;
const float ogl_projection_reference_angle_10065570 = 90.0f;

// rend_ogl.dll 10004DA0..10004DFC. Keep raw ST0 and native public scratch words.
__declspec(naked) double __fastcall get_ogl_perspective_zoom_10004da0(void*, void*, std::uint32_t) {
    __asm {
        push ecx
        fld dword ptr [ecx + 0eah]
        fmul dword ptr [ogl_region_offset_scale_10065558]
        mov eax, dword ptr [ecx + 018h]
        mov edx, dword ptr [ecx + 010h]
        sub eax, edx
        fptan 
        _emit 089h
        _emit 044h
        _emit 024h
        _emit 000h
        mov al, byte ptr [esp + 08h]
        test al, al
        fstp st(0)
        fld dword ptr [ogl_projection_radians_100653f0]
        fmul dword ptr [ogl_projection_reference_angle_10065570]
        fmul dword ptr [ogl_region_offset_scale_10065558]
        fptan 
        fstp st(0)
        fxch st(1)
        fxch st(1)
        fdivp st(1), st
        _emit 0dbh
        _emit 044h
        _emit 024h
        _emit 000h
        fdivr dword ptr [ogl_projection_pixels_1006556c]
        fmulp st(1), st
        fst dword ptr [ecx + 0ch]
        jne loc_10004df9
        mov ecx, dword ptr [ogl_renderer_interface_10079e64]
        fmul dword ptr [ecx + 06bh]
    loc_10004df9:
        pop ecx
        ret 04h
    }
}
// rend_ogl.dll 10004E70..10004EE2. Keep raw ST0 and native public scratch words.
__declspec(naked) std::uint32_t __fastcall set_ogl_explicit_frustum_10004e70(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        mov eax, dword ptr [esp + 04h]
        mov edx, dword ptr [esp + 08h]
        fld dword ptr [esp + 0ch]
        fsub dword ptr [esp + 010h]
        mov dword ptr [ecx + 0c2h], eax
        mov eax, dword ptr [esp + 0ch]
        mov dword ptr [ecx + 0c6h], edx
        mov edx, dword ptr [esp + 010h]
        mov dword ptr [ecx + 0cah], eax
        mov eax, dword ptr [esp + 014h]
        fstp dword ptr [esp + 0ch]
        mov dword ptr [ecx + 0ceh], edx
        mov edx, dword ptr [esp + 018h]
        mov dword ptr [ecx + 0d2h], eax
        mov dword ptr [ecx + 0d6h], edx
        mov eax, dword ptr [esp + 0ch]
        and eax, 07fffffffh
        mov dword ptr [esp + 010h], eax
        fld dword ptr [esp + 010h]
        fdiv dword ptr [esp + 04h]
        mov byte ptr [ecx + 0c1h], 01h
        fld1 
        fpatan 
        _emit 0dch
        _emit 0c0h
        fstp dword ptr [ecx + 0eah]
        ret 018h
    }
}
}
