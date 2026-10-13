#include "renderer_appearance.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

static const char appearance_text_00754b80[] = "%sBase Texture:\n";
static const char appearance_text_00754b94[] = "%sDetail Texture:\n";
static const char appearance_text_00754ba8[] = "%sLight Map:\n";
static const char appearance_text_00754bb8[] = "%sBump Map:\n";
static const char appearance_text_00754bc8[] = "%sEnvironment Map:\n";
static const char appearance_text_00754bdc[] = "%sSpecular Map:\n";
static const char appearance_text_00754bf0[] = "%sMorph Texture:\n";
static const char appearance_text_00754c04[] = "%sambient = %f, %f, %f\n";
static const char appearance_text_00754c1c[] = "%sdiffuse = %f, %f, %f\n";
static const char appearance_text_00754c34[] = "%sspecular = %f, %f, %f\n";
static const char appearance_text_00754c50[] = "%sshinyness = %f\n";
static const char appearance_text_00754c64[] = "%sreflectivity = %f\n";
static const char appearance_text_00754c7c[] = "%sopacity = %f\n";
static const char appearance_text_00754c8c[] = "%senvmap_index = %f\n";
static const char appearance_text_00754ca4[] = "%sforced_bumpmap = %d\n";
static const char appearance_text_00754cbc[] = "%sEMBM_TexCoordScale = %f\n";
static const char appearance_text_00754cd8[] = "%sEMBM_NormalScale = %f\n";
static const char appearance_text_00754cf4[] = "%sEMBM_LuminosityScale = %f\n";

