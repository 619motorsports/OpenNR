#include "renderer_vertices.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

static const char plain_vertices_count_text_00754ac0[] = "%snum_vertices = %d\n";

// NR2003.exe 0x005da2c0. See docs/graphics.md.
__declspec(naked) bool __fastcall copy_vertex_channels_005da2c0(void*, void*, void*, void*, std::uint32_t) {
    __asm {
        PUSH ECX
        PUSH EBX
        MOV EBX,dword ptr [ESP + 014h]
        PUSH EBP
        MOV EBP,ECX
        PUSH ESI
        PUSH EDI
        MOV EAX,dword ptr [EBP + 04h]
        MOV byte ptr [ESP + 013h],01h
        TEST EAX,EAX
        JZ loc_005da31d
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 04h],EAX
        JZ loc_005da318
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 04h]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da31d
    loc_005da318:
        MOV byte ptr [ESP + 013h],00h
    loc_005da31d:
        MOV EAX,dword ptr [EBP + 08h]
        TEST EAX,EAX
        JZ loc_005da36a
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 08h],EAX
        JZ loc_005da365
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 08h]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da36a
    loc_005da365:
        MOV byte ptr [ESP + 013h],00h
    loc_005da36a:
        MOV EAX,dword ptr [EBP + 0ch]
        TEST EAX,EAX
        JZ loc_005da3b7
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 0ch],EAX
        JZ loc_005da3b2
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 0ch]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da3b7
    loc_005da3b2:
        MOV byte ptr [ESP + 013h],00h
    loc_005da3b7:
        MOV EAX,dword ptr [EBP + 010h]
        TEST EAX,EAX
        JZ loc_005da404
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 010h],EAX
        JZ loc_005da3ff
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 010h]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da404
    loc_005da3ff:
        MOV byte ptr [ESP + 013h],00h
    loc_005da404:
        MOV EAX,dword ptr [EBP + 014h]
        TEST EAX,EAX
        JZ loc_005da451
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 014h],EAX
        JZ loc_005da44c
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 014h]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da451
    loc_005da44c:
        MOV byte ptr [ESP + 013h],00h
    loc_005da451:
        MOV EAX,dword ptr [EBP + 018h]
        TEST EAX,EAX
        JZ loc_005da49e
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 018h],EAX
        JZ loc_005da499
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 018h]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da49e
    loc_005da499:
        MOV byte ptr [ESP + 013h],00h
    loc_005da49e:
        MOV EAX,dword ptr [EBP + 01ch]
        TEST EAX,EAX
        JZ loc_005da4eb
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 01ch],EAX
        JZ loc_005da4e6
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 01ch]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da4eb
    loc_005da4e6:
        MOV byte ptr [ESP + 013h],00h
    loc_005da4eb:
        MOV EAX,dword ptr [EBP + 020h]
        TEST EAX,EAX
        JZ loc_005da538
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 020h],EAX
        JZ loc_005da533
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 020h]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da538
    loc_005da533:
        MOV byte ptr [ESP + 013h],00h
    loc_005da538:
        MOV EAX,dword ptr [EBP + 024h]
        TEST EAX,EAX
        JZ loc_005da585
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 024h],EAX
        JZ loc_005da580
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 024h]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da585
    loc_005da580:
        MOV byte ptr [ESP + 013h],00h
    loc_005da585:
        MOV EAX,dword ptr [EBP + 028h]
        TEST EAX,EAX
        JZ loc_005da5d2
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 028h],EAX
        JZ loc_005da5cd
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 028h]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da5d2
    loc_005da5cd:
        MOV byte ptr [ESP + 013h],00h
    loc_005da5d2:
        MOV EAX,dword ptr [EBP + 02ch]
        TEST EAX,EAX
        JZ loc_005da61f
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 02ch],EAX
        JZ loc_005da61a
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 02ch]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da61f
    loc_005da61a:
        MOV byte ptr [ESP + 013h],00h
    loc_005da61f:
        MOV EAX,dword ptr [EBP + 030h]
        TEST EAX,EAX
        JZ loc_005da66c
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 030h],EAX
        JZ loc_005da667
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 030h]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da66c
    loc_005da667:
        MOV byte ptr [ESP + 013h],00h
    loc_005da66c:
        MOV EAX,dword ptr [EBP + 034h]
        TEST EAX,EAX
        JZ loc_005da6b9
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 034h],EAX
        JZ loc_005da6b4
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 034h]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da6b9
    loc_005da6b4:
        MOV byte ptr [ESP + 013h],00h
    loc_005da6b9:
        MOV EAX,dword ptr [EBP + 038h]
        TEST EAX,EAX
        JZ loc_005da706
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 038h],EAX
        JZ loc_005da701
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 038h]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da706
    loc_005da701:
        MOV byte ptr [ESP + 013h],00h
    loc_005da706:
        MOV EAX,dword ptr [EBP + 03ch]
        TEST EAX,EAX
        JZ loc_005da753
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 03ch],EAX
        JZ loc_005da74e
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 03ch]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da753
    loc_005da74e:
        MOV byte ptr [ESP + 013h],00h
    loc_005da753:
        MOV EAX,dword ptr [EBP + 040h]
        TEST EAX,EAX
        JZ loc_005da7a0
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 040h],EAX
        JZ loc_005da79b
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 040h]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da7a0
    loc_005da79b:
        MOV byte ptr [ESP + 013h],00h
    loc_005da7a0:
        MOV EAX,dword ptr [EBP + 044h]
        TEST EAX,EAX
        JZ loc_005da7ed
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 044h],EAX
        JZ loc_005da7e8
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 044h]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da7ed
    loc_005da7e8:
        MOV byte ptr [ESP + 013h],00h
    loc_005da7ed:
        MOV EAX,dword ptr [EBP + 048h]
        TEST EAX,EAX
        JZ loc_005da83a
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 048h],EAX
        JZ loc_005da835
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 048h]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da83a
    loc_005da835:
        MOV byte ptr [ESP + 013h],00h
    loc_005da83a:
        MOV EAX,dword ptr [EBP + 04ch]
        TEST EAX,EAX
        JZ loc_005da887
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 04ch],EAX
        JZ loc_005da882
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 04ch]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da887
    loc_005da882:
        MOV byte ptr [ESP + 013h],00h
    loc_005da887:
        MOV EAX,dword ptr [EBP + 050h]
        TEST EAX,EAX
        JZ loc_005da8d4
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 050h],EAX
        JZ loc_005da8cf
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 050h]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da8d4
    loc_005da8cf:
        MOV byte ptr [ESP + 013h],00h
    loc_005da8d4:
        MOV EAX,dword ptr [EBP + 054h]
        TEST EAX,EAX
        JZ loc_005da921
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 054h],EAX
        JZ loc_005da91c
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 054h]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da921
    loc_005da91c:
        MOV byte ptr [ESP + 013h],00h
    loc_005da921:
        MOV EAX,dword ptr [EBP + 058h]
        TEST EAX,EAX
        JZ loc_005da96e
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 058h],EAX
        JZ loc_005da969
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 058h]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da96e
    loc_005da969:
        MOV byte ptr [ESP + 013h],00h
    loc_005da96e:
        MOV EAX,dword ptr [EBP + 05ch]
        TEST EAX,EAX
        JZ loc_005da9bb
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 05ch],EAX
        JZ loc_005da9b6
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 05ch]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005da9bb
    loc_005da9b6:
        MOV byte ptr [ESP + 013h],00h
    loc_005da9bb:
        MOV EAX,dword ptr [EBP + 060h]
        TEST EAX,EAX
        JZ loc_005daa01
        LEA ESI,[EBX*08h + 00h]
        LEA EAX,[ESP + 020h]
        PUSH ESI
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 028h]
        MOV ECX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 060h],EAX
        JZ loc_005daa0d
        MOV ECX,ESI
        MOV ESI,dword ptr [EBP + 060h]
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
    loc_005daa01:
        MOV AL,byte ptr [ESP + 013h]
        POP EDI
        POP ESI
        POP EBP
        POP EBX
        POP ECX
        RET 0ch
    loc_005daa0d:
        POP EDI
        POP ESI
        POP EBP
        XOR AL,AL
        POP EBX
        POP ECX
        RET 0ch
    }
}

