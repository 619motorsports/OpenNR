#include "ogl_text_wrappers.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x1005ffc0. See docs/graphics.md.
__declspec(naked) void* __cdecl zero_ogl_memory_1005ffc0(void*, int, std::uint32_t) {
    __asm {
        MOV EDX,dword ptr [ESP + 0ch]
        MOV ECX,dword ptr [ESP + 04h]
        TEST EDX,EDX
        JZ loc_10060013
        XOR EAX,EAX
        MOV AL,byte ptr [ESP + 08h]
        PUSH EDI
        MOV EDI,ECX
        CMP EDX,04h
        JC loc_10060007
        NEG ECX
        AND ECX,03h
        JZ loc_1005ffe9
        SUB EDX,ECX
    loc_1005ffe3:
        MOV byte ptr [EDI],AL
        INC EDI
        DEC ECX
        JNZ loc_1005ffe3
    loc_1005ffe9:
        MOV ECX,EAX
        SHL EAX,08h
        ADD EAX,ECX
        MOV ECX,EAX
        SHL EAX,010h
        ADD EAX,ECX
        MOV ECX,EDX
        AND EDX,03h
        SHR ECX,02h
        JZ loc_10060007
        REP STOSD
        TEST EDX,EDX
        JZ loc_1006000d
    loc_10060007:
        MOV byte ptr [EDI],AL
        INC EDI
        DEC EDX
        JNZ loc_10060007
    loc_1006000d:
        MOV EAX,dword ptr [ESP + 08h]
        POP EDI
        RET
    loc_10060013:
        MOV EAX,dword ptr [ESP + 04h]
        RET
    }
}

}
