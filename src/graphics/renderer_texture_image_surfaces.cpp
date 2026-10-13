#include "renderer_texture_image.h"
#include "menus/bff_input.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

static const float texture_zero_006ea454 = 0.0F;
static const float texture_one_006e97d8 = 1.0F;

// NR2003.exe 0x005ea270. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall read_texture_surfaces_005ea270(void*, void*, PapyFile*, std::uint32_t) {
    __asm {
        SUB ESP,020h
        XOR EAX,EAX
        PUSH EBP
        MOV EBP,dword ptr [ESP + 028h]
        PUSH ESI
        PUSH EDI
        MOV ESI,ECX
        MOV ECX,08h
        LEA EDI,[ESP + 0ch]
        PUSH 02h
        REP STOSD
        LEA EAX,[ESP + 010h]
        PUSH EAX
        PUSH EBP
        CALL _fileReadExact
        ADD ESP,0ch
        CMP EAX,01h
        JNZ loc_005ea455
        MOV EAX,dword ptr [ESP + 0ch]
        CMP AX,02h
        JZ loc_005ea2bc
        CMP AX,03h
        JZ loc_005ea2bc
        CMP AX,04h
        JNZ loc_005ea455
    loc_005ea2bc:
        LEA ECX,[ESP + 0eh]
        PUSH 01eh
        PUSH ECX
        PUSH EBP
        CALL _fileReadExact
        ADD ESP,0ch
        CMP EAX,01h
        JNZ loc_005ea455
        MOV AL,byte ptr [ESP + 034h]
        FLD float ptr [texture_zero_006ea454]
        TEST AL,AL
        JZ loc_005ea44c
        MOV ECX,dword ptr [renderer_00f5e874]
        TEST ECX,ECX
        JZ loc_005ea2fb
        MOV EDX,dword ptr [ECX]
        FSTP st(0)
        CALL dword ptr [EDX + 0f0h]
    loc_005ea2fb:
        FSUB float ptr [ESP + 024h]
        MOV dword ptr [ESI + 03dh],00h
        FCOM float ptr [texture_zero_006ea454]
        FNSTSW AX
        AND EAX,04100h
        JNZ loc_005ea44c
        MOV EDI,dword ptr [ESP + 014h]
        MOV EDX,dword ptr [ESP + 010h]
        MOV ECX,dword ptr [ESP + 01ch]
    loc_005ea325:
        CMP ECX,01h
        JLE loc_005ea353
        CMP EDX,02h
        JLE loc_005ea353
        CMP EDI,02h
        JLE loc_005ea353
        FSUB float ptr [texture_one_006e97d8]
        MOV EAX,dword ptr [ESI + 03dh]
        DEC ECX
        DEC EDX
        DEC EDI
        FCOM float ptr [texture_zero_006ea454]
        INC EAX
        MOV dword ptr [ESI + 03dh],EAX
        FNSTSW AX
        AND EAX,04100h
        JZ loc_005ea325
    loc_005ea353:
        MOV dword ptr [ESP + 014h],EDI
        MOV dword ptr [ESP + 010h],EDX
        MOV dword ptr [ESP + 01ch],ECX
    loc_005ea35f:
        LEA EAX,[ECX*04h + 00h]
        PUSH EAX
        LEA EAX,[ESP + 038h]
        PUSH EAX
        FSTP st(0)
        CALL _memAlloc
        ADD ESP,08h
        TEST EAX,EAX
        JZ loc_005ea455
        MOV ECX,dword ptr [ESP + 034h]
        TEST ECX,ECX
        JZ loc_005ea455
        MOV EDX,dword ptr [ESP + 01ch]
        XOR EAX,EAX
        TEST EDX,EDX
        JLE loc_005ea3a4
    loc_005ea394:
        MOV dword ptr [ECX + EAX*04h],00h
        MOV EDX,dword ptr [ESP + 01ch]
        INC EAX
        CMP EAX,EDX
        JL loc_005ea394
    loc_005ea3a4:
        MOV dword ptr [ESI + 030h],ECX
        MOV ECX,dword ptr [ESP + 010h]
        MOV EAX,01h
        LEA EDI,[EDX + -01h]
        SHL EAX,CL
        MOV ECX,dword ptr [ESP + 014h]
        MOV dword ptr [ESI + 028h],EDX
        MOV dword ptr [ESI + 01ch],EAX
        MOV EAX,01h
        SHL EAX,CL
        MOV dword ptr [ESI + 020h],EAX
        MOV AL,byte ptr [ESP + 0fh]
        MOV CL,AL
        SHR AL,01h
        AND AL,01h
        AND CL,01h
        MOVZX AX,AL
        MOVZX CX,CL
        MOV word ptr [ESI + 026h],AX
        MOV EAX,dword ptr [ESP + 024h]
        MOV dword ptr [ESI + 035h],EAX
        MOV EAX,dword ptr [ESP + 028h]
        MOV word ptr [ESI + 024h],CX
        MOV ECX,dword ptr [ESP + 020h]
        TEST AL,AL
        MOV dword ptr [ESI + 02ch],ECX
        MOV byte ptr [ESI + 041h],AH
        SETNZ CL
        TEST EDI,EDI
        MOV byte ptr [ESI + 034h],CL
        JL loc_005ea41f
    loc_005ea407:
        MOV EDX,dword ptr [ESI + 030h]
        PUSH EBP
        LEA EAX,[EDX + EDI*04h]
        PUSH EAX
        CALL read_main_surface_005eb930
        ADD ESP,08h
        CMP EAX,01h
        JNZ loc_005ea455
        DEC EDI
        JNS loc_005ea407
    loc_005ea41f:
        MOV EAX,dword ptr [ESI + 03dh]
        XOR EDI,EDI
        TEST EAX,EAX
        JLE loc_005ea43e
    loc_005ea428:
        PUSH EBP
        CALL skip_main_surface_005eb9c0
        ADD ESP,04h
        CMP EAX,01h
        JNZ loc_005ea455
        MOV EAX,dword ptr [ESI + 03dh]
        INC EDI
        CMP EDI,EAX
        JL loc_005ea428
    loc_005ea43e:
        POP EDI
        POP ESI
        MOV EAX,01h
        POP EBP
        ADD ESP,020h
        RET 08h
    loc_005ea44c:
        MOV ECX,dword ptr [ESP + 01ch]
        JMP loc_005ea35f
    loc_005ea455:
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBP
        ADD ESP,020h
        RET 08h
    }
}

}