// NR2003.exe 0x005dad60. See docs/graphics.md.
__declspec(naked) bool __fastcall copy_plain_vertices_data_005dad60(void*, void*, void*, void*) {
    __asm {
        PUSH EBX
        MOV EBX,dword ptr [ESP + 08h]
        PUSH EBP
        PUSH ESI
        MOV ESI,dword ptr [ESP + 014h]
        PUSH EDI
        PUSH ESI
        PUSH EBX
        MOV EBP,ECX
        CALL copy_renderer_object_data_005d8cf0
        TEST AL,AL
        JZ loc_005daf8c
        MOV EAX,dword ptr [EBP + 070h]
        LEA EDX,[EBX + 0ch]
        MOV dword ptr [EBX + 070h],EAX
        MOV ECX,dword ptr [EBP + 070h]
        PUSH ECX
        PUSH ESI
        PUSH EDX
        LEA ECX,[EBP + 0ch]
        CALL copy_vertex_channels_005da2c0
        MOV ECX,dword ptr [EBP + 074h]
        MOV byte ptr [ESP + 018h],AL
        TEST ECX,ECX
        JZ loc_005dadd6
        TEST AL,AL
        JZ loc_005dadd6
        MOV EAX,dword ptr [EBP + 070h]
        PUSH EAX
        CALL allocate_vertex_channel_005da010
        ADD ESP,04h
        MOV dword ptr [EBX + 074h],EAX
        TEST EAX,EAX
        JZ loc_005dadd1
        MOV ECX,dword ptr [EBP + 070h]
        MOV ESI,dword ptr [EBP + 074h]
        SHL ECX,03h
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005dadd6
    loc_005dadd1:
        MOV byte ptr [ESP + 018h],00h
    loc_005dadd6:
        MOV EAX,dword ptr [EBP + 078h]
        TEST EAX,EAX
        JZ loc_005dae18
        MOV AL,byte ptr [ESP + 018h]
        TEST AL,AL
        JZ loc_005dae18
        MOV EAX,dword ptr [EBP + 070h]
        PUSH EAX
        CALL allocate_vertex_channel_005da010
        ADD ESP,04h
        MOV dword ptr [EBX + 078h],EAX
        TEST EAX,EAX
        JZ loc_005dae13
        MOV ECX,dword ptr [EBP + 070h]
        MOV ESI,dword ptr [EBP + 078h]
        SHL ECX,03h
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005dae18
    loc_005dae13:
        MOV byte ptr [ESP + 018h],00h
    loc_005dae18:
        MOV EAX,dword ptr [EBP + 07ch]
        TEST EAX,EAX
        JZ loc_005dae5a
        MOV AL,byte ptr [ESP + 018h]
        TEST AL,AL
        JZ loc_005dae5a
        MOV EAX,dword ptr [EBP + 070h]
        PUSH EAX
        CALL allocate_vertex_channel_005da010
        ADD ESP,04h
        MOV dword ptr [EBX + 07ch],EAX
        TEST EAX,EAX
        JZ loc_005dae55
        MOV ECX,dword ptr [EBP + 070h]
        MOV ESI,dword ptr [EBP + 07ch]
        SHL ECX,03h
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005dae5a
    loc_005dae55:
        MOV byte ptr [ESP + 018h],00h
    loc_005dae5a:
        MOV EAX,dword ptr [EBP + 080h]
        TEST EAX,EAX
        JZ loc_005daea5
        MOV AL,byte ptr [ESP + 018h]
        TEST AL,AL
        JZ loc_005daea5
        MOV EAX,dword ptr [EBP + 070h]
        PUSH EAX
        CALL allocate_vertex_channel_005da010
        ADD ESP,04h
        MOV dword ptr [EBX + 080h],EAX
        TEST EAX,EAX
        JZ loc_005daea0
        MOV ECX,dword ptr [EBP + 070h]
        MOV ESI,dword ptr [EBP + 080h]
        SHL ECX,03h
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005daea5
    loc_005daea0:
        MOV byte ptr [ESP + 018h],00h
    loc_005daea5:
        MOV EAX,dword ptr [EBP + 084h]
        TEST EAX,EAX
        JZ loc_005daef0
        MOV AL,byte ptr [ESP + 018h]
        TEST AL,AL
        JZ loc_005daef0
        MOV EAX,dword ptr [EBP + 070h]
        PUSH EAX
        CALL allocate_vertex_channel_005da010
        ADD ESP,04h
        MOV dword ptr [EBX + 084h],EAX
        TEST EAX,EAX
        JZ loc_005daeeb
        MOV ECX,dword ptr [EBP + 070h]
        MOV ESI,dword ptr [EBP + 084h]
        SHL ECX,03h
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005daef0
    loc_005daeeb:
        MOV byte ptr [ESP + 018h],00h
    loc_005daef0:
        MOV EAX,dword ptr [EBP + 088h]
        TEST EAX,EAX
        JZ loc_005daf3b
        MOV AL,byte ptr [ESP + 018h]
        TEST AL,AL
        JZ loc_005daf3b
        MOV EAX,dword ptr [EBP + 070h]
        PUSH EAX
        CALL allocate_vertex_channel_005da010
        ADD ESP,04h
        MOV dword ptr [EBX + 088h],EAX
        TEST EAX,EAX
        JZ loc_005daf36
        MOV ECX,dword ptr [EBP + 070h]
        MOV ESI,dword ptr [EBP + 088h]
        SHL ECX,03h
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        JMP loc_005daf3b
    loc_005daf36:
        MOV byte ptr [ESP + 018h],00h
    loc_005daf3b:
        MOV EAX,dword ptr [EBP + 08ch]
        TEST EAX,EAX
        MOV AL,byte ptr [ESP + 018h]
        JZ loc_005daf8c
        TEST AL,AL
        JZ loc_005daf8c
        MOV EAX,dword ptr [EBP + 070h]
        PUSH EAX
        CALL allocate_vertex_channel_005da010
        ADD ESP,04h
        MOV dword ptr [EBX + 08ch],EAX
        TEST EAX,EAX
        JZ loc_005daf8a
        MOV ECX,dword ptr [EBP + 070h]
        MOV ESI,dword ptr [EBP + 08ch]
        SHL ECX,03h
        MOV EDX,ECX
        MOV EDI,EAX
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        MOV AL,byte ptr [ESP + 018h]
        AND ECX,03h
        rep movsb
        POP EDI
        POP ESI
        POP EBP
        POP EBX
        RET 08h
    loc_005daf8a:
        XOR AL,AL
    loc_005daf8c:
        POP EDI
        POP ESI
        POP EBP
        POP EBX
        RET 08h
    }
}

