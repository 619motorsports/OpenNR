#include "ogl_text_wrappers.h"
#include <Windows.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

const std::uint32_t ogl_probe_ansi_100679a8 = 0;
const std::uint32_t ogl_probe_wide_100679ac = 0;

const OglTextScope ogl_classify_scopes_100679b0[1] = {
    {-1, reinterpret_cast<const unsigned char*>(&classify_ogl_text_100624f9) + 0xf9,
         reinterpret_cast<const unsigned char*>(&classify_ogl_text_100624f9) + 0xfd},
};

// rend_ogl.dll 0x100624f9; includes all original inline SEH entries.
__declspec(naked) int __cdecl classify_ogl_text_100624f9(std::uint32_t, const char*, int, void*, std::uint32_t, std::uint32_t, int) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH -01h
        PUSH offset ogl_classify_scopes_100679b0
        PUSH offset ogl_exception_handler_10061aa8
        MOV EAX,FS:[00h]
        PUSH EAX
        MOV dword ptr FS:[00h],ESP
        SUB ESP,018h
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV dword ptr [EBP + -018h],ESP
        MOV EAX,[ogl_classify_mode_1017ab60]
        XOR EBX,EBX
        CMP EAX,EBX
        JNZ loc_10062568
        LEA EAX,[EBP + -01ch]
        PUSH EAX
        PUSH 01h
        POP ESI
        PUSH ESI
        PUSH offset ogl_probe_wide_100679ac
        PUSH ESI
        CALL dword ptr [GetStringTypeW]
        TEST EAX,EAX
        JZ loc_10062546
        MOV EAX,ESI
        JMP loc_10062563
    loc_10062546:
        LEA EAX,[EBP + -01ch]
        PUSH EAX
        PUSH ESI
        PUSH offset ogl_probe_ansi_100679a8
        PUSH ESI
        PUSH EBX
        CALL dword ptr [GetStringTypeA]
        TEST EAX,EAX
        JZ loc_1006262e
        PUSH 02h
        POP EAX
    loc_10062563:
        MOV [ogl_classify_mode_1017ab60],EAX
    loc_10062568:
        CMP EAX,02h
        JNZ loc_10062591
        MOV EAX,dword ptr [EBP + 01ch]
        CMP EAX,EBX
        JNZ loc_10062579
        MOV EAX,[ogl_locale_lcid_1017ab9c]
    loc_10062579:
        PUSH dword ptr [EBP + 014h]
        PUSH dword ptr [EBP + 010h]
        PUSH dword ptr [EBP + 0ch]
        PUSH dword ptr [EBP + 08h]
        PUSH EAX
        CALL dword ptr [GetStringTypeA]
        JMP loc_10062630
    loc_10062591:
        CMP EAX,01h
        JNZ loc_1006262e
        CMP dword ptr [EBP + 018h],EBX
        JNZ loc_100625a7
        MOV EAX,[ogl_locale_codepage_1017abac]
        MOV dword ptr [EBP + 018h],EAX
    loc_100625a7:
        PUSH EBX
        PUSH EBX
        PUSH dword ptr [EBP + 010h]
        PUSH dword ptr [EBP + 0ch]
        MOV EAX,dword ptr [EBP + 020h]
        NEG EAX
        SBB EAX,EAX
        AND EAX,08h
        INC EAX
        PUSH EAX
        PUSH dword ptr [EBP + 018h]
        CALL dword ptr [MultiByteToWideChar]
        MOV dword ptr [EBP + -020h],EAX
        CMP EAX,EBX
        JZ loc_1006262e
        MOV dword ptr [EBP + -04h],EBX
        LEA EDI,[EAX + EAX*01h]
        MOV EAX,EDI
        ADD EAX,03h
        AND AL,0fch
        CALL probe_ogl_stack_10059d80
        MOV dword ptr [EBP + -018h],ESP
        MOV ESI,ESP
        MOV dword ptr [EBP + -024h],ESI
        PUSH EDI
        PUSH EBX
        PUSH ESI
        CALL zero_ogl_memory_1005ffc0
        ADD ESP,0ch
        JMP loc_100625fd
        PUSH 01h
        POP EAX
        RET
        MOV ESP,dword ptr [EBP + -018h]
        XOR EBX,EBX
        XOR ESI,ESI
    loc_100625fd:
        OR dword ptr [EBP + -04h],0ffffffffh
        CMP ESI,EBX
        JZ loc_1006262e
        PUSH dword ptr [EBP + -020h]
        PUSH ESI
        PUSH dword ptr [EBP + 010h]
        PUSH dword ptr [EBP + 0ch]
        PUSH 01h
        PUSH dword ptr [EBP + 018h]
        CALL dword ptr [MultiByteToWideChar]
        CMP EAX,EBX
        JZ loc_1006262e
        PUSH dword ptr [EBP + 014h]
        PUSH EAX
        PUSH ESI
        PUSH dword ptr [EBP + 08h]
        CALL dword ptr [GetStringTypeW]
        JMP loc_10062630
    loc_1006262e:
        XOR EAX,EAX
    loc_10062630:
        LEA ESP,[EBP + -034h]
        MOV ECX,dword ptr [EBP + -010h]
        MOV dword ptr FS:[00h],ECX
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        RET
    }
}

}
