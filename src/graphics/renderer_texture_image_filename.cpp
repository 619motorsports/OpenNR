#include "renderer_texture_image.h"
#include "core/crt_strings.h"

using nr2003::core::find_last_character_006c5b20;

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

static const char texture_path_fallback_007553d4[] = "\\";
static const char texture_directory_fallback_007553d6[] = "\\";

// NR2003.exe 0x005e9740. See docs/graphics.md.
__declspec(naked) char* __cdecl read_texture_header_005e9740(PapyFile*, const char*, std::uint32_t) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        SUB ESP,0408h
        PUSH EAX
        CALL fileName
        ADD ESP,04h
        LEA EDX,[ESP + 04h]
    loc_005e9757:
        MOV CL,byte ptr [EAX]
        INC EAX
        MOV byte ptr [EDX],CL
        INC EDX
        TEST CL,CL
        JNZ loc_005e9757
        PUSH EBX
        PUSH ESI
        PUSH EDI
        LEA EDI,[ESP + 010h]
        OR ECX,0ffffffffh
        XOR EAX,EAX
        REPNE SCASB
        NOT ECX
        ADD ECX,-02h
        TEST ECX,ECX
        JLE loc_005e97b9
        CALL fileGetHomeDir
        MOV DL,byte ptr [ESP + 010h]
        XOR ECX,ECX
        TEST DL,DL
        JZ loc_005e97a9
        MOV EDX,EAX
        LEA EAX,[ESP + 010h]
        SUB EDX,EAX
    loc_005e978f:
        LEA EAX,[EDX + ECX*01h]
        MOV AL,byte ptr [ESP + EAX*01h + 010h]
        TEST AL,AL
        JZ loc_005e97a9
        CMP byte ptr [ESP + ECX*01h + 010h],AL
        JNZ loc_005e97a9
        MOV AL,byte ptr [ESP + ECX*01h + 011h]
        INC ECX
        TEST AL,AL
        JNZ loc_005e978f
    loc_005e97a9:
        CMP byte ptr [ESP + ECX*01h + 010h],05ch
        JNZ loc_005e97b1
        INC ECX
    loc_005e97b1:
        LEA ESI,[ESP + ECX*01h + 010h]
        TEST ESI,ESI
        JNZ loc_005e97be
    loc_005e97b9:
        MOV ESI,offset texture_path_fallback_007553d4
    loc_005e97be:
        MOV EDI,ESI
        OR ECX,0ffffffffh
        XOR EAX,EAX
        REPNE SCASB
        NOT ECX
        ADD ECX,0bh
        PUSH ECX
        LEA ECX,[ESP + 010h]
        PUSH ECX
        CALL _memAlloc
        ADD ESP,08h
        TEST EAX,EAX
        JZ loc_005e983f
        MOV EDX,dword ptr [ESP + 0ch]
        TEST EDX,EDX
        MOV EBX,EDX
        JZ loc_005e9833
        MOV EAX,ESI
        SUB EDX,ESI
    loc_005e97ec:
        MOV CL,byte ptr [EAX]
        MOV byte ptr [EDX + EAX*01h],CL
        INC EAX
        TEST CL,CL
        JNZ loc_005e97ec
        MOV EDX,dword ptr [ESP + 041ch]
        PUSH 07ch
        PUSH EDX
        CALL find_last_character_006c5b20
        ADD ESP,08h
        TEST EAX,EAX
        JZ loc_005e9833
        MOV EDI,EAX
        OR ECX,0ffffffffh
        XOR EAX,EAX
        REPNE SCASB
        NOT ECX
        SUB EDI,ECX
        MOV ESI,EDI
        MOV EDX,ECX
        MOV EDI,EBX
        OR ECX,0ffffffffh
        REPNE SCASB
        MOV ECX,EDX
        DEC EDI
        SHR ECX,02h
        REP MOVSD
        MOV ECX,EDX
        AND ECX,03h
        REP MOVSB
    loc_005e9833:
        POP EDI
        MOV EAX,EBX
        POP ESI
        POP EBX
        ADD ESP,0408h
        RET
    loc_005e983f:
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBX
        ADD ESP,0408h
        RET
    }
}

