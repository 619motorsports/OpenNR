#include "ogl_heap_selector.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x10059db0. See docs/graphics.md.
__declspec(naked) int __cdecl compare_ogl_selector_prefix_10059db0(const char*, const char*, std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH EDI
        PUSH ESI
        PUSH EBX
        MOV ECX,dword ptr [EBP + 010h]
        JECXZ loc_10059de1
        MOV EBX,ECX
        MOV EDI,dword ptr [EBP + 08h]
        MOV ESI,EDI
        XOR EAX,EAX
        REPNE SCASB
        NEG ECX
        ADD ECX,EBX
        MOV EDI,ESI
        MOV ESI,dword ptr [EBP + 0ch]
        REPE CMPSB
        MOV AL,byte ptr [ESI - 01h]
        XOR ECX,ECX
        CMP AL,byte ptr [EDI - 01h]
        JA loc_10059ddf
        JZ loc_10059de1
        DEC ECX
        DEC ECX
    loc_10059ddf:
        NOT ECX
    loc_10059de1:
        MOV EAX,ECX
        POP EBX
        POP ESI
        POP EDI
        LEAVE
        _emit 0c3h
    }
}

// rend_ogl.dll 0x10059d00; the single-byte case uses the actual character entry +6.
// Register comparisons retain the original 38h opcodes, not equivalent compiler encodings.
__declspec(naked) const char* __cdecl find_ogl_substring_10059d00(const char*, const char*) {
    __asm {
        MOV ECX,dword ptr [ESP + 08h]
        PUSH EDI
        PUSH EBX
        PUSH ESI
        MOV DL,byte ptr [ECX]
        MOV EDI,dword ptr [ESP + 010h]
        TEST DL,DL
        JZ loc_10059d7a
        MOV DH,byte ptr [ECX + 01h]
        TEST DH,DH
        JZ loc_10059d67
    loc_10059d18:
        MOV ESI,EDI
        MOV ECX,dword ptr [ESP + 014h]
        MOV AL,byte ptr [EDI]
        INC ESI
        _emit 038h
        _emit 0d0h
        JZ loc_10059d3a
        TEST AL,AL
        JZ loc_10059d34
    loc_10059d29:
        MOV AL,byte ptr [ESI]
        INC ESI
    loc_10059d2c:
        _emit 038h
        _emit 0d0h
        JZ loc_10059d3a
        TEST AL,AL
        JNZ loc_10059d29
    loc_10059d34:
        POP ESI
        POP EBX
        POP EDI
        XOR EAX,EAX
        _emit 0c3h
    loc_10059d3a:
        MOV AL,byte ptr [ESI]
        INC ESI
        _emit 038h
        _emit 0f0h
        JNZ loc_10059d2c
        LEA EDI,[ESI - 01h]
    loc_10059d44:
        MOV AH,byte ptr [ECX + 02h]
        TEST AH,AH
        JZ loc_10059d73
        MOV AL,byte ptr [ESI]
        ADD ESI,02h
        _emit 038h
        _emit 0e0h
        JNZ loc_10059d18
        MOV AL,byte ptr [ECX + 03h]
        TEST AL,AL
        JZ loc_10059d73
        MOV AH,byte ptr [ESI - 01h]
        ADD ECX,02h
        _emit 038h
        _emit 0e0h
        JZ loc_10059d44
        JMP loc_10059d18
    loc_10059d67:
        XOR EAX,EAX
        POP ESI
        POP EBX
        POP EDI
        MOV AL,DL
        JMP find_ogl_character_1005c640 + 06h
    loc_10059d73:
        LEA EAX,[EDI - 01h]
        POP ESI
        POP EBX
        POP EDI
        _emit 0c3h
    loc_10059d7a:
        MOV EAX,EDI
        POP ESI
        POP EBX
        POP EDI
        _emit 0c3h
    }
}

}
