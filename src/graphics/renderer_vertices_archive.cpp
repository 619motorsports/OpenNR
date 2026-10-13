#include "renderer_vertices.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005e0be0. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall archive_vertex_list_005e0be0(void*, void*, Archive*) {
    __asm {
        PUSH ESI
        MOV ESI,dword ptr [ESP + 08h]
        PUSH ESI
        CALL archive_renderer_object_005e0300
        CMP EAX,01h
        JZ loc_005e0bf6
        XOR EAX,EAX
        POP ESI
        RET 04h
    loc_005e0bf6:
        LEA EAX,[ESP + 08h]
        PUSH 04h
        PUSH EAX
        MOV ECX,ESI
        MOV dword ptr [ESP + 010h],01h
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e0c14
        POP ESI
        RET 04h
    loc_005e0c14:
        MOV EAX,dword ptr [ESI + 05h]
        TEST EAX,EAX
        JNZ loc_005e0c28
        CMP dword ptr [ESP + 08h],01h
        JZ loc_005e0c28
        XOR EAX,EAX
        POP ESI
        RET 04h
    loc_005e0c28:
        MOV EAX,01h
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005e11f0. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall archive_plain_vertices_005e11f0(void*, void*, Archive*) {
    __asm {
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0ch]
        PUSH EDI
        PUSH ESI
        MOV EDI,ECX
        CALL archive_vertex_list_005e0be0
        MOV EBX,01h
        CMP EAX,EBX
        JZ loc_005e1210
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBX
        RET 04h
    loc_005e1210:
        LEA EAX,[ESP + 010h]
        PUSH 04h
        PUSH EAX
        MOV ECX,ESI
        MOV dword ptr [ESP + 018h],EBX
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e122c
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005e122c:
        MOV EAX,dword ptr [ESI + 05h]
        TEST EAX,EAX
        JNZ loc_005e1241
        CMP dword ptr [ESP + 010h],EBX
        JZ loc_005e1241
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBX
        RET 04h
    loc_005e1241:
        LEA EBX,[EDI + 070h]
        PUSH 04h
        PUSH EBX
        MOV ECX,ESI
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e1258
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005e1258:
        MOV EAX,dword ptr [EBX]
        CMP EAX,04098h
        JLE loc_005e1269
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBX
        RET 04h
    loc_005e1269:
        LEA ECX,[EAX*08h + 00h]
        LEA EDX,[EDI + 074h]
        PUSH ECX
        PUSH EDX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e1286
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005e1286:
        MOV EAX,dword ptr [EBX]
        LEA ECX,[EDI + 078h]
        SHL EAX,03h
        PUSH EAX
        PUSH ECX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e12a1
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005e12a1:
        MOV EDX,dword ptr [EBX]
        LEA EAX,[EDI + 07ch]
        SHL EDX,03h
        PUSH EDX
        PUSH EAX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e12bc
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005e12bc:
        MOV ECX,dword ptr [EBX]
        LEA EDX,[EDI + 080h]
        SHL ECX,03h
        PUSH ECX
        PUSH EDX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e12da
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005e12da:
        MOV EAX,dword ptr [EBX]
        LEA ECX,[EDI + 084h]
        SHL EAX,03h
        PUSH EAX
        PUSH ECX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e12f8
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005e12f8:
        MOV EDX,dword ptr [EBX]
        LEA EAX,[EDI + 088h]
        SHL EDX,03h
        PUSH EDX
        PUSH EAX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e1316
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005e1316:
        MOV ECX,dword ptr [EBX]
        LEA EDX,[EDI + 08ch]
        SHL ECX,03h
        PUSH ECX
        PUSH EDX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e1334
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005e1334:
        MOV EAX,dword ptr [EBX]
        LEA ECX,[EDI + 0ch]
        PUSH EAX
        PUSH ESI
        CALL archive_vertex_channels_005e0c40
        DEC EAX
        POP EDI
        NEG EAX
        SBB EAX,EAX
        POP ESI
        INC EAX
        POP EBX
        RET 04h
    }
}

