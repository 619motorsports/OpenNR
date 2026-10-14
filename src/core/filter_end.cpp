#include "filter_startup.h"

namespace nr2003::core {

// NR2003.exe 004699C0..004699F7.
__declspec(naked) void __cdecl end_004699c0() {
    __asm {
        PUSH ESI
        PUSH EDI
        XOR EDI,EDI
        XOR ESI,ESI
    filter_004699c6:
        MOV EAX,dword ptr [ESI + filters_008b82ac]
        PUSH EAX
        CALL release_filter_00469990
        MOV ECX,dword ptr [ESI + exclusion_filters_008b82e0]
        PUSH ECX
        CALL release_filter_00469990
        MOV dword ptr [ESI + filters_008b82ac],EDI
        MOV dword ptr [ESI + exclusion_filters_008b82e0],EDI
        ADD ESI,0x4
        ADD ESP,0x8
        CMP ESI,0x8
        JL filter_004699c6
        POP EDI
        POP ESI
        RET
    }
}

}
