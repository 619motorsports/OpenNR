#include "rts_initialized_loader.h"

namespace nr::physics {

// rts.dll 100112A0, 106 bytes. The initialized assignment also consumes the successful ECX slot pointer.
__declspec(naked) void* __cdecl rts_find_initialized_value_100112a0(void*, const char*) {
    __asm {
        PUSH EBX
        PUSH EBP
        MOV EBP,dword ptr [ESP + 0xc]
        PUSH ESI
        PUSH EDI
        XOR EDI,EDI
        MOV ESI,dword ptr [EBP + 0xc]
        TEST ESI,ESI
        JZ L100112ef
        MOV EBX,dword ptr [ESP + 0x18]
    L100112b5:
        MOV EAX,dword ptr [ESI + 0x10]
        PUSH EBX
        MOV ECX,dword ptr [EAX + 0x4]
        PUSH ECX
        CALL rts_compare_profile_names_100180e0
        ADD ESP,0x8
        TEST EAX,EAX
        JGE L100112ce
        MOV ESI,dword ptr [ESI + 0xc]
        JMP L100112d3
    L100112ce:
        MOV EDI,ESI
        MOV ESI,dword ptr [ESI + 0x8]
    L100112d3:
        TEST ESI,ESI
        JNZ L100112b5
        TEST EDI,EDI
        JZ L100112ef
        MOV EDX,dword ptr [EDI + 0x10]
        MOV EAX,dword ptr [EDX + 0x4]
        PUSH EAX
        PUSH EBX
        CALL rts_compare_profile_names_100180e0
        ADD ESP,0x8
        TEST EAX,EAX
        JGE L100112f2
    L100112ef:
        LEA EDI,[EBP + 0x4]
    L100112f2:
        ADD EBP,0x4
        CMP EDI,EBP
        JNZ L10011300
        POP EDI
        POP ESI
        POP EBP
        XOR EAX,EAX
        POP EBX
        RET
    L10011300:
        MOV ECX,dword ptr [EDI + 0x10]
        POP EDI
        POP ESI
        POP EBP
        MOV EAX,dword ptr [ECX]
        POP EBX
        RET
    }
}

}