// NR2003.exe 0x005e9850. See docs/graphics.md.
__declspec(naked) void __fastcall prepare_texture_names_005e9850(void*, void*, PapyFile*, const char*) {
    __asm {
        SUB ESP,040ch
        PUSH EBX
        PUSH ESI
        MOV ESI,ECX
        XOR EBX,EBX
        PUSH EDI
        MOV dword ptr [ESP + 0ch],ESI
        MOV EAX,dword ptr [ESI + 010h]
        CMP EAX,EBX
        JZ loc_005e9871
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005e9871:
        MOV EAX,dword ptr [ESI + 014h]
        CMP EAX,EBX
        JZ loc_005e9881
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005e9881:
        MOV EAX,dword ptr [ESP + 041ch]
        MOV dword ptr [ESI + 010h],EBX
        PUSH EAX
        MOV dword ptr [ESI + 014h],EBX
        MOV dword ptr [ESP + 014h],EBX
        CALL fileName
        ADD ESP,04h
        LEA EDX,[ESP + 014h]
    loc_005e989f:
        MOV CL,byte ptr [EAX]
        INC EAX
        MOV byte ptr [EDX],CL
        INC EDX
        TEST CL,CL
        JNZ loc_005e989f
        LEA EDI,[ESP + 014h]
        OR ECX,0ffffffffh
        XOR EAX,EAX
        REPNE SCASB
        NOT ECX
        ADD ECX,-02h
        TEST ECX,ECX
        JLE loc_005e98fe
        CALL fileGetHomeDir
        MOV DL,byte ptr [ESP + 014h]
        XOR ECX,ECX
        TEST DL,DL
        JZ loc_005e98ee
        MOV EDX,EAX
        LEA EAX,[ESP + 014h]
        SUB EDX,EAX
    loc_005e98d4:
        LEA EAX,[EDX + ECX*01h]
        MOV AL,byte ptr [ESP + EAX*01h + 014h]
        TEST AL,AL
        JZ loc_005e98ee
        CMP byte ptr [ESP + ECX*01h + 014h],AL
        JNZ loc_005e98ee
        MOV AL,byte ptr [ESP + ECX*01h + 015h]
        INC ECX
        TEST AL,AL
        JNZ loc_005e98d4
    loc_005e98ee:
        CMP byte ptr [ESP + ECX*01h + 014h],05ch
        JNZ loc_005e98f6
        INC ECX
    loc_005e98f6:
        LEA ECX,[ESP + ECX*01h + 014h]
        MOV dword ptr [ESP + 010h],ECX
    loc_005e98fe:
        LEA EDI,[ESP + 014h]
        OR ECX,0ffffffffh
        XOR EAX,EAX
        PUSH EBP
        REPNE SCASB
        NOT ECX
        DEC ECX
        MOV EBP,ECX
        DEC EBP
        CMP EBP,EBX
        MOV EBX,dword ptr [ESP + 0424h]
        JLE loc_005e9969
        MOV EDI,EBX
        OR ECX,0ffffffffh
        REPNE SCASB
        NOT ECX
        DEC ECX
        PUSH 07ch
        MOV ESI,ECX
        PUSH EBX
        DEC ESI
        CALL find_last_character_006c5b20
        ADD ESP,08h
        TEST EAX,EAX
        JZ loc_005e993c
        SUB EAX,EBX
        DEC EAX
        MOV ESI,EAX
    loc_005e993c:
        TEST ESI,ESI
        JL loc_005e9951
        MOV DL,byte ptr [ESP + EBP*01h + 018h]
        MOV AL,byte ptr [ESI + EBX*01h]
        CMP DL,AL
        JNZ loc_005e9951
        DEC EBP
        DEC ESI
        TEST EBP,EBP
        JGE loc_005e993c
    loc_005e9951:
        TEST EBP,EBP
        JLE loc_005e9965
        MOV CL,byte ptr [ESP + EBP*01h + 018h]
        LEA EAX,[ESP + EBP*01h + 018h]
        CMP CL,05ch
        JNZ loc_005e9965
        MOV byte ptr [EAX],00h
    loc_005e9965:
        MOV ESI,dword ptr [ESP + 010h]
    loc_005e9969:
        MOV EBP,dword ptr [ESP + 014h]
        TEST EBP,EBP
        JNZ loc_005e997d
        MOV dword ptr [ESP + 014h],offset texture_directory_fallback_007553d6
        MOV EBP,dword ptr [ESP + 014h]
    loc_005e997d:
        MOV EDI,EBP
        OR ECX,0ffffffffh
        XOR EAX,EAX
        REPNE SCASB
        NOT ECX
        LEA EAX,[ESP + 010h]
        PUSH ECX
        PUSH EAX
        CALL _memAlloc
        MOV EDI,dword ptr [ESP + 018h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        MOV ECX,EBP
        AND EAX,EDI
        MOV dword ptr [ESI + 014h],EAX
        SUB EAX,EBP
        POP EBP
    loc_005e99a8:
        MOV DL,byte ptr [ECX]
        MOV byte ptr [EAX + ECX*01h],DL
        INC ECX
        TEST DL,DL
        JNZ loc_005e99a8
        MOV EDI,EBX
        OR ECX,0ffffffffh
        XOR EAX,EAX
        REPNE SCASB
        NOT ECX
        PUSH ECX
        LEA ECX,[ESP + 010h]
        PUSH ECX
        CALL _memAlloc
        MOV EDI,dword ptr [ESP + 014h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        MOV ECX,EBX
        AND EAX,EDI
        POP EDI
        MOV dword ptr [ESI + 010h],EAX
        SUB EAX,EBX
        POP ESI
        POP EBX
    loc_005e99df:
        MOV DL,byte ptr [ECX]
        MOV byte ptr [EAX + ECX*01h],DL
        INC ECX
        TEST DL,DL
        JNZ loc_005e99df
        ADD ESP,040ch
        RET 08h
    }
}

}

