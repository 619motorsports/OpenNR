#include "track_initialization.h"

namespace nr::physics {
using nr2003::menus::mem_allocate_005cfce4;

// NR2003.exe 0x005108F0, complete original body.
__declspec(naked) std::uint32_t __cdecl allocate_track_surface_samples_005108f0(const void*) {
    __asm {
        SUB ESP,0x14
        FLD dword ptr [track_one_006e97d8]
        FDIV dword ptr [track_constant_006f45d8]
        PUSH EBX
        PUSH EBP
        PUSH ESI
        PUSH EDI
        FSTP dword ptr [track_surface_resolution_00bba5a0]
        FLD dword ptr [track_length_value_00bad918]
        FMUL dword ptr [track_surface_resolution_00bba5a0]
        FSTP dword ptr [ESP + 0x14]
        FLD dword ptr [ESP + 0x14]
        FISTP dword ptr [ESP + 0x10]
        MOV EAX,dword ptr [ESP + 0x10]
        MOV ECX,dword ptr [track_segment_count_00bad920]
        INC EAX
        MOV [track_word_00ba724c],EAX
        XOR EAX,EAX
        CMP ECX,EAX
        MOV dword ptr [ESP + 0x10],EAX
        JLE L00510a58
        MOV dword ptr [ESP + 0x14],EAX
    L00510943:
        MOV ECX,dword ptr [track_segments_00bcf734]
        MOV EDX,dword ptr [ESP + 0x14]
        FLD dword ptr [track_surface_resolution_00bba5a0]
        MOV EAX,dword ptr [ESP + 0x28]
        LEA ESI,[EDX + ECX*0x1]
        MOV EDX,dword ptr [ESP + 0x10]
        FMUL dword ptr [ESI + 0x4]
        MOV ECX,dword ptr [EAX + 0xc]
        MOV EBX,dword ptr [ECX + EDX*0x4]
        FSTP dword ptr [ESP + 0x18]
        FLD dword ptr [ESP + 0x18]
        FISTP dword ptr [ESP + 0x1c]
        MOV EAX,dword ptr [ESP + 0x1c]
        MOV dword ptr [ESI + 0x1538],EAX
        FLD dword ptr [track_surface_resolution_00bba5a0]
        FMUL dword ptr [ESI + 0x8]
        FSTP dword ptr [ESP + 0x18]
        FLD dword ptr [ESP + 0x18]
        FISTP dword ptr [ESP + 0x20]
        MOV ECX,dword ptr [ESP + 0x20]
        LEA EAX,[ECX + 0x1]
        MOV dword ptr [ESI + 0x153c],EAX
        MOV EDI,dword ptr [EBX + 0x5a]
        CMP EDI,0x1
        JGE L005109ac
        MOV EDI,0x1
    L005109ac:
        LEA EDX,[EAX*0x8 + 0x14]
        LEA EBP,[ESI + 0x1544]
        IMUL EDX,EDI
        PUSH EDX
        PUSH EBP
        CALL mem_allocate_005cfce4
        ADD ESP,0x8
        TEST EAX,EAX
        JZ L00510a65
        MOV EAX,dword ptr [ESI + 0x153c]
        LEA ECX,[EAX*0x8 + 0x14]
        XOR EAX,EAX
        IMUL ECX,EDI
        MOV EDI,dword ptr [EBP]
        MOV EDX,ECX
        SHR ECX,0x2
        rep stosd
        MOV ECX,EDX
        XOR EBP,EBP
        AND ECX,0x3
        rep stosb
        MOV dword ptr [ESI + 0x1540],EBP
        MOV EAX,dword ptr [EBX + 0x5e]
        CMP EAX,EBP
        JLE L00510a2d
        SHL EAX,0x5
        MOV EDI,EAX
        LEA EBX,[ESI + 0x154c]
        PUSH EDI
        PUSH EBX
        CALL mem_allocate_005cfce4
        ADD ESP,0x8
        TEST EAX,EAX
        JZ L00510a65
        MOV ECX,EDI
        MOV EDI,dword ptr [EBX]
        MOV EDX,ECX
        XOR EAX,EAX
        SHR ECX,0x2
        rep stosd
        MOV ECX,EDX
        AND ECX,0x3
        rep stosb
    L00510a2d:
        MOV EAX,dword ptr [ESP + 0x10]
        MOV EDX,dword ptr [ESP + 0x14]
        MOV dword ptr [ESI + 0x1548],EBP
        MOV ECX,dword ptr [track_segment_count_00bad920]
        INC EAX
        ADD EDX,0x1550
        CMP EAX,ECX
        MOV dword ptr [ESP + 0x10],EAX
        MOV dword ptr [ESP + 0x14],EDX
        JL L00510943
    L00510a58:
        POP EDI
        POP ESI
        POP EBP
        MOV EAX,0x1
        POP EBX
        ADD ESP,0x14
        RET
    L00510a65:
        CALL free_track_surface_samples_00510a80
        POP EDI
        POP ESI
        POP EBP
        XOR EAX,EAX
        POP EBX
        ADD ESP,0x14
        RET
    }
}

}

