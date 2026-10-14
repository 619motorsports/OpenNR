#include "rts_profile_heap_backends.h"

namespace nr::physics {

// rts.dll 0x1001e021, complete original body.
__declspec(naked) void* __cdecl rts_profile_old_heap_find_1001e021(void*, void**, void**) {
    __asm {
        MOV EAX,dword ptr [ESP + 0x4]
        MOV EDX,offset rts_profile_old_region_1002cf20
        PUSH ESI
        MOV ECX,EDX
    L1001e02d:
        CMP EAX,dword ptr [ECX + 0x10]
        JBE L1001e037
        CMP EAX,dword ptr [ECX + 0x14]
        JC L1001e03f
    L1001e037:
        MOV ECX,dword ptr [ECX]
        CMP ECX,EDX
        JZ L1001e074
        JMP L1001e02d
    L1001e03f:
        TEST AL,0xf
        JNZ L1001e074
        MOV ESI,EAX
        MOV EDX,0x100
        AND ESI,0xfff
        CMP ESI,EDX
        JC L1001e074
        MOV ESI,dword ptr [ESP + 0xc]
        MOV dword ptr [ESI],ECX
        MOV ESI,dword ptr [ESP + 0x10]
        MOV ECX,EAX
        AND CX,0xf000
        SUB EAX,ECX
        MOV dword ptr [ESI],ECX
        SUB EAX,EDX
        POP ESI
        SAR EAX,0x4
        LEA EAX,[EAX + ECX*0x1 + 0x8]
        RET
    L1001e074:
        XOR EAX,EAX
        POP ESI
        RET
    }
}

}