// NR2003.exe 0x005e0c40. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall archive_vertex_channels_005e0c40(void*, void*, Archive*, std::uint32_t) {
    __asm {
        PUSH ECX
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 010h]
        PUSH EDI
        LEA EAX,[ESP + 0ch]
        MOV EBX,ECX
        PUSH 04h
        PUSH EAX
        MOV ECX,ESI
        MOV dword ptr [ESP + 014h],03h
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e0c6b
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0c6b:
        MOV EAX,dword ptr [ESI + 05h]
        TEST EAX,EAX
        JNZ loc_005e0c82
        CMP dword ptr [ESP + 0ch],03h
        JLE loc_005e0c82
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBX
        POP ECX
        RET 08h
    loc_005e0c82:
        MOV ECX,dword ptr [ESP + 018h]
        LEA EDX,[EBX + 04h]
        LEA EDI,[ECX*08h + 00h]
        MOV ECX,ESI
        PUSH EDI
        PUSH EDX
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0ca4
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0ca4:
        LEA EAX,[EBX + 08h]
        PUSH EDI
        PUSH EAX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0cbb
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0cbb:
        LEA ECX,[EBX + 0ch]
        PUSH EDI
        PUSH ECX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0cd2
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0cd2:
        LEA EDX,[EBX + 010h]
        PUSH EDI
        PUSH EDX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0ce9
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0ce9:
        CMP dword ptr [ESP + 0ch],03h
        JGE loc_005e0cf7
        MOV EAX,dword ptr [ESI + 05h]
        TEST EAX,EAX
        JZ loc_005e0d53
    loc_005e0cf7:
        LEA EAX,[EBX + 014h]
        PUSH EDI
        PUSH EAX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0d0e
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0d0e:
        LEA ECX,[EBX + 018h]
        PUSH EDI
        PUSH ECX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0d25
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0d25:
        LEA EDX,[EBX + 01ch]
        PUSH EDI
        PUSH EDX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0d3c
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0d3c:
        LEA EAX,[EBX + 020h]
        PUSH EDI
        PUSH EAX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0d53
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0d53:
        LEA ECX,[EBX + 024h]
        PUSH EDI
        PUSH ECX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0d6a
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0d6a:
        LEA EDX,[EBX + 028h]
        PUSH EDI
        PUSH EDX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0d81
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0d81:
        LEA EAX,[EBX + 02ch]
        PUSH EDI
        PUSH EAX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0d98
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0d98:
        LEA ECX,[EBX + 030h]
        PUSH EDI
        PUSH ECX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0daf
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0daf:
        LEA EDX,[EBX + 034h]
        PUSH EDI
        PUSH EDX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0dc6
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0dc6:
        LEA EAX,[EBX + 038h]
        PUSH EDI
        PUSH EAX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0ddd
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0ddd:
        LEA ECX,[EBX + 03ch]
        PUSH EDI
        PUSH ECX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0df4
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0df4:
        LEA EDX,[EBX + 040h]
        PUSH EDI
        PUSH EDX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0e0b
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0e0b:
        LEA EAX,[EBX + 044h]
        PUSH EDI
        PUSH EAX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0e22
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0e22:
        LEA ECX,[EBX + 048h]
        PUSH EDI
        PUSH ECX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0e39
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0e39:
        LEA EDX,[EBX + 04ch]
        PUSH EDI
        PUSH EDX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0e50
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0e50:
        LEA EAX,[EBX + 050h]
        PUSH EDI
        PUSH EAX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0e67
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0e67:
        LEA ECX,[EBX + 054h]
        PUSH EDI
        PUSH ECX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0e7e
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0e7e:
        LEA EDX,[EBX + 058h]
        PUSH EDI
        PUSH EDX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0e95
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0e95:
        LEA EAX,[EBX + 05ch]
        PUSH EDI
        PUSH EAX
        MOV ECX,ESI
        CALL Archive::transferPointer
        TEST EAX,EAX
        JNZ loc_005e0eac
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005e0eac:
        ADD EBX,060h
        PUSH EDI
        PUSH EBX
        MOV ECX,ESI
        CALL Archive::transferPointer
        NEG EAX
        SBB EAX,EAX
        POP EDI
        POP ESI
        POP EBX
        NEG EAX
        POP ECX
        RET 08h
    }
}

}
