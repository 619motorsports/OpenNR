#include "main_surface_validation.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x007553fc. The caller passes exactly three entries.
MainSurfaceEntry main_surface_validation_table_007553fc[3] = {
    {0x424d4844, validate_main_surface_header_005ebb30},
    {0x434d4150, main_surface_reject_005ebbb0},
    {0x44415441, skip_main_surface_data_005ebce0},
};

// NR2003.exe 0x005eb9c0. See docs/graphics.md.
__declspec(naked) std::int32_t __cdecl skip_main_surface_005eb9c0(PapyFile*) {
    __asm {
        SUB ESP,01ch
        LEA EAX,[ESP]
        LEA ECX,[ESP + 04h]
        LEA EDX,[ESP + 020h]
        PUSH ESI
        MOV ESI,dword ptr [ESP + 024h]
        PUSH ESI
        PUSH EAX
        PUSH ECX
        PUSH EDX
        CALL piffPeekChunkHeader
        ADD ESP,010h
        TEST EAX,EAX
        JZ loc_005eba2b
        CMP dword ptr [ESP + 024h],0424d4150h
        JNZ loc_005eba2b
        PUSH ESI
        PUSH 03h
        LEA EAX,[ESP + 014h]
        PUSH offset main_surface_validation_table_007553fc
        PUSH EAX
        MOV byte ptr [ESP + 02ah],00h
        MOV byte ptr [ESP + 02bh],01h
        MOV dword ptr [ESP + 02ch],00h
        CALL piffParseContainer
        ADD ESP,010h
        TEST EAX,EAX
        JZ loc_005eba2b
        MOV AL,byte ptr [ESP + 01ah]
        TEST AL,AL
        JZ loc_005eba2b
        MOV EAX,01h
        POP ESI
        ADD ESP,01ch
        RET
    loc_005eba2b:
        XOR EAX,EAX
        POP ESI
        ADD ESP,01ch
        RET
    }
}

// NR2003.exe 0x005ebb30. See docs/graphics.md.
__declspec(naked) std::int32_t __cdecl validate_main_surface_header_005ebb30(void*, unsigned long, unsigned long, long, ::PapyFile*) {
    __asm {
        SUB ESP,08h
        LEA EAX,[ESP + 04h]
        LEA ECX,[ESP]
        LEA EDX,[ESP + 01ch]
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 024h]
        PUSH EDI
        PUSH EAX
        PUSH ECX
        PUSH EDX
        CALL piffReadChunkHeader
        ADD ESP,010h
        TEST EAX,EAX
        JZ loc_005ebb9f
        MOV EAX,dword ptr [ESP + 024h]
        MOV ECX,dword ptr [ESP + 018h]
        CMP EAX,ECX
        JNZ loc_005ebb9f
        MOV ECX,dword ptr [ESP + 08h]
        MOV EAX,dword ptr [ESP + 01ch]
        CMP ECX,EAX
        JNZ loc_005ebb9f
        MOV EAX,dword ptr [ESP + 020h]
        MOV ECX,dword ptr [ESP + 0ch]
        CMP ECX,EAX
        JNZ loc_005ebb9f
        CMP EAX,0eh
        JNZ loc_005ebb9f
        MOV ESI,dword ptr [ESP + 014h]
        PUSH EAX
        PUSH ESI
        PUSH EDI
        CALL _fileReadExact
        ADD ESP,0ch
        TEST EAX,EAX
        JZ loc_005ebb9f
        MOV EAX,01h
        POP EDI
        MOV byte ptr [ESI + 0eh],AL
        POP ESI
        ADD ESP,08h
        RET
    loc_005ebb9f:
        POP EDI
        XOR EAX,EAX
        POP ESI
        ADD ESP,08h
        RET
    }
}

// NR2003.exe 0x005ebce0. See docs/graphics.md.
__declspec(naked) std::int32_t __cdecl skip_main_surface_data_005ebce0(void*, unsigned long, unsigned long, long, ::PapyFile*) {
    __asm {
        SUB ESP,08h
        LEA EAX,[ESP]
        LEA ECX,[ESP + 04h]
        LEA EDX,[ESP + 01ch]
        PUSH ESI
        MOV ESI,dword ptr [ESP + 020h]
        PUSH ESI
        PUSH EAX
        PUSH ECX
        PUSH EDX
        CALL piffReadChunkHeader
        ADD ESP,010h
        TEST EAX,EAX
        JZ loc_005ebd37
        MOV EAX,dword ptr [ESP + 020h]
        MOV ECX,dword ptr [ESP + 014h]
        CMP EAX,ECX
        JNZ loc_005ebd37
        MOV EAX,dword ptr [ESP + 01ch]
        MOV ECX,dword ptr [ESP + 04h]
        CMP ECX,EAX
        JNZ loc_005ebd37
        MOV ECX,dword ptr [ESP + 08h]
        MOV EDX,dword ptr [ESP + 018h]
        CMP ECX,EDX
        JNZ loc_005ebd37
        PUSH EAX
        PUSH ESI
        CALL fileSeekFromCurrent
        ADD ESP,08h
        POP ESI
        ADD ESP,08h
        RET
    loc_005ebd37:
        XOR EAX,EAX
        POP ESI
        ADD ESP,08h
        RET
    }
}

}