// NR2003.exe 0x005dafe0. See docs/graphics.md.
__declspec(naked) void* __fastcall copy_plain_vertices_graph_005dafe0(void*, void*, void*) {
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
        JNZ loc_005db02b
        PUSH EDI
        CALL create_plain_vertices_005d81c0
        MOV EDI,EAX
        TEST EDI,EDI
        JZ loc_005db028
        PUSH ESI
        PUSH EDI
        MOV ECX,EBX
        CALL copy_plain_vertices_data_005dad60
        TEST AL,AL
        PUSH EDI
        JNZ loc_005db020
        CALL PersistentObject::release
        ADD ESP,04h
        XOR EDI,EDI
        MOV EAX,EDI
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005db020:
        MOV EDX,dword ptr [ESI]
        PUSH EBX
        MOV ECX,ESI
        CALL dword ptr [EDX + 08h]
    loc_005db028:
        MOV EAX,EDI
        POP EDI
    loc_005db02b:
        POP ESI
        POP EBX
        RET 04h
    }
}

// NR2003.exe 0x005dac80. See docs/graphics.md.
__declspec(naked) void* __fastcall build_plain_vertices_005dac80(void*, void*, void*) {
    __asm {
        SUB ESP,0ch
        PUSH EBX
        PUSH ESI
        MOV EBX,ECX
        CALL create_plain_vertices_005d81c0
        MOV ESI,EAX
        TEST ESI,ESI
        JZ loc_005dad0f
        PUSH EDI
        MOV EDI,dword ptr [ESP + 01ch]
        MOV ECX,EDI
        MOV EAX,dword ptr [EDI]
        CALL dword ptr [EAX + 08h]
        PUSH EAX
        MOV dword ptr [ESI + 070h],EAX
        CALL allocate_vertex_channel_005da010
        MOV ECX,dword ptr [ESI + 070h]
        MOV dword ptr [ESI + 074h],EAX
        PUSH ECX
        CALL allocate_vertex_channel_005da010
        MOV EDX,dword ptr [ESI + 070h]
        MOV dword ptr [ESI + 078h],EAX
        PUSH EDX
        CALL allocate_vertex_channel_005da010
        MOV dword ptr [ESI + 07ch],EAX
        MOV EAX,dword ptr [ESI + 070h]
        PUSH EAX
        CALL allocate_vertex_channel_005da010
        MOV ECX,dword ptr [ESI + 070h]
        MOV dword ptr [ESI + 084h],EAX
        PUSH ECX
        CALL allocate_vertex_channel_005da010
        MOV EDX,dword ptr [ESI + 070h]
        MOV dword ptr [ESI + 088h],EAX
        PUSH EDX
        CALL allocate_vertex_channel_005da010
        ADD ESP,018h
        LEA ECX,[ESP + 0ch]
        MOV dword ptr [ESI + 08ch],EAX
        MOV EAX,dword ptr [EDI]
        PUSH ECX
        MOV ECX,EDI
        MOV dword ptr [ESP + 014h],ESI
        MOV dword ptr [ESP + 018h],EBX
        MOV dword ptr [ESP + 010h],offset plain_vertex_visitor_table_006f873c
        CALL dword ptr [EAX + 0ch]
        POP EDI
    loc_005dad0f:
        MOV EAX,ESI
        POP ESI
        POP EBX
        ADD ESP,0ch
        RET 04h
    }
}

