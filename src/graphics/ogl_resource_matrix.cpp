#include "ogl_resource_constructor.h"

namespace nr::graphics {
// rend_ogl.dll 10058300, 195 bytes. Two incoming angle words are native scratch.
__declspec(naked) void* __cdecl set_ogl_resource_rotation_10058300(void*, float, float, float) {
    __asm {
        SUB ESP, 10h
        FLD DWORD PTR [ESP + 18h]
        FSINCOS
        FSTP DWORD PTR [ESP + 4]
        _emit 0d9h
        _emit 05ch
        _emit 024h
        _emit 000h
        FLD DWORD PTR [ESP + 1Ch]
        FSINCOS
        FSTP DWORD PTR [ESP + 8]
        FSTP DWORD PTR [ESP + 0Ch]
        FLD DWORD PTR [ESP + 20h]
        FSINCOS
        FSTP DWORD PTR [ESP + 1Ch]
        FSTP DWORD PTR [ESP + 18h]
        FLD DWORD PTR [ESP + 8]
        FMUL DWORD PTR [ESP + 4]
        MOV EAX, DWORD PTR [ESP + 14h]
        FSTP DWORD PTR [EAX]
        FLD DWORD PTR [ESP + 18h]
        FMUL DWORD PTR [ESP + 0Ch]
        FLD DWORD PTR [ESP + 4]
        FMUL ST, ST(1)
        FLD DWORD PTR [ESP + 1Ch]
        _emit 0d8h
        _emit 04ch
        _emit 024h
        _emit 000h
        FSUBP ST(1), ST
        FSTP DWORD PTR [EAX + 4]
        FLD DWORD PTR [ESP + 1Ch]
        FMUL DWORD PTR [ESP + 0Ch]
        FLD DWORD PTR [ESP + 4]
        FMUL ST, ST(1)
        FLD DWORD PTR [ESP + 18h]
        _emit 0d8h
        _emit 04ch
        _emit 024h
        _emit 000h
        FADDP ST(1), ST
        FSTP DWORD PTR [EAX + 8]
        FLD DWORD PTR [ESP + 8]
        _emit 0d8h
        _emit 04ch
        _emit 024h
        _emit 000h
        FSTP DWORD PTR [EAX + 0Ch]
        FXCH ST(1)
        _emit 0d8h
        _emit 04ch
        _emit 024h
        _emit 000h
        FLD DWORD PTR [ESP + 1Ch]
        FMUL DWORD PTR [ESP + 4]
        FADDP ST(1), ST
        FSTP DWORD PTR [EAX + 10h]
        _emit 0d8h
        _emit 04ch
        _emit 024h
        _emit 000h
        FLD DWORD PTR [ESP + 18h]
        FMUL DWORD PTR [ESP + 4]
        FSUBP ST(1), ST
        FSTP DWORD PTR [EAX + 14h]
        FLD DWORD PTR [ESP + 0Ch]
        FCHS
        FSTP DWORD PTR [EAX + 18h]
        FLD DWORD PTR [ESP + 18h]
        FMUL DWORD PTR [ESP + 8]
        FSTP DWORD PTR [EAX + 1Ch]
        FLD DWORD PTR [ESP + 1Ch]
        FMUL DWORD PTR [ESP + 8]
        FSTP DWORD PTR [EAX + 20h]
        ADD ESP, 10h
        RET
    }
}
}
