#include "ogl_perspective_view.h"
namespace nr::graphics {
// rend_ogl.dll 100043C0..1000442F. Preserve the original packet and instruction order.
__declspec(naked) void __fastcall set_ogl_perspective_frustum_100043c0(void*, void*, float, float, float, float, float, float) {
    __asm {
        fld dword ptr [esp + 04h]
        fmul qword ptr [ogl_initial_math_10065560]
        mov eax, dword ptr [esp + 0ch]
        mov edx, dword ptr [esp + 010h]
        mov dword ptr [ecx], eax
        mov dword ptr [ecx + 04h], edx
        fptan 
        fstp st(0)
        fmul dword ptr [esp + 0ch]
        fld dword ptr [esp + 08h]
        fdivr st, st(1)
        fld st(1)
        fchs 
        fld st(1)
        fchs 
        fld st(3)
        fsub st, st(2)
        fmul dword ptr [esp + 014h]
        fmul dword ptr [ogl_region_offset_scale_10065558]
        fld st(3)
        fsub st, st(2)
        fmul dword ptr [esp + 018h]
        fmul dword ptr [ogl_region_offset_scale_10065558]
        fstp dword ptr [esp + 0ch]
        fxch st(2)
        fsub st, st(2)
        fstp dword ptr [ecx + 08h]
        fxch st(3)
        fsub st, st(1)
        fstp dword ptr [ecx + 0ch]
        fstp st(0)
        fxch st(1)
        fsub dword ptr [esp + 0ch]
        fstp dword ptr [ecx + 010h]
        fsub dword ptr [esp + 0ch]
        fstp dword ptr [ecx + 014h]
        ret 018h
    }
}
// rend_ogl.dll 100049F0..10004A3E. Preserve the original packet and instruction order.
__declspec(naked) void* __fastcall set_ogl_perspective_orientation_100049f0(void*, void*, float, float, float) {
    __asm {
        fld dword ptr [ogl_perspective_angle_scale_100653f4]
        fmul dword ptr [esp + 04h]
        mov eax, dword ptr [esp + 0ch]
        mov edx, dword ptr [esp + 08h]
        push eax
        mov eax, dword ptr [esp + 08h]
        mov dword ptr [ecx + 02dh], 01h
        push edx
        fstp dword ptr [ecx + 095h]
        fld dword ptr [ogl_perspective_angle_scale_100653f4]
        fmul dword ptr [esp + 010h]
        add ecx, 031h
        push eax
        push ecx
        fstp dword ptr [ecx + 068h]
        fld dword ptr [ogl_perspective_angle_scale_100653f4]
        fmul dword ptr [esp + 01ch]
        fstp dword ptr [ecx + 06ch]
        call set_ogl_resource_rotation_10058300
        add esp, 010h
        ret 0ch
    }
}
}