// NR2003.exe 0x005df260. See docs/graphics.md.
__declspec(naked) void __fastcall describe_appearance_005df260(void*, void*, void*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        AND ESP,0fffffff8h
        SUB ESP,08h
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [EBP + 08h]
        MOV ESI,ECX
        PUSH ESI
        PUSH EDI
        LEA ECX,[ESP + 014h]
        CALL begin_renderer_description_005d8b90
        MOV EAX,dword ptr [ESI + 0ch]
        TEST EAX,EAX
        JZ loc_005df29c
        LEA EAX,[EDI + 04h]
        PUSH EAX
        PUSH offset appearance_text_00754b80
        CALL renderer_diagnostic_006c75a5
        MOV ECX,dword ptr [ESI + 0ch]
        ADD ESP,08h
        MOV EDX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EDX + 0ch]
    loc_005df29c:
        MOV EAX,dword ptr [ESI + 010h]
        TEST EAX,EAX
        JZ loc_005df2bd
        LEA EAX,[EDI + 04h]
        PUSH EAX
        PUSH offset appearance_text_00754b94
        CALL renderer_diagnostic_006c75a5
        MOV ECX,dword ptr [ESI + 010h]
        ADD ESP,08h
        MOV EDX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EDX + 0ch]
    loc_005df2bd:
        MOV EAX,dword ptr [ESI + 014h]
        TEST EAX,EAX
        JZ loc_005df2de
        LEA EAX,[EDI + 04h]
        PUSH EAX
        PUSH offset appearance_text_00754ba8
        CALL renderer_diagnostic_006c75a5
        MOV ECX,dword ptr [ESI + 014h]
        ADD ESP,08h
        MOV EDX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EDX + 0ch]
    loc_005df2de:
        MOV EAX,dword ptr [ESI + 018h]
        TEST EAX,EAX
        JZ loc_005df2ff
        LEA EAX,[EDI + 04h]
        PUSH EAX
        PUSH offset appearance_text_00754bb8
        CALL renderer_diagnostic_006c75a5
        MOV ECX,dword ptr [ESI + 018h]
        ADD ESP,08h
        MOV EDX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EDX + 0ch]
    loc_005df2ff:
        MOV EAX,dword ptr [ESI + 01ch]
        TEST EAX,EAX
        JZ loc_005df320
        LEA EAX,[EDI + 04h]
        PUSH EAX
        PUSH offset appearance_text_00754bc8
        CALL renderer_diagnostic_006c75a5
        MOV ECX,dword ptr [ESI + 01ch]
        ADD ESP,08h
        MOV EDX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EDX + 0ch]
    loc_005df320:
        MOV EAX,dword ptr [ESI + 020h]
        TEST EAX,EAX
        JZ loc_005df341
        LEA EAX,[EDI + 04h]
        PUSH EAX
        PUSH offset appearance_text_00754bdc
        CALL renderer_diagnostic_006c75a5
        MOV ECX,dword ptr [ESI + 020h]
        ADD ESP,08h
        MOV EDX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EDX + 0ch]
    loc_005df341:
        MOV EAX,dword ptr [ESI + 024h]
        TEST EAX,EAX
        JZ loc_005df362
        LEA EAX,[EDI + 04h]
        PUSH EAX
        PUSH offset appearance_text_00754bf0
        CALL renderer_diagnostic_006c75a5
        MOV ECX,dword ptr [ESI + 024h]
        ADD ESP,08h
        MOV EDX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EDX + 0ch]
    loc_005df362:
        MOV EAX,dword ptr [ESI + 03ch]
        MOV ECX,dword ptr [ESI + 038h]
        MOV EDX,dword ptr [ESI + 034h]
        PUSH EAX
        MOV EAX,dword ptr [ESI + 030h]
        PUSH ECX
        MOV ECX,dword ptr [ESI + 02ch]
        PUSH EDX
        MOV EDX,dword ptr [ESI + 028h]
        PUSH EAX
        ADD EDI,04h
        PUSH ECX
        PUSH EDX
        PUSH EDI
        PUSH offset appearance_text_00754c04
        CALL renderer_diagnostic_006c75a5
        MOV EAX,dword ptr [ESI + 054h]
        MOV ECX,dword ptr [ESI + 050h]
        MOV EDX,dword ptr [ESI + 04ch]
        PUSH EAX
        MOV EAX,dword ptr [ESI + 048h]
        PUSH ECX
        MOV ECX,dword ptr [ESI + 044h]
        PUSH EDX
        MOV EDX,dword ptr [ESI + 040h]
        PUSH EAX
        PUSH ECX
        PUSH EDX
        PUSH EDI
        PUSH offset appearance_text_00754c1c
        CALL renderer_diagnostic_006c75a5
        MOV EAX,dword ptr [ESI + 06ch]
        MOV ECX,dword ptr [ESI + 068h]
        MOV EDX,dword ptr [ESI + 064h]
        ADD ESP,040h
        PUSH EAX
        MOV EAX,dword ptr [ESI + 060h]
        PUSH ECX
        MOV ECX,dword ptr [ESI + 05ch]
        PUSH EDX
        MOV EDX,dword ptr [ESI + 058h]
        PUSH EAX
        PUSH ECX
        PUSH EDX
        PUSH EDI
        PUSH offset appearance_text_00754c34
        CALL renderer_diagnostic_006c75a5
        MOV EAX,dword ptr [ESI + 074h]
        MOV ECX,dword ptr [ESI + 070h]
        PUSH EAX
        PUSH ECX
        PUSH EDI
        PUSH offset appearance_text_00754c50
        CALL renderer_diagnostic_006c75a5
        MOV EDX,dword ptr [ESI + 07ch]
        MOV EAX,dword ptr [ESI + 078h]
        PUSH EDX
        PUSH EAX
        PUSH EDI
        PUSH offset appearance_text_00754c64
        CALL renderer_diagnostic_006c75a5
        MOV ECX,dword ptr [ESI + 084h]
        MOV EDX,dword ptr [ESI + 080h]
        ADD ESP,040h
        PUSH ECX
        PUSH EDX
        PUSH EDI
        PUSH offset appearance_text_00754c7c
        CALL renderer_diagnostic_006c75a5
        MOV EAX,dword ptr [ESI + 08ch]
        PUSH EAX
        PUSH EDI
        PUSH offset appearance_text_00754c8c
        CALL renderer_diagnostic_006c75a5
        XOR ECX,ECX
        MOV CL,byte ptr [ESI + 09ch]
        PUSH ECX
        PUSH EDI
        PUSH offset appearance_text_00754ca4
        CALL renderer_diagnostic_006c75a5
        FLD float ptr [ESI + 090h]
        FSTP double ptr [ESP + 020h]
        ADD ESP,020h
        PUSH EDI
        PUSH offset appearance_text_00754cbc
        CALL renderer_diagnostic_006c75a5
        FLD float ptr [ESI + 094h]
        ADD ESP,08h
        FSTP double ptr [ESP]
        PUSH EDI
        PUSH offset appearance_text_00754cd8
        CALL renderer_diagnostic_006c75a5
        FLD float ptr [ESI + 098h]
        ADD ESP,08h
        FSTP double ptr [ESP]
        PUSH EDI
        PUSH offset appearance_text_00754cf4
        CALL renderer_diagnostic_006c75a5
        ADD ESP,010h
        LEA ECX,[ESP + 0ch]
        CALL end_renderer_description_005d8be0
        POP EDI
        POP ESI
        MOV ESP,EBP
        POP EBP
        RET 04h
    }
}

