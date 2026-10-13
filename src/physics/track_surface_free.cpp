#include "track_initialization.h"

namespace nr::physics {
using nr2003::menus::mem_free_005cfccc;

// NR2003.exe 0x00510A80, complete original body.
__declspec(naked) void __cdecl free_track_surface_samples_00510a80() {
    __asm {
        MOV EAX,[track_segments_00bcf734]
        PUSH EBX
        XOR EBX,EBX
        PUSH EBP
        CMP EAX,EBX
        JZ L00510af5
        MOV EAX,[track_segment_count_00bad920]
        XOR EBP,EBP
        CMP EAX,EBX
        JLE L00510af5
        PUSH ESI
        PUSH EDI
        XOR EDI,EDI
    L00510a9c:
        MOV EAX,[track_segments_00bcf734]
        LEA ESI,[EDI + EAX*0x1]
        MOV EAX,dword ptr [EDI + EAX*0x1 + 0x1544]
        CMP EAX,EBX
        JZ L00510ab8
        PUSH EAX
        CALL mem_free_005cfccc
        ADD ESP,0x4
    L00510ab8:
        MOV EAX,dword ptr [ESI + 0x154c]
        MOV dword ptr [ESI + 0x1544],EBX
        CMP EAX,EBX
        MOV dword ptr [ESI + 0x1540],EBX
        JZ L00510ad7
        PUSH EAX
        CALL mem_free_005cfccc
        ADD ESP,0x4
    L00510ad7:
        MOV dword ptr [ESI + 0x154c],EBX
        MOV dword ptr [ESI + 0x1548],EBX
        MOV EAX,[track_segment_count_00bad920]
        INC EBP
        ADD EDI,0x1550
        CMP EBP,EAX
        JL L00510a9c
        POP EDI
        POP ESI
    L00510af5:
        POP EBP
        POP EBX
        RET
    }
}

}

