#include "ogl_text_wrappers.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x10059d80. See docs/graphics.md.
__declspec(naked) void __cdecl probe_ogl_stack_10059d80() {
    __asm {
        PUSH ECX
        CMP EAX,01000h
        LEA ECX,[ESP + 08h]
        JC loc_10059da0
    loc_10059d8c:
        SUB ECX,01000h
        SUB EAX,01000h
        TEST dword ptr [ECX],EAX
        CMP EAX,01000h
        JNC loc_10059d8c
    loc_10059da0:
        SUB ECX,EAX
        MOV EAX,ESP
        TEST dword ptr [ECX],EAX
        MOV ESP,ECX
        MOV ECX,dword ptr [EAX]
        MOV EAX,dword ptr [EAX + 04h]
        PUSH EAX
        _emit 0c3h
    }
}

}
