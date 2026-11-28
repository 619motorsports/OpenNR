#include "ogl_scene_lighting.h"
#include <Windows.h>
#include <GL/gl.h>
namespace nr::graphics {
const double ogl_scene_light_view_100674a0 = 1.0;

// rend_ogl.dll 1005B4B8, 22 bytes; published vectors and native x87 state.
__declspec(naked) void __cdecl classify_ogl_light_double_1005b4b8() {
    __asm {
    loc_1005b4b8:
        mov eax, dword ptr [esp + 08h]
    loc_1005b4bc:
        and eax, 07ff00000h
    loc_1005b4c1:
        cmp eax, 07ff00000h
    loc_1005b4c6:
        je loc_1005b4c9
    loc_1005b4c8:
        _emit 0c3h
    loc_1005b4c9:
        mov eax, dword ptr [esp + 08h]
    loc_1005b4cd:
        _emit 0c3h
    }
}
// rend_ogl.dll 1005B45C, 25 bytes; published vectors and native x87 state.
__declspec(naked) void __cdecl classify_ogl_light_nan_1005b45c() {
    __asm {
    loc_1005b45c:
        test eax, 080000h
    loc_1005b461:
        je loc_1005b469
    loc_1005b463:
        mov eax, 07h
    loc_1005b468:
        _emit 0c3h
    loc_1005b469:
        fadd qword ptr [ogl_scene_light_view_100674a0]
    loc_1005b46f:
        mov eax, 01h
    loc_1005b474:
        _emit 0c3h
    }
}
// rend_ogl.dll 1005B4DB, 42 bytes; published vectors and native x87 state.
__declspec(naked) void __cdecl exit_ogl_light_math_1005b4db() {
    __asm {
    loc_1005b4db:
        mov ax, word ptr [esp]
    loc_1005b4df:
        cmp ax, 027fh
    loc_1005b4e3:
        je loc_1005b503
    loc_1005b4e5:
        and ax, 020h
    loc_1005b4e9:
        je loc_1005b500
    loc_1005b4eb:
        wait
    loc_1005b4ec:
        fnstsw ax
    loc_1005b4ee:
        and ax, 020h
    loc_1005b4f2:
        je loc_1005b500
    loc_1005b4f4:
        mov eax, 08h
    loc_1005b4f9:
        call ogl_pow_unary_error_frame_1005b3e7
    loc_1005b4fe:
        pop edx
    loc_1005b4ff:
        _emit 0c3h
    loc_1005b500:
        fldcw word ptr [esp]
    loc_1005b503:
        pop edx
    loc_1005b504:
        _emit 0c3h
    }
}
}