// NR2003.exe 0x005df4a0. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall query_appearance_005df4a0(void*, void*, void*) {
    __asm {
        PUSH ESI
        MOV ESI,dword ptr [ESP + 08h]
        PUSH EDI
        MOV EDI,ECX
        MOV EAX,dword ptr [ESI]
        PUSH EDI
        MOV ECX,ESI
        CALL dword ptr [EAX + 08h]
        TEST EAX,EAX
        JNZ loc_005df527
        MOV ECX,dword ptr [EDI + 0ch]
        TEST ECX,ECX
        JZ loc_005df4c5
        MOV EDX,dword ptr [ECX]
        PUSH ESI
        CALL dword ptr [EDX + 010h]
        TEST EAX,EAX
        JNZ loc_005df527
    loc_005df4c5:
        MOV ECX,dword ptr [EDI + 010h]
        TEST ECX,ECX
        JZ loc_005df4d6
        MOV EAX,dword ptr [ECX]
        PUSH ESI
        CALL dword ptr [EAX + 010h]
        TEST EAX,EAX
        JNZ loc_005df527
    loc_005df4d6:
        MOV ECX,dword ptr [EDI + 014h]
        TEST ECX,ECX
        JZ loc_005df4e7
        MOV EDX,dword ptr [ECX]
        PUSH ESI
        CALL dword ptr [EDX + 010h]
        TEST EAX,EAX
        JNZ loc_005df527
    loc_005df4e7:
        MOV ECX,dword ptr [EDI + 018h]
        TEST ECX,ECX
        JZ loc_005df4f8
        MOV EAX,dword ptr [ECX]
        PUSH ESI
        CALL dword ptr [EAX + 010h]
        TEST EAX,EAX
        JNZ loc_005df527
    loc_005df4f8:
        MOV ECX,dword ptr [EDI + 01ch]
        TEST ECX,ECX
        JZ loc_005df509
        MOV EDX,dword ptr [ECX]
        PUSH ESI
        CALL dword ptr [EDX + 010h]
        TEST EAX,EAX
        JNZ loc_005df527
    loc_005df509:
        MOV ECX,dword ptr [EDI + 020h]
        TEST ECX,ECX
        JZ loc_005df51a
        MOV EAX,dword ptr [ECX]
        PUSH ESI
        CALL dword ptr [EAX + 010h]
        TEST EAX,EAX
        JNZ loc_005df527
    loc_005df51a:
        MOV ECX,dword ptr [EDI + 024h]
        TEST ECX,ECX
        JZ loc_005df527
        MOV EDX,dword ptr [ECX]
        PUSH ESI
        CALL dword ptr [EDX + 010h]
    loc_005df527:
        POP EDI
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005df530. See docs/graphics.md.
__declspec(naked) void* __fastcall copy_appearance_graph_005df530(void*, void*, void*) {
    __asm {
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0ch]
        MOV EBX,ECX
        PUSH EBX
        MOV ECX,ESI
        MOV EAX,dword ptr [ESI]
        CALL dword ptr [EAX + 0ch]
        TEST EAX,EAX
        JNZ loc_005df57b
        PUSH EDI
        CALL create_appearance_005d8770
        MOV EDI,EAX
        TEST EDI,EDI
        JZ loc_005df578
        PUSH ESI
        PUSH EDI
        MOV ECX,EBX
        CALL copy_appearance_data_005df0b0
        TEST AL,AL
        PUSH EDI
        JNZ loc_005df570
        CALL PersistentObject::release
        ADD ESP,04h
        XOR EDI,EDI
        MOV EAX,EDI
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005df570:
        MOV EDX,dword ptr [ESI]
        PUSH EBX
        MOV ECX,ESI
        CALL dword ptr [EDX + 08h]
    loc_005df578:
        MOV EAX,EDI
        POP EDI
    loc_005df57b:
        POP ESI
        POP EBX
        RET 04h
    }
}

