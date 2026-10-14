#include "ogl_text_wrappers.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x10063458; includes all original inline SEH entries.
__declspec(naked) std::uint32_t __cdecl ogl_text_length_10063458(const char*, std::uint32_t) {
    __asm {
        MOV EDX,dword ptr [ESP + 08h]
        MOV EAX,dword ptr [ESP + 04h]
        TEST EDX,EDX
        PUSH ESI
        LEA ECX,[EDX + -01h]
        JZ loc_10063475
    loc_10063468:
        CMP byte ptr [EAX],00h
        JZ loc_10063475
        INC EAX
        MOV ESI,ECX
        DEC ECX
        TEST ESI,ESI
        JNZ loc_10063468
    loc_10063475:
        CMP byte ptr [EAX],00h
        POP ESI
        JNZ loc_10063480
        SUB EAX,dword ptr [ESP + 04h]
        RET
    loc_10063480:
        MOV EAX,EDX
        RET
    }
}

}
