#include "sound_bank_playback_control.h"
#include "../physics/track_initialization.h"
#include "../physics/track_edges.h"

namespace nr2003::menus {

using nr::physics::track_constant_006ea4b0;
using nr::physics::track_edge_constant_006ea668;

// Explicit case branches replace only the private four-entry jump table.
__declspec(naked) void __fastcall transition_sound_bank_parent_004f02d0(
    void*, void*, std::uint32_t, double) {
    __asm {
        PUSH EBX
        PUSH EBP
        PUSH ESI
        MOV ESI,ECX
        MOV ECX,dword ptr [ESP + 010h]
        PUSH EDI
        MOV EAX,dword ptr [ESI + 01ch]
        CMP ECX,03h
        MOV EBP,EAX
        JA bank_parent_004f03b8
        XOR EBX,EBX
        test ecx, ecx
        jz bank_parent_004f02f1
        cmp ecx, 1
        jz bank_parent_004f032c
        cmp ecx, 2
        jz bank_parent_004f0368
        jmp bank_parent_004f0371
    bank_parent_004f02f1:
        CMP EAX,EBX
        JZ bank_parent_004f03b8
        FLD qword ptr [ESP + 018h]
        FCOM qword ptr [track_constant_006ea4b0]
        FNSTSW AX
        TEST AH,05h
        JNP bank_parent_004f0324
        FLD qword ptr [ESI + 028h]
        FADD qword ptr [track_edge_constant_006ea668]
        FLD st(1)
        FCOMPP
        FNSTSW AX
        AND EAX,04100h
        JNZ bank_parent_004f03b6
    bank_parent_004f0324:
        FSTP qword ptr [ESI + 028h]
        MOV dword ptr [ESI + 01ch],EBX
        JMP bank_parent_004f0382
    bank_parent_004f032c:
        CMP EAX,01h
        JZ bank_parent_004f03b8
        FLD qword ptr [ESP + 018h]
        FCOM qword ptr [track_constant_006ea4b0]
        FNSTSW AX
        TEST AH,05h
        JNP bank_parent_004f035c
        FLD qword ptr [ESI + 028h]
        FADD qword ptr [track_edge_constant_006ea668]
        FLD st(1)
        FCOMPP
        FNSTSW AX
        AND EAX,04100h
        JNZ bank_parent_004f03b6
    bank_parent_004f035c:
        FSTP qword ptr [ESI + 028h]
        MOV dword ptr [ESI + 01ch],01h
        JMP bank_parent_004f0382
    bank_parent_004f0368:
        MOV dword ptr [ESI + 01ch],02h
        JMP bank_parent_004f0378
    bank_parent_004f0371:
        MOV dword ptr [ESI + 01ch],03h
    bank_parent_004f0378:
        MOV dword ptr [ESI + 028h],EBX
        MOV dword ptr [ESI + 02ch],0c08f4000h
    bank_parent_004f0382:
        MOV ECX,dword ptr [ESI + 04h]
        CMP ECX,EBX
        JZ bank_parent_004f0393
        MOV EAX,dword ptr [ESI + 01ch]
        PUSH EAX
        PUSH EBP
        call transition_sound_bank_children_004eaea0
    bank_parent_004f0393:
        MOV EDI,dword ptr [ESI + 018h]
        CMP EDI,EBX
        JLE bank_parent_004f03b8
        MOV EBX,dword ptr [ESI + 01ch]
        ADD ESI,08h
    bank_parent_004f03a0:
        MOV ECX,dword ptr [ESI]
        PUSH EBX
        PUSH EBP
        call transition_sound_bank_children_004eaea0
        ADD ESI,04h
        DEC EDI
        JNZ bank_parent_004f03a0
        POP EDI
        POP ESI
        POP EBP
        POP EBX
        RET 0ch
    bank_parent_004f03b6:
        FSTP st(0)
    bank_parent_004f03b8:
        POP EDI
        POP ESI
        POP EBP
        POP EBX
        RET 0ch
    }
}

}

