#include "track_initialization.h"

namespace nr::physics {
using nr2003::menus::mem_free_005cfccc;

// NR2003.exe 0x00510B00, complete original body.
__declspec(naked) void __cdecl free_track_segments_00510b00() {
    __asm {
        MOV ECX,dword ptr [track_segments_00bcf734]
        TEST ECX,ECX
        JZ L00510b66
        MOV EAX,[track_segment_count_00bad920]
        PUSH EBX
        XOR EBX,EBX
        TEST EAX,EAX
        JLE L00510b52
        PUSH ESI
        PUSH EDI
        XOR EDI,EDI
    L00510b1a:
        MOV EAX,dword ptr [EDI + ECX*0x1 + 0x1c]
        LEA ESI,[EDI + ECX*0x1 + 0x1c]
        TEST EAX,EAX
        JZ L00510b40
    L00510b26:
        MOV ECX,dword ptr [EAX + 0x4]
        PUSH EAX
        MOV dword ptr [ESI],ECX
        CALL mem_free_005cfccc
        MOV EAX,dword ptr [ESI]
        ADD ESP,0x4
        TEST EAX,EAX
        JNZ L00510b26
        MOV ECX,dword ptr [track_segments_00bcf734]
    L00510b40:
        MOV EAX,[track_segment_count_00bad920]
        INC EBX
        ADD EDI,0x1550
        CMP EBX,EAX
        JL L00510b1a
        POP EDI
        POP ESI
    L00510b52:
        PUSH ECX
        CALL mem_free_005cfccc
        ADD ESP,0x4
        MOV dword ptr [track_segments_00bcf734],0x0
        POP EBX
    L00510b66:
        RET
    }
}

}