// NR2003.exe 0x005dab40. See docs/graphics.md.
__declspec(naked) void __fastcall collect_plain_vertices_005dab40(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        AND ESP,0fffffff8h
        SUB ESP,040h
        PUSH ESI
        MOV ESI,ECX
        PUSH EDI
        MOV EDI,dword ptr [EBP + 0ch]
        MOV EAX,dword ptr [ESI + 08h]
        MOV ECX,dword ptr [EAX + 074h]
        MOV EDX,dword ptr [EAX + 078h]
        MOV EAX,dword ptr [EAX + 07ch]
        FLD double ptr [ECX + EDI*08h]
        FSTP float ptr [ESP + 018h]
        FLD double ptr [EDX + EDI*08h]
        FSTP float ptr [ESP + 01ch]
        FLD double ptr [EAX + EDI*08h]
        MOV EDI,dword ptr [EBP + 010h]
        FSTP float ptr [ESP + 020h]
        FLD double ptr [ECX + EDI*08h]
        FLD double ptr [EDX + EDI*08h]
        FLD double ptr [EAX + EDI*08h]
        MOV EDI,dword ptr [EBP + 014h]
        FSTP float ptr [ESP + 038h]
        FLD double ptr [ECX + EDI*08h]
        FLD double ptr [EDX + EDI*08h]
        FSTP float ptr [ESP + 028h]
        FLD double ptr [EAX + EDI*08h]
        LEA EAX,[ESP + 024h]
        FSTP float ptr [ESP + 02ch]
        FLD st(2)
        FSUB float ptr [ESP + 018h]
        PUSH EAX
        FSTP float ptr [ESP + 010h]
        FLD st(1)
        FSUB float ptr [ESP + 020h]
        FSTP float ptr [ESP + 014h]
        FLD float ptr [ESP + 03ch]
        FSUB float ptr [ESP + 024h]
        FSTP float ptr [ESP + 018h]
        FSUB st(0),st(2)
        FSTP float ptr [ESP + 040h]
        FLD float ptr [ESP + 02ch]
        FSUB st(0),st(1)
        FSTP st(2)
        FSTP st(0)
        FLD float ptr [ESP + 030h]
        FSUB float ptr [ESP + 03ch]
        FLD float ptr [ESP + 014h]
        FMUL float ptr [ESP + 040h]
        FLD st(2)
        FMUL float ptr [ESP + 010h]
        FSUBP st(1), st(0)
        FSTP float ptr [ESP + 030h]
        FXCH st(1)
        FMUL float ptr [ESP + 018h]
        FLD st(1)
        FMUL float ptr [ESP + 014h]
        FSUBP st(1), st(0)
        FSTP float ptr [ESP + 028h]
        FMUL float ptr [ESP + 010h]
        FLD float ptr [ESP + 018h]
        FMUL float ptr [ESP + 040h]
        FSUBP st(1), st(0)
        FSTP float ptr [ESP + 02ch]
        CALL normalize_vertex_normal_005f6a70
        MOV ECX,dword ptr [ESI + 04h]
        MOV EAX,dword ptr [EBP + 08h]
        FLD float ptr [ESP + 01ch]
        MOV EDX,dword ptr [ECX + 074h]
        ADD ESP,04h
        FSTP double ptr [EDX + EAX*08h]
        MOV ECX,dword ptr [ESI + 04h]
        FLD float ptr [ESP + 01ch]
        MOV EDX,dword ptr [ECX + 078h]
        FSTP double ptr [EDX + EAX*08h]
        MOV ECX,dword ptr [ESI + 04h]
        FLD float ptr [ESP + 020h]
        MOV EDX,dword ptr [ECX + 07ch]
        FSTP double ptr [EDX + EAX*08h]
        MOV ECX,dword ptr [ESI + 04h]
        FLD float ptr [ESP + 024h]
        MOV EDX,dword ptr [ECX + 084h]
        FSTP double ptr [EDX + EAX*08h]
        MOV ECX,dword ptr [ESI + 04h]
        POP EDI
        FLD float ptr [ESP + 024h]
        MOV EDX,dword ptr [ECX + 088h]
        FSTP double ptr [EDX + EAX*08h]
        MOV ECX,dword ptr [ESI + 04h]
        POP ESI
        FLD float ptr [ESP + 024h]
        MOV EDX,dword ptr [ECX + 08ch]
        FSTP double ptr [EDX + EAX*08h]
        MOV ESP,EBP
        POP EBP
        RET 010h
    }
}

// NR2003.exe 0x005dafa0. See docs/graphics.md.
__declspec(naked) void __fastcall describe_plain_vertices_005dafa0(void*, void*, void*) {
    __asm {
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 0ch]
        MOV ESI,ECX
        PUSH ESI
        PUSH EDI
        LEA ECX,[ESP + 014h]
        CALL begin_renderer_description_005d8b90
        MOV EAX,dword ptr [ESI + 070h]
        ADD EDI,04h
        PUSH EAX
        PUSH EDI
        PUSH offset plain_vertices_count_text_00754ac0
        CALL renderer_diagnostic_006c75a5
        ADD ESP,0ch
        LEA ECX,[ESP + 0ch]
        CALL end_renderer_description_005d8be0
        POP EDI
        POP ESI
        RET 04h
    }
}

}