// NR2003.exe 0x005df0b0. See docs/graphics.md.
__declspec(naked) bool __fastcall copy_appearance_data_005df0b0(void*, void*, void*, void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 08h]
        PUSH EBX
        PUSH EBP
        MOV EBP,dword ptr [ESP + 0ch]
        PUSH EAX
        PUSH EBP
        MOV EBX,ECX
        CALL copy_renderer_object_data_005d8cf0
        TEST AL,AL
        MOV byte ptr [ESP + 0ch],AL
        JZ loc_005df252
        PUSH ESI
        PUSH EDI
        LEA ESI,[EBX + 028h]
        LEA EDI,[EBP + 028h]
        MOV ECX,06h
        rep movsd
        LEA ESI,[EBX + 040h]
        LEA EDI,[EBP + 040h]
        MOV ECX,06h
        rep movsd
        LEA ESI,[EBX + 058h]
        LEA EDI,[EBP + 058h]
        MOV ECX,06h
        rep movsd
        MOV ECX,dword ptr [EBX + 070h]
        MOV ESI,dword ptr [ESP + 018h]
        MOV dword ptr [EBP + 070h],ECX
        MOV EDX,dword ptr [EBX + 074h]
        MOV dword ptr [EBP + 074h],EDX
        MOV EAX,dword ptr [EBX + 078h]
        MOV dword ptr [EBP + 078h],EAX
        MOV ECX,dword ptr [EBX + 07ch]
        MOV dword ptr [EBP + 07ch],ECX
        MOV EDX,dword ptr [EBX + 080h]
        MOV dword ptr [EBP + 080h],EDX
        MOV EAX,dword ptr [EBX + 084h]
        MOV dword ptr [EBP + 084h],EAX
        MOV ECX,dword ptr [EBX + 088h]
        MOV dword ptr [EBP + 088h],ECX
        MOV ECX,dword ptr [EBX + 0ch]
        TEST ECX,ECX
        JZ loc_005df150
        MOV EDX,dword ptr [ECX]
        PUSH ESI
        CALL dword ptr [EDX + 014h]
        TEST EAX,EAX
        MOV dword ptr [EBP + 0ch],EAX
        JNZ loc_005df150
        MOV byte ptr [ESP + 014h],AL
    loc_005df150:
        MOV ECX,dword ptr [EBX + 010h]
        TEST ECX,ECX
        JZ loc_005df170
        MOV AL,byte ptr [ESP + 014h]
        TEST AL,AL
        JZ loc_005df170
        MOV EAX,dword ptr [ECX]
        PUSH ESI
        CALL dword ptr [EAX + 014h]
        TEST EAX,EAX
        MOV dword ptr [EBP + 010h],EAX
        JNZ loc_005df170
        MOV byte ptr [ESP + 014h],AL
    loc_005df170:
        MOV ECX,dword ptr [EBX + 014h]
        TEST ECX,ECX
        JZ loc_005df190
        MOV AL,byte ptr [ESP + 014h]
        TEST AL,AL
        JZ loc_005df190
        MOV EDX,dword ptr [ECX]
        PUSH ESI
        CALL dword ptr [EDX + 014h]
        TEST EAX,EAX
        MOV dword ptr [EBP + 014h],EAX
        JNZ loc_005df190
        MOV byte ptr [ESP + 014h],AL
    loc_005df190:
        MOV ECX,dword ptr [EBX + 018h]
        TEST ECX,ECX
        JZ loc_005df1b0
        MOV AL,byte ptr [ESP + 014h]
        TEST AL,AL
        JZ loc_005df1b0
        MOV EAX,dword ptr [ECX]
        PUSH ESI
        CALL dword ptr [EAX + 014h]
        TEST EAX,EAX
        MOV dword ptr [EBP + 018h],EAX
        JNZ loc_005df1b0
        MOV byte ptr [ESP + 014h],AL
    loc_005df1b0:
        MOV ECX,dword ptr [EBX + 01ch]
        TEST ECX,ECX
        JZ loc_005df1d0
        MOV AL,byte ptr [ESP + 014h]
        TEST AL,AL
        JZ loc_005df1d0
        MOV EDX,dword ptr [ECX]
        PUSH ESI
        CALL dword ptr [EDX + 014h]
        TEST EAX,EAX
        MOV dword ptr [EBP + 01ch],EAX
        JNZ loc_005df1d0
        MOV byte ptr [ESP + 014h],AL
    loc_005df1d0:
        MOV ECX,dword ptr [EBX + 020h]
        TEST ECX,ECX
        JZ loc_005df1f0
        MOV AL,byte ptr [ESP + 014h]
        TEST AL,AL
        JZ loc_005df1f0
        MOV EAX,dword ptr [ECX]
        PUSH ESI
        CALL dword ptr [EAX + 014h]
        TEST EAX,EAX
        MOV dword ptr [EBP + 020h],EAX
        JNZ loc_005df1f0
        MOV byte ptr [ESP + 014h],AL
    loc_005df1f0:
        MOV ECX,dword ptr [EBX + 024h]
        TEST ECX,ECX
        JZ loc_005df210
        MOV AL,byte ptr [ESP + 014h]
        TEST AL,AL
        JZ loc_005df210
        MOV EDX,dword ptr [ECX]
        PUSH ESI
        CALL dword ptr [EDX + 014h]
        TEST EAX,EAX
        MOV dword ptr [EBP + 024h],EAX
        JNZ loc_005df210
        MOV byte ptr [ESP + 014h],AL
    loc_005df210:
        MOV EAX,dword ptr [EBX + 08ch]
        POP EDI
        MOV dword ptr [EBP + 08ch],EAX
        MOV ECX,dword ptr [EBX + 090h]
        MOV dword ptr [EBP + 090h],ECX
        MOV EDX,dword ptr [EBX + 094h]
        MOV dword ptr [EBP + 094h],EDX
        MOV EAX,dword ptr [EBX + 098h]
        MOV dword ptr [EBP + 098h],EAX
        MOV CL,byte ptr [EBX + 09ch]
        MOV AL,byte ptr [ESP + 010h]
        MOV byte ptr [EBP + 09ch],CL
        POP ESI
    loc_005df252:
        POP EBP
        POP EBX
        RET 08h
    }
}

}
