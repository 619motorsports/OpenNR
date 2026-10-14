#include "ogl_text_wrappers.h"
#include <Windows.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

const OglTextScope ogl_mapping_scopes_100679f8[2] = {
    {-1, reinterpret_cast<const unsigned char*>(&map_ogl_characters_10063234) + 0x110,
         reinterpret_cast<const unsigned char*>(&map_ogl_characters_10063234) + 0x114},
    {-1, reinterpret_cast<const unsigned char*>(&map_ogl_characters_10063234) + 0x1c4,
         reinterpret_cast<const unsigned char*>(&map_ogl_characters_10063234) + 0x1c8},
};

// rend_ogl.dll 0x10063234; includes all original inline SEH entries.
__declspec(naked) int __cdecl map_ogl_characters_10063234(std::uint32_t, std::uint32_t, const char*, int, void*, int, std::uint32_t, int) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH -01h
        PUSH offset ogl_mapping_scopes_100679f8
        PUSH offset ogl_exception_handler_10061aa8
        MOV EAX,FS:[00h]
        PUSH EAX
        MOV dword ptr FS:[00h],ESP
        SUB ESP,01ch
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV dword ptr [EBP + -018h],ESP
        XOR EDI,EDI
        CMP dword ptr [ogl_mapping_mode_1017abb4],EDI
        JNZ loc_100632aa
        PUSH EDI
        PUSH EDI
        PUSH 01h
        POP EBX
        PUSH EBX
        PUSH offset ogl_probe_wide_100679ac
        MOV ESI,0100h
        PUSH ESI
        PUSH EDI
        CALL dword ptr [LCMapStringW]
        TEST EAX,EAX
        JZ loc_10063288
        MOV dword ptr [ogl_mapping_mode_1017abb4],EBX
        JMP loc_100632aa
    loc_10063288:
        PUSH EDI
        PUSH EDI
        PUSH EBX
        PUSH offset ogl_probe_ansi_100679a8
        PUSH ESI
        PUSH EDI
        CALL dword ptr [LCMapStringA]
        TEST EAX,EAX
        JZ loc_100633c2
        MOV dword ptr [ogl_mapping_mode_1017abb4],02h
    loc_100632aa:
        CMP dword ptr [EBP + 014h],EDI
        JLE loc_100632bf
        PUSH dword ptr [EBP + 014h]
        PUSH dword ptr [EBP + 010h]
        CALL ogl_text_length_10063458
        POP ECX
        POP ECX
        MOV dword ptr [EBP + 014h],EAX
    loc_100632bf:
        MOV EAX,[ogl_mapping_mode_1017abb4]
        CMP EAX,02h
        JNZ loc_100632e6
        PUSH dword ptr [EBP + 01ch]
        PUSH dword ptr [EBP + 018h]
        PUSH dword ptr [EBP + 014h]
        PUSH dword ptr [EBP + 010h]
        PUSH dword ptr [EBP + 0ch]
        PUSH dword ptr [EBP + 08h]
        CALL dword ptr [LCMapStringA]
        JMP loc_100633c4
    loc_100632e6:
        CMP EAX,01h
        JNZ loc_100633c2
        CMP dword ptr [EBP + 020h],EDI
        JNZ loc_100632fc
        MOV EAX,[ogl_locale_codepage_1017abac]
        MOV dword ptr [EBP + 020h],EAX
    loc_100632fc:
        PUSH EDI
        PUSH EDI
        PUSH dword ptr [EBP + 014h]
        PUSH dword ptr [EBP + 010h]
        MOV EAX,dword ptr [EBP + 024h]
        NEG EAX
        SBB EAX,EAX
        AND EAX,08h
        INC EAX
        PUSH EAX
        PUSH dword ptr [EBP + 020h]
        CALL dword ptr [MultiByteToWideChar]
        MOV EBX,EAX
        MOV dword ptr [EBP + -01ch],EBX
        CMP EBX,EDI
        JZ loc_100633c2
        MOV dword ptr [EBP + -04h],EDI
        LEA EAX,[EBX + EBX*01h]
        ADD EAX,03h
        AND AL,0fch
        CALL probe_ogl_stack_10059d80
        MOV dword ptr [EBP + -018h],ESP
        MOV EAX,ESP
        MOV dword ptr [EBP + -024h],EAX
        OR dword ptr [EBP + -04h],0ffffffffh
        JMP loc_10063357
        PUSH 01h
        POP EAX
        RET
        MOV ESP,dword ptr [EBP + -018h]
        XOR EDI,EDI
        MOV dword ptr [EBP + -024h],EDI
        OR dword ptr [EBP + -04h],0ffffffffh
        MOV EBX,dword ptr [EBP + -01ch]
    loc_10063357:
        CMP dword ptr [EBP + -024h],EDI
        JZ loc_100633c2
        PUSH EBX
        PUSH dword ptr [EBP + -024h]
        PUSH dword ptr [EBP + 014h]
        PUSH dword ptr [EBP + 010h]
        PUSH 01h
        PUSH dword ptr [EBP + 020h]
        CALL dword ptr [MultiByteToWideChar]
        TEST EAX,EAX
        JZ loc_100633c2
        PUSH EDI
        PUSH EDI
        PUSH EBX
        PUSH dword ptr [EBP + -024h]
        PUSH dword ptr [EBP + 0ch]
        PUSH dword ptr [EBP + 08h]
        CALL dword ptr [LCMapStringW]
        MOV ESI,EAX
        MOV dword ptr [EBP + -028h],ESI
        CMP ESI,EDI
        JZ loc_100633c2
        TEST byte ptr [EBP + 0dh],04h
        JZ loc_100633d6
        CMP dword ptr [EBP + 01ch],EDI
        JZ loc_10063451
        CMP ESI,dword ptr [EBP + 01ch]
        JG loc_100633c2
        PUSH dword ptr [EBP + 01ch]
        PUSH dword ptr [EBP + 018h]
        PUSH EBX
        PUSH dword ptr [EBP + -024h]
        PUSH dword ptr [EBP + 0ch]
        PUSH dword ptr [EBP + 08h]
        CALL dword ptr [LCMapStringW]
        TEST EAX,EAX
        JNZ loc_10063451
    loc_100633c2:
        XOR EAX,EAX
    loc_100633c4:
        LEA ESP,[EBP + -038h]
        MOV ECX,dword ptr [EBP + -010h]
        MOV dword ptr FS:[00h],ECX
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        RET
    loc_100633d6:
        MOV dword ptr [EBP + -04h],01h
        LEA EAX,[ESI + ESI*01h]
        ADD EAX,03h
        AND AL,0fch
        CALL probe_ogl_stack_10059d80
        MOV dword ptr [EBP + -018h],ESP
        MOV EBX,ESP
        MOV dword ptr [EBP + -020h],EBX
        OR dword ptr [EBP + -04h],0ffffffffh
        JMP loc_1006340a
        PUSH 01h
        POP EAX
        RET
        MOV ESP,dword ptr [EBP + -018h]
        XOR EDI,EDI
        XOR EBX,EBX
        OR dword ptr [EBP + -04h],0ffffffffh
        MOV ESI,dword ptr [EBP + -028h]
    loc_1006340a:
        CMP EBX,EDI
        JZ loc_100633c2
        PUSH ESI
        PUSH EBX
        PUSH dword ptr [EBP + -01ch]
        PUSH dword ptr [EBP + -024h]
        PUSH dword ptr [EBP + 0ch]
        PUSH dword ptr [EBP + 08h]
        CALL dword ptr [LCMapStringW]
        TEST EAX,EAX
        JZ loc_100633c2
        CMP dword ptr [EBP + 01ch],EDI
        PUSH EDI
        PUSH EDI
        JNZ loc_10063431
        PUSH EDI
        PUSH EDI
        JMP loc_10063437
    loc_10063431:
        PUSH dword ptr [EBP + 01ch]
        PUSH dword ptr [EBP + 018h]
    loc_10063437:
        PUSH ESI
        PUSH EBX
        PUSH 0220h
        PUSH dword ptr [EBP + 020h]
        CALL dword ptr [WideCharToMultiByte]
        MOV ESI,EAX
        CMP ESI,EDI
        JZ loc_100633c2
    loc_10063451:
        MOV EAX,ESI
        JMP loc_100633c4
    }
}

}
